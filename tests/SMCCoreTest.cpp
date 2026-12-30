// SMCCoreTest.cpp: Automated CI verification of native OpenVSRO SMC core modules
// (CServerArchitecture, CSMAuditLog, sSMCSetting, and SMC <-> GlobalManager wire protocol).
//
// Built and executed automatically by GitHub Actions (Linux GCC 14 + ninja tests).
// Exercises real production SMC code:
//   - JMX_CommonServers/Tools/ServiceManager/SMC/ServerArchitecture.cpp
//   - JMX_CommonServers/Tools/ServiceManager/SMC/SMAuditLog.cpp
//   - JMX_CommonServers/Tools/ServiceManager/SMC/SMCSetting.cpp
//   - JMX_CommonServers/Tools/ServiceManager/Framework/SMLog.cpp
//   - Common/Framework/MassiveMsg.cpp + JMX_Library/BSNet/Msg.cpp

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>

#include "BSNet/NetEngine.h"
#include "BSNet/Msg.h"
#include "Common/Framework/MassiveMsg.h"
#include "ServerFramework/CertData.h"
#include "ServerFramework/ServerBody.h"
#include "Tools/ServiceManager/Framework/SMCSetting.h"
#include "Tools/ServiceManager/Framework/SMLog.h"
#include "Tools/ServiceManager/SMC/SMAuditLog.h"
#include "Tools/ServiceManager/SMC/ServerArchitecture.h"

using ServerFramework::CMassiveMsg;

extern sSMCSetting g_SMCSetting;

static int g_nFailed = 0;
static int g_nLogLines = 0;
static std::string g_strLastLog;

