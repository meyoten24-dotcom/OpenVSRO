// CPointerMap, CPointerMultiMap, CPointerList and the hash map of pointers against the containers of the library: the same
// random calls on both, the same contents, order and results.
#include <list>
#include <map>
#include <random>
#include <stdexcept>
#include <stdio.h>
#include <string>
#include <type_traits>

#include <algorithm>

#include "BSLib/PointerList.h"
#include "BSLib/PointerMap.h"
#include "BSLib/StdextHash.h"

struct ITEM { int n; };

static ITEM s_aItem[64];
static int s_nErrors;

#define CHECK(e) do { if (!(e)) { ++s_nErrors; printf("PointerContainers: line %d: %s\n", __LINE__, #e); } } while (0)

static_assert(std::is_same_v<stdext::hash_map<int, int>, std::unordered_map<int, int,
              stdext::detail::HashOf<int, stdext::hash_compare<int> >,
              stdext::detail::EquivalentOf<int, stdext::hash_compare<int> > > >);

template <class F>
static bool Throws(F f)
{
    try { f(); } catch (const std::out_of_range&) { return true; }
    return false;
}

template <class TMap, class TKey>
static void TestMap(TKey MakeKey, bool bOrdered)
{
    typedef typename TMap::key_type K;
    std::mt19937 rnd(4711);
    std::map<K, ITEM*> ref;
    TMap map;
    for (int i = 0; i < 40000; ++i)
    {
        const K key = MakeKey(rnd() % 200);
        ITEM* p = &s_aItem[rnd() % 64];
        switch (rnd() % 8)
        {
        case 0: case 1:
        {
            auto a = ref.insert(std::make_pair(key, p));
            auto b = map.insert(std::make_pair(key, p));
            CHECK(a.second == b.second && b.first->first == key && b.first->second == a.first->second);
            break;
        }
        case 2:
            CHECK((ref[key] == NULL) == (map[key] == NULL));
            ref[key] = p;
            map[key] = p;
            break;
        case 3:
            CHECK(ref.erase(key) == map.erase(key));
            break;
        case 4:
        {
            typename TMap::iterator it = map.find(key);
            CHECK((it != map.end()) == (ref.find(key) != ref.end()));
            if (it != map.end())
            {
                CHECK(it->second == ref[key]);
                it->second = p;
                ref[key] = p;
                map.erase(it);
                ref.erase(key);
            }
            break;
        }
        case 5:
        {
            const TMap& c = map;
            typename TMap::const_iterator it = c.find(key);
            CHECK((it == c.end()) == (ref.count(key) == 0) && c.count(key) == ref.count(key));
            break;
        }
        case 6:
            if (rnd() % 500 == 0)
            {
                TMap copy(map);
                map.clear();
                CHECK(map.empty() && copy.size() == ref.size());
                map = copy;
            }
            break;
        default:
            CHECK(map.size() == ref.size());
        }
        if (i % 997 == 0)
        {
            size_t n = 0;
            auto r = ref.begin();
            for (typename TMap::iterator it = map.begin(); it != map.end(); it++, ++n)
            {
                CHECK(ref.count(it->first) && ref[it->first] == it->second);
                if (bOrdered)
                {
                    CHECK(r->first == it->first);
                    ++r;
                }
            }
            CHECK(n == ref.size());
        }
    }
    CHECK(Throws([&] { map.end()->second = NULL; }));
    CHECK(Throws([&] { ++map.end(); }));
}

static void TestOrdered()
{
    CPointerMap<unsigned long, ITEM> map;
    for (unsigned long i = 0; i < 64; ++i)
        map.insert(std::make_pair(i * 2, &s_aItem[i]));
    CHECK(map.lower_bound(5)->first == 6 && map.upper_bound(6)->first == 8 && map.rbegin()->first == 126);
    CHECK(map.equal_range(7).first == map.equal_range(7).second);
    CPointerMap<unsigned long, ITEM>::iterator it = map.erase(map.begin(), map.find(20));
    CHECK(it->first == 20 && map.size() == 54);
    map.insert(std::pair<const unsigned long, ITEM*>(1, (ITEM*)NULL));
    CHECK(map.begin()->second == NULL);
    CPointerMap<unsigned long, const ITEM> con;
    con.insert(std::make_pair(3UL, &s_aItem[3]));
    CHECK(con.find(3)->second == &s_aItem[3]);
    con[4] = &s_aItem[4];
    CHECK(con.at(4) == &s_aItem[4] && Throws([&] { con.at(5); }));
    CPointerMap<unsigned long, int(int)> fun;   // pointers to functions
    fun[1] = &abs;
    CHECK(fun.find(1)->second(-3) == 3 && fun[2] == NULL);
}

