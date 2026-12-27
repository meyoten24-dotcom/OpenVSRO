// The performance counters of MachineManager (include\pdh.h).

#include <pdh.h>

#include <stdio.h>
#include <string.h>

#include <vector>

#define PDH_CSTATUS_NO_COUNTER  ((PDH_STATUS)0xC0000BB9)
#define PDH_INVALID_DATA        ((PDH_STATUS)0xC0000BC6)

namespace
{

// The processor time is a share: of FirstValue (busy) in SecondValue (all) since the sample
// before. The memory is FirstValue.
struct Counter
{
    bool bShare;
    PDH_RAW_COUNTER raw, before;
};

struct Query { std::vector<Counter*> counters; };

bool ReadProcessor(PDH_RAW_COUNTER* p)
{
    FILE* f = fopen("/proc/stat", "r");
    if (!f)
        return false;
    // user nice system idle iowait irq softirq steal; the guest times are in user and nice.
    unsigned long long an[8] = {};
    int n = fscanf(f, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", &an[0], &an[1], &an[2], &an[3], &an[4], &an[5],
                   &an[6], &an[7]);
    fclose(f);
    if (n < 4)
        return false;
    p->SecondValue = 0;
    for (unsigned long long nTicks : an)
        p->SecondValue += nTicks;
    p->FirstValue = p->SecondValue - an[3] - an[4];
    return true;
}

bool ReadMemory(PDH_RAW_COUNTER* p)
{
    FILE* f = fopen("/proc/meminfo", "r");
    if (!f)
        return false;
    char szLine[256];
    unsigned long long nKB;
    bool bFound = false;
    while (!bFound && fgets(szLine, sizeof(szLine), f))
        bFound = sscanf(szLine, "Committed_AS: %llu", &nKB) == 1;
    fclose(f);
    if (bFound)
        p->FirstValue = nKB * 1024;
    return bFound;
}

bool Format(const Counter* p, const PDH_RAW_COUNTER& raw, const PDH_RAW_COUNTER& before, LONGLONG* pllValue)
{
    if (!p->bShare)
    {
        *pllValue = raw.FirstValue;
        return true;
    }
    if (before.SecondValue == 0 || raw.SecondValue <= before.SecondValue)
        return false;
    *pllValue = (raw.FirstValue - before.FirstValue) * 100 / (raw.SecondValue - before.SecondValue);
    return true;
}

} // namespace

PDH_STATUS PdhOpenQueryA(LPCSTR, DWORD_PTR, PDH_HQUERY* phQuery)
{
    *phQuery = new Query;
    return ERROR_SUCCESS;
}

PDH_STATUS PdhCloseQuery(PDH_HQUERY hQuery)
{
    for (Counter* p : ((Query*)hQuery)->counters)
        delete p;
    delete (Query*)hQuery;
    return ERROR_SUCCESS;
}

PDH_STATUS PdhAddCounterA(PDH_HQUERY hQuery, LPCSTR pszPath, DWORD_PTR, PDH_HCOUNTER* phCounter)
{
    bool bShare = strcmp(pszPath, "\\Processor(_Total)\\% Processor Time") == 0;
    if (!bShare && strcmp(pszPath, "\\Memory\\Committed Bytes") != 0)
        return PDH_CSTATUS_NO_COUNTER;
    Counter* p = new Counter();
    p->bShare = bShare;
    ((Query*)hQuery)->counters.push_back(p);
    *phCounter = p;
    return ERROR_SUCCESS;
}

PDH_STATUS PdhCollectQueryData(PDH_HQUERY hQuery)
{
    for (Counter* p : ((Query*)hQuery)->counters)
    {
        p->before = p->raw;
        GetSystemTimeAsFileTime(&p->raw.TimeStamp);
        p->raw.CStatus = (p->bShare ? ReadProcessor(&p->raw) : ReadMemory(&p->raw)) ? ERROR_SUCCESS : PDH_INVALID_DATA;
    }
    return ERROR_SUCCESS;
}

PDH_STATUS PdhGetFormattedCounterValue(PDH_HCOUNTER hCounter, DWORD, LPDWORD, PDH_FMT_COUNTERVALUE* pValue)
{
    Counter* p = (Counter*)hCounter;
    if (p->raw.CStatus != ERROR_SUCCESS || !Format(p, p->raw, p->before, &pValue->largeValue))
        return PDH_INVALID_DATA;
    pValue->CStatus = ERROR_SUCCESS;
    return ERROR_SUCCESS;
}

PDH_STATUS PdhGetRawCounterValue(PDH_HCOUNTER hCounter, LPDWORD, PDH_RAW_COUNTER* pRaw)
{
    *pRaw = ((Counter*)hCounter)->raw;
    return ERROR_SUCCESS;
}

PDH_STATUS PdhComputeCounterStatistics(PDH_HCOUNTER hCounter, DWORD dwFormat, DWORD nFirst, DWORD nCount,
                                       PDH_RAW_COUNTER* pRaw, PDH_STATISTICS* pStats)
{
    Counter* p = (Counter*)hCounter;
    LONGLONG llMin = 0, llMax = 0, llSum = 0;
    DWORD n = 0;
    // The samples are a ring of nCount places that starts at nFirst.
    for (DWORD i = p->bShare ? 1 : 0; i < nCount; ++i)
    {
        LONGLONG ll;
        if (!Format(p, pRaw[(nFirst + i) % nCount], pRaw[(nFirst + i + nCount - 1) % nCount], &ll))
            continue;
        llMin = n == 0 || ll < llMin ? ll : llMin;
        llMax = n == 0 || ll > llMax ? ll : llMax;
        llSum += ll;
        ++n;
    }
    pStats->dwFormat = dwFormat;
    pStats->count = n;
    pStats->min.CStatus = pStats->max.CStatus = pStats->mean.CStatus = n ? ERROR_SUCCESS : PDH_INVALID_DATA;
    pStats->min.largeValue = llMin;
    pStats->max.largeValue = llMax;
    pStats->mean.largeValue = n ? llSum / n : 0;
    return ERROR_SUCCESS;
}