#define CHECK(expr) \
    ((expr) ? (void)0 : (void)(++g_nFailed, printf("SMCCoreTest FAIL line %d: %s\n", __LINE__, #expr)))

static void __cdecl TestLogSink(DWORD /*dwFlags*/, const char* pszText)
{
    ++g_nLogLines;
    g_strLastLog = pszText ? pszText : "";
}

static void WriteByte(CMassiveMsg* pMsg, BYTE b)
{
    pMsg->Write(&b, 1);
}

template <typename T>
static void WriteOneRecordList(CMassiveMsg* pMsg, const T& rec)
{
    WriteByte(pMsg, 1);
    pMsg->Write(&rec, (int)sizeof(T));
    WriteByte(pMsg, 0);
}

// Re-wraps a MASSIVE_MODE_WRITE message into MASSIVE_MODE_READ exactly like network delivery
// (0x600D header + parts -> AddRecvPart -> BeginRead).
static CMassiveMsg* LoopbackMassive(CMassiveMsg* pWrite)
{
    CMassiveMsg* pRead = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_READ);
    WORD wParts = (WORD)pWrite->m_MsgList.size();
    pRead->SetRecvHeader(pWrite->m_wOpcode, wParts);
    for (size_t i = 0; i < pWrite->m_MsgList.size(); ++i)
    {
        CMsg* pSrc = pWrite->m_MsgList[i];
        CMsg* pCopy = g_pBSNet->AllocMsg(FALSE);
        pCopy->SetOpcode(ServerFramework::MASSIVE_MSG_OPCODE);
        WORD wPayload = pSrc->GetPayloadSize();
        if (wPayload > 0)
            pCopy->WriteBytes(pSrc->m_pData + MSG_HEADER_SIZE, wPayload);
        BYTE byPartFlag = 0;
        *pCopy >> byPartFlag; // OnMsg_600D consumes the leading 0 part byte before AddRecvPart
        CHECK(byPartFlag == 0);
        bool bDone = pRead->AddRecvPart(pCopy);
        g_pBSNet->ReleaseMsg(pCopy);
        if (i + 1 < pWrite->m_MsgList.size())
            CHECK(!bDone);
        else
            CHECK(bDone);
    }
    pWrite->Free();
    return pRead;
}

static void TestWireStructSizes()
{
    CHECK(sizeof(CERT_MODULE) == 65);
    CHECK(sizeof(CERT_CONTENT) == 65);
    CHECK(sizeof(CERT_DIVISION) == 291);
    CHECK(sizeof(CERT_FARM) == 290);
    CHECK(sizeof(CERT_FARM_CONTENT) == 6);
    CHECK(sizeof(CERT_SHARD) == 559);
    CHECK(sizeof(CERT_MACHINE) == 71);
    CHECK(sizeof(SERVER_BODY) == 40);
    CHECK(sizeof(SERVER_CORD) == 17);
    CHECK(sizeof(CERT_DATA_GROUP) == 289);
    CHECK(sizeof(CERT_DATA_SETTING) == 324);
    CHECK(sizeof(CERT_DATA_GROUP_IP) == 5);
}

static void TestArchitectureSecurityAndLiveUpdates()
{
    g_ServerArchitecture.Clear();

    // 1. Build 0xB001 security payload: 1 group (ID=1 "OpsAdmin"), 2 descriptions, 1 assignment
    CMassiveMsg* pSecWrite = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_WRITE);
    pSecWrite->SetOpcode(0xB001);

    CERT_DATA_GROUP grp;
    memset(&grp, 0, sizeof(grp));
    grp.byID = 1;
    strcpy_s(grp.szName, sizeof(grp.szName), "OpsAdmin");
    strcpy_s(grp.szDesc, sizeof(grp.szDesc), "Operations Administrator");

    CERT_DATA_SETTING desc1, desc2;
    memset(&desc1, 0, sizeof(desc1));
    desc1.dwValue = 101;
    strcpy_s(desc1.szName, sizeof(desc1.szName), "ServerProcess_Launch_Shutdown");
    memset(&desc2, 0, sizeof(desc2));
    desc2.dwValue = 102;
    strcpy_s(desc2.szName, sizeof(desc2.szName), "ConcurrentUser_BAN");

    CERT_DATA_GROUP_IP assign1;
    memset(&assign1, 0, sizeof(assign1));
    assign1.byGroupID = 1;
    assign1.dwIP = 101; // grants desc1 only

    // CertData list framing: BYTE 0, (BYTE 1, rec)..., BYTE 2
    WriteByte(pSecWrite, 0);
    WriteByte(pSecWrite, 1); pSecWrite->Write(&grp, (int)sizeof(grp));
    WriteByte(pSecWrite, 2);

    WriteByte(pSecWrite, 0);
    WriteByte(pSecWrite, 1); pSecWrite->Write(&desc1, (int)sizeof(desc1));
    WriteByte(pSecWrite, 1); pSecWrite->Write(&desc2, (int)sizeof(desc2));
    WriteByte(pSecWrite, 2);

    WriteByte(pSecWrite, 0);
    WriteByte(pSecWrite, 1); pSecWrite->Write(&assign1, (int)sizeof(assign1));
    WriteByte(pSecWrite, 2);

    CMassiveMsg* pSecRead = LoopbackMassive(pSecWrite);
    g_SMCSetting.bySecurityGroup = 1;
    CHECK(g_ServerArchitecture.ReadSecurityData(pSecRead));
    pSecRead->Free();

    CHECK(g_ServerArchitecture.FindSecurityGroup(1) != NULL);
    CHECK(strcmp(g_ServerArchitecture.FindSecurityGroup(1)->szName, "OpsAdmin") == 0);
    CHECK(g_ServerArchitecture.HasPermission("ServerProcess_Launch_Shutdown") == true);
    CHECK(g_ServerArchitecture.HasPermission("serverprocess_launch_shutdown") == true);
    CHECK(g_ServerArchitecture.HasPermission("ConcurrentUser_BAN") == false);

    // 2. Build 0xB002 server architecture payload (9 record lists)
    g_ServerArchitecture.SetCurrentDivision(1);
    CMassiveMsg* pArchWrite = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_WRITE);
    pArchWrite->SetOpcode(0xB002);

    CERT_MODULE modGM, modGS;
    memset(&modGM, 0, sizeof(modGM)); modGM.byID = 1; strcpy_s(modGM.szName, sizeof(modGM.szName), "GlobalManager");
    memset(&modGS, 0, sizeof(modGS)); modGS.byID = 2; strcpy_s(modGS.szName, sizeof(modGS.szName), "SR_GameServer");
    WriteByte(pArchWrite, 1); pArchWrite->Write(&modGM, (int)sizeof(modGM));
    WriteByte(pArchWrite, 1); pArchWrite->Write(&modGS, (int)sizeof(modGS));
    WriteByte(pArchWrite, 0);

    CERT_CONTENT content;
    memset(&content, 0, sizeof(content)); content.byID = 22; strcpy_s(content.szName, sizeof(content.szName), "SRO_Vietnam_Official");
    WriteOneRecordList(pArchWrite, content);

    CERT_DIVISION div;
    memset(&div, 0, sizeof(div)); div.byID = 1; strcpy_s(div.szName, sizeof(div.szName), "TestDiv");
    WriteOneRecordList(pArchWrite, div);

    CERT_FARM farm;
    memset(&farm, 0, sizeof(farm)); farm.byID = 1; farm.byDivisionID = 1; strcpy_s(farm.szName, sizeof(farm.szName), "Farm01");
    WriteOneRecordList(pArchWrite, farm);

    CERT_FARM_CONTENT fc;
    memset(&fc, 0, sizeof(fc)); fc.byFarmID = 1; fc.byContentID = 22;
    WriteOneRecordList(pArchWrite, fc);

    CERT_SHARD shard;
    memset(&shard, 0, sizeof(shard));
    shard.wID = 64; shard.byFarmID = 1; shard.byContentID = 22;
    strcpy_s(shard.szName, sizeof(shard.szName), "OpenVSRO");
    shard.w548 = 1000; shard.wManagerID = 7;
    WriteOneRecordList(pArchWrite, shard);

    CERT_MACHINE mach;
    memset(&mach, 0, sizeof(mach));
    mach.dwID = 1; mach.byDivisionID = 1;
    strcpy_s(mach.szName, sizeof(mach.szName), "Node01");
    strcpy_s(mach.szPublicIP, sizeof(mach.szPublicIP), "127.0.0.1");
    strcpy_s(mach.szPrivateIP, sizeof(mach.szPrivateIP), "10.0.0.1");
    WriteOneRecordList(pArchWrite, mach);

    SERVER_BODY bodyGM, bodyGS;
    memset(&bodyGM, 0, sizeof(bodyGM));
    bodyGM.wID = 2; bodyGM.byDivisionID = 1; bodyGM.byFarmID = 1; bodyGM.wShardID = 0;
    bodyGM.dwMachineID = 1; bodyGM.byModuleID = 1; bodyGM.wPort = 15880; bodyGM.nState = SM_BODY_STATE_RUNNING;
    memset(&bodyGS, 0, sizeof(bodyGS));
    bodyGS.wID = 9; bodyGS.byDivisionID = 1; bodyGS.byFarmID = 1; bodyGS.wShardID = 64;
    bodyGS.dwMachineID = 1; bodyGS.byModuleID = 2; bodyGS.wPort = 15889; bodyGS.nState = 0;
    WriteByte(pArchWrite, 1); pArchWrite->Write(&bodyGM, (int)sizeof(bodyGM));
    WriteByte(pArchWrite, 1); pArchWrite->Write(&bodyGS, (int)sizeof(bodyGS));
    WriteByte(pArchWrite, 0);

    SERVER_CORD cord;
    memset(&cord, 0, sizeof(cord));
    cord.dwID = 500; cord.wFromID = 9; cord.wToID = 2; cord.byPrivate = 1; cord.dwStatus = SM_CORD_STATUS_DOWN;
    WriteOneRecordList(pArchWrite, cord);

    CMassiveMsg* pArchRead = LoopbackMassive(pArchWrite);
    CHECK(g_ServerArchitecture.Build(pArchRead));
    pArchRead->Free();

    CHECK(g_ServerArchitecture.GetCurrentDivision() != NULL);
    CHECK(strcmp(g_ServerArchitecture.GetCurrentDivision()->szName, "TestDiv") == 0);
    CHECK(g_ServerArchitecture.FindShard(64) != NULL);
    CHECK(g_ServerArchitecture.FindShard(64)->w548 == 1000);
    CHECK(g_ServerArchitecture.FindServerBody(9) != NULL);
    CHECK(g_ServerArchitecture.FindServerBody(9)->nState == 0);
    CHECK(g_ServerArchitecture.FindServerBody(9)->pModule == g_ServerArchitecture.FindModuleByName("SR_GameServer"));

    // 3. Exercise 0x2005 live body + cord status update
    CMassiveMsg* pStWrite = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_WRITE);
    pStWrite->SetOpcode(0x2005);
    BYTE byFlags = 3; // bodies + cords
    WriteByte(pStWrite, byFlags);
    WriteByte(pStWrite, 0);
    WriteByte(pStWrite, 1);
    WORD wUpBody = 9; DWORD dwStateRun = SM_BODY_STATE_RUNNING;
    pStWrite->Write(&wUpBody, 2); pStWrite->Write(&dwStateRun, 4);
    WriteByte(pStWrite, 2);
    WriteByte(pStWrite, 0);
    WriteByte(pStWrite, 1);
    DWORD dwCordID = 500; DWORD dwCordUp = 1;
    pStWrite->Write(&dwCordID, 4); pStWrite->Write(&dwCordUp, 4);
    WriteByte(pStWrite, 2);

    CMassiveMsg* pStRead = LoopbackMassive(pStWrite);
    g_ServerArchitecture.OnServerStatus(pStRead);
    pStRead->Free();

    CHECK(g_ServerArchitecture.FindServerBody(9)->nState == SM_BODY_STATE_RUNNING);
    WORD wQueryBody = 9;
    DWORD nCords = 0, nUp = 0, nDown = 0;
    g_ServerArchitecture.CountServerCords(&wQueryBody, &nCords, &nUp, &nDown);
    CHECK(nCords == 1 && nUp == 1 && nDown == 0);

    // 4. Exercise 0xB204 live user count update
    CMsg* pUc = g_pBSNet->AllocMsg(FALSE);
    pUc->SetOpcode(0xB204);
    BYTE byDiv = 1; DWORD dwUsers = 42, dwDaily = 120, dwTotal = 9999; BYTE byShCnt = 1;
    WORD wShID = 64, wShUsers = 42;
    *pUc << byDiv << dwUsers << dwDaily << dwTotal << byShCnt << wShID << wShUsers;
    g_ServerArchitecture.OnUserCount(pUc);
    g_pBSNet->ReleaseMsg(pUc);

    SM_DIVISION_STATUS* pDivSt = g_ServerArchitecture.GetDivisionStatus(1);
    SM_SHARD_STATUS* pShSt = g_ServerArchitecture.GetShardStatus(64);
    CHECK(pDivSt && pDivSt->dwUserCount == 42 && pDivSt->dwDailyVisitors == 120 && pDivSt->dwTotalVisitors == 9999);
    CHECK(pShSt && pShSt->dwUserCount == 42);

    // 5. Exercise shard service type updates (0xB012 / 0xB011)
    g_ServerArchitecture.SetShardServiceType(64, SM_SHARD_SERVICE_OPERATING);
    CHECK(g_ServerArchitecture.GetShardServiceType(64) == SM_SHARD_SERVICE_OPERATING);
    g_ServerArchitecture.SetShardServiceType(64, SM_SHARD_SERVICE_EXAMINE);
    CHECK(g_ServerArchitecture.GetShardServiceType(64) == SM_SHARD_SERVICE_EXAMINE);

    g_ServerArchitecture.Clear();
}