// Entries with the same key stay in the order in which they came.
template <class TKey>
static void TestMulti(TKey MakeKey)
{
    typedef decltype(MakeKey(0)) K;
    std::mt19937 rnd(99);
    std::multimap<K, ITEM*> ref;
    CPointerMultiMap<K, ITEM> map;
    for (int i = 0; i < 20000; ++i)
    {
        const K key = MakeKey(rnd() % 60);
        ITEM* p = &s_aItem[rnd() % 64];
        switch (rnd() % 4)
        {
        case 0: case 1:
            ref.insert(std::make_pair(key, p));
            CHECK(map.insert(std::make_pair(key, p)).second);
            break;
        case 2:
        {
            auto a = ref.equal_range(key);
            auto b = map.equal_range(key);
            CHECK(map.count(key) == ref.count(key));
            for (; a.first != a.second; ++a.first, ++b.first)
                CHECK(b.first != b.second && b.first->first == key && b.first->second == a.first->second);
            CHECK(b.first == b.second && map.lower_bound(key) == map.equal_range(key).first);
            break;
        }
        default:
            if (rnd() % 3 == 0)
                CHECK(map.erase(key) == ref.erase(key));
            else if (ref.lower_bound(key) != ref.end())
            {
                ref.erase(ref.lower_bound(key));
                map.erase(map.lower_bound(key));
            }
        }
        CHECK(map.size() == ref.size());
    }
    auto r = ref.begin();
    for (auto it = map.begin(); it != map.end(); ++it, ++r)
        CHECK(it->first == r->first && it->second == r->second);
}

static void TestList()
{
    std::mt19937 rnd(815);
    std::list<ITEM*> ref;
    CPointerList<ITEM> list;
    for (int i = 0; i < 40000; ++i)
    {
        ITEM* p = &s_aItem[rnd() % 64];
        switch (rnd() % 9)
        {
        case 0: case 1: ref.push_back(p); list.push_back(p); break;
        case 2: ref.push_front(p); list.push_front(p); break;
        case 3: if (!ref.empty()) { ref.pop_front(); list.pop_front(); } break;
        case 4: if (!ref.empty()) { CHECK(ref.back() == list.back()); ref.pop_back(); list.pop_back(); } break;
        case 5: if (rnd() % 20 == 0) { ref.remove(p); list.remove(p); } break;
        case 6:
        {
            auto a = std::find(ref.begin(), ref.end(), p);
            auto b = std::find(list.begin(), list.end(), p);
            CHECK((a == ref.end()) == (b == list.end()));
            ref.insert(a, &s_aItem[0]);
            list.insert(b, &s_aItem[0]);
            if (a != ref.end()) { ref.erase(a); list.erase(b); }
            break;
        }
        case 7:
            if (rnd() % 200 == 0)
            {
                auto less = [](const ITEM* x, const ITEM* y) { return x->n < y->n; };
                ref.sort(less);
                list.sort(less);
            }
            else if (rnd() % 200 == 0)
            {
                std::list<ITEM*> a(ref);
                CPointerList<ITEM> b(list);
                ref.splice(ref.begin(), a);
                list.splice(list.begin(), b);
                CHECK(b.empty());
                while (ref.size() > 40) { ref.pop_back(); list.pop_back(); }
            }
            break;
        default: CHECK(ref.size() == list.size() && (ref.empty() || ref.front() == list.front()));
        }
        if (i % 97 == 0)
            CHECK(std::equal(ref.begin(), ref.end(), list.begin(), list.end()));
    }
    CHECK(Throws([&] { ++list.end(); }));
    CPointerList<const ITEM> con;
    con.push_back(&s_aItem[3]);
    con.front() = &s_aItem[4];
    CHECK(*con.begin() == &s_aItem[4] && con.back() == &s_aItem[4]);
}

int main()
{
    for (int i = 0; i < 64; ++i)
        s_aItem[i].n = i;
    TestMap<CPointerMap<unsigned long, ITEM> >([](unsigned n) { return (unsigned long)n; }, true);
    TestMap<CPointerMap<std::string, ITEM> >([](unsigned n) { return std::to_string(n) + " a longer name of an entry"; }, true);
    TestMap<stdext::hash_map<int, ITEM*> >([](unsigned n) { return (int)n; }, false);
    TestMap<stdext::hash_map<std::string, ITEM*> >([](unsigned n) { return std::to_string(n); }, false);
    TestMulti([](unsigned n) { return (unsigned long)n; });
    TestMulti([](unsigned n) { return std::to_string(n); });
    TestOrdered();
    TestList();
    printf("PointerContainers: %s\n", s_nErrors ? "WRONG" : "right");
    return s_nErrors != 0;
}
