// ChunkPool.cpp: the object pools (CChunkAllocatorST / MT) and the record pools of the tables
// (CCustomAllocator). Every object is constructed once with its block and destroyed once with the
// pool, no two callers hold the same one, a returned one comes back, and the counters are right,
// also when many threads allocate and free records of several classes at once.

#include <windows.h>

#include <stdio.h>
#include <string.h>

#include <atomic>
#include <deque>
#include <set>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "BSLib/ChunkAllocator.h"
#include "BSLib/DB/CustomAllocator.h"

namespace
{

std::atomic<int> g_nErrors;

void Check(bool bOk, const char* pszText)
{
    if (!bOk)
    {
        ++g_nErrors;
        printf("ChunkPool: ERROR %s\n", pszText);
    }
}

// Objects of the plain pools.
struct COUNTED
{
    COUNTED() : nValue(7), strText("a text that does not fit into the string itself")
    {
        if (nThrowAt >= 0 && nThrowAt-- == 0)
            throw std::runtime_error("constructor");
        ++nAlive;
    }
    ~COUNTED() { --nAlive; }
    void OnTake(DWORD dwParam) { nValue = (int)dwParam; }

    static int  nAlive;
    static int  nThrowAt;
    int         nValue;
    std::string strText;
};
int COUNTED::nAlive;
int COUNTED::nThrowAt = -1;

struct PLAIN
{
    BYTE ab[24];
};

void TestObjects()
{
    {
        CChunkAllocatorST<COUNTED> pool(&COUNTED::OnTake, 42, 10, "Counted");
        std::set<COUNTED*> setTaken;
        for (int i = 0; i < 25; ++i)
        {
            // A new block size counts for the next blocks only.
            if (i == 10)
                pool.m_nItemsPerBlock = 20;
            COUNTED* p = pool.Alloc();
            Check(p && p->nValue == 42 && p->strText.size() == 47, "a new object");
            Check(((DWORD_PTR)p % alignof(COUNTED)) == 0, "the alignment");
            Check(setTaken.insert(p).second, "an object taken twice");
        }
        Check(COUNTED::nAlive == 30, "the objects of two blocks");
        DWORD dwTotal, dwUsed, dwFree;
        pool.GetStats(dwTotal, dwUsed, dwFree);
        // The capacity is counted with the present block size, as in the original.
        Check(dwTotal == 40 && dwUsed == 25 && dwFree == 15, "the counters");
        COUNTED* pReturned = *setTaken.begin();
        pReturned->strText = "kept";
        pool.Free(pReturned);
        bool bBack = false;
        for (int i = 0; i < 6; ++i)
        {
            COUNTED* p = pool.Alloc();
            if (p == pReturned)
                bBack = p->strText == "kept";
        }
        Check(bBack && COUNTED::nAlive == 30, "a returned object comes back as it was");
        pool.FreeAllBlocks();
        Check(COUNTED::nAlive == 0 && pool.m_nInUse == 0 && pool.m_nCapacity == 0,
              "FreeAllBlocks");
        Check(pool.Alloc() != NULL && COUNTED::nAlive == 20, "a pool goes on after FreeAllBlocks");
    }
    Check(COUNTED::nAlive == 0, "the destructor of the pool");

    // A constructor that throws in the middle of a block.
    {
        CChunkAllocatorST<COUNTED> pool(NULL, 0, 10);
        Check(pool.m_strName == "Unknown", "the name of a pool without one");
        COUNTED::nThrowAt = 6;
        bool bThrown = false;
        try
        {
            pool.Alloc();
        }
        catch (const std::runtime_error&)
        {
            bThrown = true;
        }
        COUNTED::nThrowAt = -1;
        Check(bThrown && COUNTED::nAlive == 0 && pool.m_nInUse == 0, "a constructor that throws");
        Check(pool.Alloc() != NULL && COUNTED::nAlive == 10, "the pool after the exception");
    }

    CChunkAllocatorMT<PLAIN> poolPlain(NULL, 0, 100, "Plain");
    std::set<PLAIN*> setPlain;
    for (int i = 0; i < 250; ++i)
    {
        PLAIN* p = poolPlain.Alloc();
        memset(p, i, sizeof(*p));
        setPlain.insert(p);
    }
    Check(setPlain.size() == 250 && poolPlain.m_nCapacity == 300, "a type without constructor");
}

// Record classes as the servers have them: another size and other members each.
template <int nSize>
class CTestRecord : public CDBRecord
{
public:
    CTestRecord() : m_strText("a text that does not fit into the string itself"), m_nHolder(0)
    {
        memset(m_ab, nSize & 0x7F, sizeof(m_ab));
        ++s_nAlive;
    }
    virtual ~CTestRecord()
    {
        --s_nAlive;
    }
    virtual CDBTableInfo* GetTableInfo()
    {
        return &s_Info;
    }