static void TestAuditLogAndSettings()
{
    strcpy_s(g_SMCSetting.szUserID, sizeof(g_SMCSetting.szUserID), "ci_operator");
    strcpy_s(g_SMCSetting.szCurrentDir, sizeof(g_SMCSetting.szCurrentDir), "/tmp");
    g_SMCSetting.SetValue("SR_Scheduler", "AutoLoad", "1");
    CHECK(g_SMCSetting.mapSection.find("SR_Scheduler") != g_SMCSetting.mapSection.end());

    g_SMAuditLog.Clear();
    CHECK(g_SMAuditLog.GetCount() == 0);
    g_SMAuditLog.Record("Servers", "Launch Process", "9:SR_GameServer", 0x7006, "Sent", "CI test");
    g_SMAuditLog.Record("Shards", "Rename Shard", "OpenVSRO", 0x7010, "Success", "type=0");
    CHECK(g_SMAuditLog.GetCount() == 2);

    std::vector<SM_AUDIT_ENTRY> snap;
    g_SMAuditLog.GetSnapshot(&snap);
    CHECK(snap.size() == 2);
    CHECK(snap[0].strOperator == "ci_operator");
    CHECK(snap[0].wOpcode == 0x7006);
    CHECK(snap[1].wOpcode == 0x7010);

    // Export TSV to /tmp and verify header + rows
    char szExport[MAX_PATH] = { 0 };
    CHECK(g_SMAuditLog.ExportToFile(szExport, sizeof(szExport)));
    FILE* fp = NULL;
    CHECK(fopen_s(&fp, szExport, "r") == 0 && fp != NULL);
    if (fp)
    {
        char szBuf[512] = { 0 };
        CHECK(fgets(szBuf, sizeof(szBuf), fp) != NULL);
        CHECK(strstr(szBuf, "Timestamp\tOperator\tModule\tAction\tTarget\tOpcode\tResult\tDetails") != NULL);
        int nRows = 0;
        while (fgets(szBuf, sizeof(szBuf), fp) != NULL)
            ++nRows;
        CHECK(nRows == 2);
        fclose(fp);
        remove(szExport);
    }
    g_SMAuditLog.Clear();
    CHECK(g_SMAuditLog.GetCount() == 0);
}

