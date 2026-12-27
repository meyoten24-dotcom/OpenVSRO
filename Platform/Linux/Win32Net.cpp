// The network interfaces for iphlpapi.h.

#include <iphlpapi.h>

#include <ifaddrs.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <netpacket/packet.h>

#include <map>
#include <string>
#include <vector>

namespace
{

struct Interface
{
    std::string strName;
    in_addr     address, mask;
    BYTE        aMac[6];
    bool        bEthernet;
};

std::vector<Interface> Interfaces()
{
    std::vector<Interface> list;
    std::map<std::string, sockaddr_ll> macs;
    ifaddrs* pFirst = NULL;
    if (getifaddrs(&pFirst) != 0)
        return list;
    for (ifaddrs* p = pFirst; p; p = p->ifa_next)
        if (p->ifa_addr && p->ifa_addr->sa_family == AF_PACKET)
            macs[p->ifa_name] = *(sockaddr_ll*)p->ifa_addr;
    for (ifaddrs* p = pFirst; p; p = p->ifa_next)
    {
        if (!p->ifa_addr || p->ifa_addr->sa_family != AF_INET || !(p->ifa_flags & IFF_UP))
            continue;
        Interface entry = {};
        entry.strName = p->ifa_name;
        entry.address = ((sockaddr_in*)p->ifa_addr)->sin_addr;
        if (p->ifa_netmask)
            entry.mask = ((sockaddr_in*)p->ifa_netmask)->sin_addr;
        auto it = macs.find(p->ifa_name);
        if (it != macs.end() && it->second.sll_hatype == ARPHRD_ETHER)
        {
            memcpy(entry.aMac, it->second.sll_addr, 6);
            entry.bEthernet = true;
        }
        list.push_back(entry);
    }
    freeifaddrs(pFirst);
    return list;
}

} // namespace

DWORD GetAdaptersInfo(IP_ADAPTER_INFO* pInfo, ULONG* pulSize)
{
    std::vector<Interface> list = Interfaces();
    ULONG ulNeeded = (ULONG)(list.size() * sizeof(IP_ADAPTER_INFO));
    if (list.empty())
        return 232;     // ERROR_NO_DATA
    if (!pInfo || *pulSize < ulNeeded)
    {
        *pulSize = ulNeeded;
        return ERROR_BUFFER_OVERFLOW;
    }
    memset(pInfo, 0, ulNeeded);
    for (size_t i = 0; i < list.size(); ++i)
    {
        pInfo[i].Next = i + 1 < list.size() ? &pInfo[i + 1] : NULL;
        strcpy_s(pInfo[i].AdapterName, list[i].strName.c_str());
        pInfo[i].AddressLength = list[i].bEthernet ? 6 : 0;
        memcpy(pInfo[i].Address, list[i].aMac, 6);
        pInfo[i].Type = list[i].bEthernet ? MIB_IF_TYPE_ETHERNET : 1;
        inet_ntop(AF_INET, &list[i].address, pInfo[i].IpAddressList.IpAddress.String, 16);
        inet_ntop(AF_INET, &list[i].mask, pInfo[i].IpAddressList.IpMask.String, 16);
    }
    return ERROR_SUCCESS;
}

DWORD GetIpAddrTable(MIB_IPADDRTABLE* pTable, ULONG* pulSize, BOOL)
{
    std::vector<Interface> list = Interfaces();
    ULONG ulNeeded = (ULONG)(sizeof(MIB_IPADDRTABLE) + list.size() * sizeof(MIB_IPADDRROW));
    if (!pTable || *pulSize < ulNeeded)
    {
        *pulSize = ulNeeded;
        return ERROR_INSUFFICIENT_BUFFER;
    }
    memset(pTable, 0, ulNeeded);
    pTable->dwNumEntries = (DWORD)list.size();
    for (size_t i = 0; i < list.size(); ++i)
    {
        pTable->table[i].dwAddr = list[i].address.s_addr;
        pTable->table[i].dwMask = list[i].mask.s_addr;
        pTable->table[i].dwIndex = (DWORD)i + 1;
    }
    return NO_ERROR;
}