    static void Construct(void* pMemory)
    {
        ::new (pMemory) CTestRecord;
    }

    std::string         m_strText;
    std::atomic<int>    m_nHolder;
    BYTE                m_ab[nSize];

    static CRuntimeClass    s_Class;
    static CDBTableInfo     s_Info;
    static std::atomic<int> s_nAlive;
};
template <int nSize>
CRuntimeClass CTestRecord<nSize>::s_Class =
    { "CTestRecord", sizeof(CTestRecord<nSize>), NULL, NULL, &CDBRecord::classCDBRecord };
template <int nSize>
CDBTableInfo CTestRecord<nSize>::s_Info;
template <int nSize>
std::atomic<int> CTestRecord<nSize>::s_nAlive;

template <class T>
CDBTableInfo* TestInfo(const char* pszTable)
{
    T::s_Info.m_strTable = pszTable;
    T::s_Info.m_pRecordClass = &T::s_Class;
    T::s_Info.m_pfnConstruct = &T::Construct;
    T::s_Info.m_mapGroups[DBGROUP_KEY];
    return &T::s_Info;
}

// nThreads threads take and return records of one table; every record has one holder at a time.
template <class T>
void TestRecords(const char* pszTable, BOOL bMT, int nThreads, int nRounds)
{
    {
        CDBTable table;
        CDBTableInfo* pInfo = TestInfo<T>(pszTable);
        CCustomAllocator* pAllocator = new CCustomAllocator(&table, pInfo, bMT);
        Check(pAllocator->m_Pool.m_strName == pszTable, "the name of a record pool");
        Check(table.Open(pInfo, NULL, pAllocator) == 1, "Open");

        auto Run = [&](int nThread)
        {
            std::deque<T*> aHeld;
            unsigned int nRandom = nThread * 7919 + 1;
            for (int i = 0; i < nRounds; ++i)
            {
                nRandom = nRandom * 1103515245 + 12345;
                if (aHeld.size() < 700 && (nRandom >> 16) % 5 < 3)
                {
                    T* p = static_cast<T*>(table.CreateRecord());
                    if (p->m_nHolder.exchange(nThread) != 0)
                        Check(false, "a record handed out twice");
                    if (p->m_strText.size() != 47 || p->GetOwner() != &table)
                        Check(false, "a record of the pool");
                    aHeld.push_back(p);
                }
                else if (!aHeld.empty())
                {
                    T* p = aHeld.front();
                    aHeld.pop_front();
                    if (p->m_nHolder.exchange(0) != nThread)
                        Check(false, "a record with another holder");
                    table.FreeRecord(p);
                }
            }
            for (T* p : aHeld)
            {
                p->m_nHolder = 0;
                table.FreeRecord(p);
            }
        };
        std::vector<std::thread> aThread;
        for (int t = 1; t < nThreads; ++t)
            aThread.emplace_back(Run, t);
        Run(nThreads);
        for (std::thread& thread : aThread)
            thread.join();

        DWORD dwUsed, dwTotal;
        table.GetRecordUsage(&dwUsed, &dwTotal);
        Check(dwUsed == 0 && dwTotal >= 1000 && dwTotal % 1000 == 0, "the record counters");
        Check((DWORD)T::s_nAlive == dwTotal, "the records of the blocks");

        CDBRecord* pRecord = table.CreateRecord();
        Check(!strcmp(pRecord->GetTableName(), pszTable) &&
              pRecord->GetRuntimeClass() == &T::s_Class &&
              pRecord->IsKindOf(&CDBRecord::classCDBRecord) &&
              !pRecord->IsKindOf(&CDBRecStream::classCDBRecStream),
              "table name and class of a record");
    }
    Check(T::s_nAlive == 0, "the records are destroyed with the table");

    // Without a pool: the default allocator.
    CDBTable table;
    table.Open(TestInfo<T>(pszTable), NULL, NULL);
    CDBRecord* pRecord = table.CreateRecord();
    Check(T::s_nAlive == 1, "a record of the default allocator");
    pRecord->GetTableInfo()->m_pRecordClass->m_pfnDeleteObject = [](CBase* p) { delete p; };
    table.FreeRecord(pRecord);
    Check(T::s_nAlive == 0, "the default allocator deletes the record");
}

}

int main()
{
    TestObjects();

    // Several tables at once, as the workers of a server use them.
    std::vector<std::thread> aThread;
    aThread.emplace_back([] { TestRecords<CTestRecord<1> >("_ONE", TRUE, 4, 200000); });
    aThread.emplace_back([] { TestRecords<CTestRecord<200> >("_TWO", TRUE, 4, 200000); });
    aThread.emplace_back([] { TestRecords<CTestRecord<1001> >("_THREE", FALSE, 1, 200000); });
    for (std::thread& thread : aThread)
        thread.join();

    if (g_nErrors)
        return 1;
    printf("ChunkPool: all passed\n");
    return 0;
}