static void TestWireFormatFraming()
{
    // Verify 0x7010 shard rename (type=0) & MaxUser (type=1) match GlobalManager OnMsg_7010
    {
        CMsg* pMsg = g_pBSNet->AllocMsg(FALSE);
        pMsg->SetOpcode(0x7010);
        WORD wShard = 64; BYTE byType = 0; std::string strNew("NewShard");
        *pMsg << wShard << byType << strNew;
        WORD wOutSh = 0; BYTE byOutType = 99; std::string strOut;
        *pMsg >> wOutSh >> byOutType >> strOut;
        CHECK(wOutSh == 64 && byOutType == 0 && strOut == "NewShard" && pMsg->GetUnreadSize() == 0);
        g_pBSNet->ReleaseMsg(pMsg);
    }
    {
        CMsg* pMsg = g_pBSNet->AllocMsg(FALSE);
        pMsg->SetOpcode(0x7010);
        WORD wShard = 64; BYTE byType = 1; WORD wMax = 2500;
        *pMsg << wShard << byType << wMax;
        WORD wOutSh = 0; BYTE byOutType = 99; WORD wOutMax = 0;
        *pMsg >> wOutSh >> byOutType >> wOutMax;
        CHECK(wOutSh == 64 && byOutType == 1 && wOutMax == 2500 && pMsg->GetUnreadSize() == 0);
        g_pBSNet->ReleaseMsg(pMsg);
    }
    // Verify 0xB012 shard service list framing: {BYTE 1, (BYTE 1, WORD shard, BYTE type)..., BYTE 0}
    {
        CMsg* pMsg = g_pBSNet->AllocMsg(FALSE);
        pMsg->SetOpcode(0xB012);
        BYTE b1 = 1, b0 = 0, bType = SM_SHARD_SERVICE_OPERATING;
        WORD wSh = 64;
        *pMsg << b1 << b1 << wSh << bType << b0;
        BYTE byRes = 0, byMore = 0, byOutType = 0; WORD wOutSh = 0;
        *pMsg >> byRes;
        CHECK(byRes == 1);
        *pMsg >> byMore;
        int nSeen = 0;
        while (byMore)
        {
            *pMsg >> wOutSh >> byOutType >> byMore;
            ++nSeen;
        }
        CHECK(nSeen == 1 && wOutSh == 64 && byOutType == SM_SHARD_SERVICE_OPERATING && pMsg->GetUnreadSize() == 0);
        g_pBSNet->ReleaseMsg(pMsg);
    }
    // Verify 0xB200 massive online user list framing + AppendFrom/BeginRead clone for dual consumption
    {
        CMassiveMsg* pWrite = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_WRITE);
        pWrite->SetOpcode(0xB200);
        WriteByte(pWrite, 1); // result OK
        WriteByte(pWrite, 1); // more = 1
        DWORD dwIP = 0x0100007F, dwJID = 777;
        BYTE byIPType = 1, byContent = 22;
        WORD wShard = 64;
        SYSTEMTIME st; memset(&st, 0, sizeof(st)); st.wYear = 2026; st.wMonth = 12; st.wDay = 30;
        pWrite->Write(&dwIP, 4);
        pWrite->Write(&dwJID, 4);
        pWrite->Write(&byIPType, 1);
        pWrite->WriteString("gm_tester");
        pWrite->Write(&byContent, 1);
        pWrite->Write(&wShard, 2);
        pWrite->Write(&st, (int)sizeof(st));
        WriteByte(pWrite, 0); // more = 0

        CMassiveMsg* pRead = LoopbackMassive(pWrite);
        // Clone via AppendFrom + BeginRead (exact technique used by FrameWindow::OnDispatch)
        CMassiveMsg* pMirror = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_WRITE);
        pMirror->SetOpcode(pRead->m_wOpcode);
        CHECK(pMirror->AppendFrom(pRead, TRUE));
        pMirror->BeginRead();

        CMassiveMsg* apStreams[2] = { pMirror, pRead };
        for (int pass = 0; pass < 2; ++pass)
        {
            CMassiveMsg* pCur = apStreams[pass];
            BYTE byRes = 0, byMore = 0, byIPT = 0, byCid = 0;
            DWORD rIP = 0, rJID = 0; WORD rSh = 0, wLen = 0;
            SYSTEMTIME rSt; memset(&rSt, 0, sizeof(rSt));
            pCur->Read(&byRes, 1);
            pCur->Read(&byMore, 1);
            CHECK(byRes == 1 && byMore == 1);
            pCur->Read(&rIP, 4); pCur->Read(&rJID, 4); pCur->Read(&byIPT, 1);
            pCur->Read(&wLen, 2);
            std::vector<char> buf((size_t)wLen + 1, 0);
            pCur->Read(&buf[0], wLen);
            pCur->Read(&byCid, 1); pCur->Read(&rSh, 2); pCur->Read(&rSt, (int)sizeof(rSt));
            pCur->Read(&byMore, 1);
            CHECK(rIP == dwIP && rJID == 777 && strcmp(&buf[0], "gm_tester") == 0 && rSh == 64 && rSt.wYear == 2026 && byMore == 0);
        }
        pMirror->Free();
        pRead->Free();
    }

    // 4. 0x8019 Event Schedule Define massive mirror (SR_ShardManager AQ_ScheduleInit)
    {
        CMassiveMsg* pWrite = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_WRITE);
        pWrite->SetOpcode(0x8019);
        WriteByte(pWrite, 1); // result OK
        DWORD dwNow = 1798500000;
        pWrite->Write(&dwNow, 4);
        WriteByte(pWrite, 1); // more = 1
        DWORD dwDefIdx = 42;
        char szName[0x7C] = { 0 };
        char szDesc[0x7D0] = { 0 };
        strcpy(szName, "UniqueSpawnEvent");
        strcpy(szDesc, "Scheduled Tiger Girl & Cerberus invasion");
        pWrite->Write(&dwDefIdx, 4);
        pWrite->Write(szName, (int)sizeof(szName));
        pWrite->Write(szDesc, (int)sizeof(szDesc));
        WriteByte(pWrite, 0); // end

        CMassiveMsg* pRead = LoopbackMassive(pWrite);
        CMassiveMsg* pMirror = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_WRITE);
        pMirror->SetOpcode(pRead->m_wOpcode);
        CHECK(pMirror->AppendFrom(pRead, TRUE));
        pMirror->BeginRead();

        CMassiveMsg* apStreams[2] = { pMirror, pRead };
        for (int pass = 0; pass < 2; ++pass)
        {
            CMassiveMsg* pCur = apStreams[pass];
            BYTE byRes = 0, byMore = 0;
            DWORD rTime = 0, rIdx = 0;
            char rName[0x7C + 1] = { 0 };
            char rDesc[0x7D0 + 1] = { 0 };
            pCur->Read(&byRes, 1);
            pCur->Read(&rTime, 4);
            pCur->Read(&byMore, 1);
            CHECK(byRes == 1 && rTime == dwNow && byMore == 1);
            pCur->Read(&rIdx, 4);
            pCur->Read(rName, 0x7C);
            pCur->Read(rDesc, 0x7D0);
            pCur->Read(&byMore, 1);
            CHECK(rIdx == 42 && strcmp(rName, "UniqueSpawnEvent") == 0 && byMore == 0);
        }
        pMirror->Free();
        pRead->Free();
    }

    // 5. 0x800A Character Online JID lookup massive mirror (SR_ShardManager OnMsg_400A)
    {
        CMassiveMsg* pWrite = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_WRITE);
        pWrite->SetOpcode(0x800A);
        BYTE byTag = 0x53;
        DWORD dwJID = 9001;
        pWrite->Write(&byTag, 1);
        pWrite->WriteString("HeroChar");
        pWrite->Write(&dwJID, 4);

        CMassiveMsg* pRead = LoopbackMassive(pWrite);
        CMassiveMsg* pMirror = CMassiveMsg::Alloc(ServerFramework::MASSIVE_MODE_WRITE);
        pMirror->SetOpcode(pRead->m_wOpcode);
        CHECK(pMirror->AppendFrom(pRead, TRUE));
        pMirror->BeginRead();

        CMassiveMsg* apStreams[2] = { pMirror, pRead };
        for (int pass = 0; pass < 2; ++pass)
        {
            CMassiveMsg* pCur = apStreams[pass];
            BYTE rTag = 0; WORD rLen = 0; DWORD rJID = 0;
            pCur->Read(&rTag, 1);
            pCur->Read(&rLen, 2);
            std::vector<char> buf((size_t)rLen + 1, 0);
            pCur->Read(&buf[0], rLen);
            pCur->Read(&rJID, 4);
            CHECK(rTag == 0x53 && strcmp(&buf[0], "HeroChar") == 0 && rJID == 9001);
        }
        pMirror->Free();
        pRead->Free();
    }
}

int main()
{
    g_pfnSMLog = TestLogSink;
    CNetEngine net;
    g_pBSNet = &net;

    TestWireStructSizes();
    TestArchitectureSecurityAndLiveUpdates();
    TestAuditLogAndSettings();
    TestWireFormatFraming();

    if (g_nFailed)
    {
        printf("SMCCoreTest: %d FAILED\n", g_nFailed);
        return 1;
    }
    printf("SMCCoreTest: ALL PASSED (logs emitted: %d)\n", g_nLogLines);
    return 0;
}
