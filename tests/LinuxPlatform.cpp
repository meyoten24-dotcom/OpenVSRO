// The Windows functions of Platform\Linux that BSLib does not use itself: queues, timers, processes,
// names, .ini files, counters, HTTP and FTP. Linux only (Platform\Linux\build.py).

#include <windows.h>
#include <pdh.h>
#include <tlhelp32.h>
#include <wininet.h>

#include <netinet/in.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <unistd.h>

#include <string>
#include <thread>
#include <vector>

static int g_nFailed;

#define CHECK(x) ((x) ? (void)0 : (void)(++g_nFailed, printf("LinuxPlatform: line %d: %s (error %u)\n", __LINE__, #x, GetLastError())))

static void TestQueue()
{
    HANDLE hPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 0);
    DWORD dwBytes;
    ULONG_PTR ulKey;
    LPOVERLAPPED p;
    CHECK(!GetQueuedCompletionStatus(hPort, &dwBytes, &ulKey, &p, 20) && GetLastError() == WAIT_TIMEOUT && !p);
    std::vector<std::thread> threads;
    for (int t = 0; t < 4; ++t)
        threads.emplace_back([hPort] {
            for (int i = 0; i < 10000; ++i)
                PostQueuedCompletionStatus(hPort, 1, i, NULL);
        });
    ULONG_PTR ulSum = 0;
    for (int i = 0; i < 40000; ++i)
        ulSum += GetQueuedCompletionStatus(hPort, &dwBytes, &ulKey, &p, 5000) ? ulKey : 0;
    for (std::thread& t : threads)
        t.join();
    CHECK(ulSum == 4ull * (9999 * 10000 / 2));
    CloseHandle(hPort);
    CHECK(!PostQueuedCompletionStatus(hPort, 1, 1, NULL));
}

static volatile LONG g_nTicks;

static void OnTimer(PVOID pStep, BOOLEAN)
{
    InterlockedExchangeAdd(&g_nTicks, (LONG)(LONG_PTR)pStep);
}

static void TestTimer()
{
    HANDLE hOften, hOnce;
    CHECK(CreateTimerQueueTimer(&hOften, NULL, OnTimer, (PVOID)1, 20, 20, 0));
    CHECK(CreateTimerQueueTimer(&hOnce, NULL, OnTimer, (PVOID)1000, 30, 0, 0));
    Sleep(500);
    CHECK(DeleteTimerQueueTimer(NULL, hOften, NULL));
    Sleep(50);
    LONG n = g_nTicks;
    CHECK(n >= 1010 && n <= 1026);
    Sleep(100);
    CHECK(g_nTicks == n);
}

static void TestProcess()
{
    PROCESS_INFORMATION pi = {};
    STARTUPINFOA si = {};
    // cat ends at once: it has nothing to read. The name has the form the servers use.
    char szProgram[] = "\\BIN\\Cat.exe";
    CHECK(CreateProcessA(szProgram, szProgram, NULL, NULL, FALSE, 0, NULL, "\\tmp", &si, &pi));
    CHECK(WaitForSingleObject(pi.hProcess, 5000) == WAIT_OBJECT_0);
    CHECK(WaitForSingleObject(pi.hThread, 5000) == WAIT_OBJECT_0);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    char szNone[] = "\\bin\\there is none.exe";
    CHECK(!CreateProcessA(szNone, szNone, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi));
    CHECK(GetLastError() == ERROR_FILE_NOT_FOUND);

    pid_t nChild = fork();
    if (nChild == 0)
        for (;;)
            pause();
    HANDLE hChild = OpenProcess(SYNCHRONIZE | PROCESS_TERMINATE, FALSE, nChild);
    CHECK(WaitForSingleObject(hChild, 50) == WAIT_TIMEOUT);
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pe;
    bool bFound = false;
    for (BOOL b = Process32First(hSnapshot, &pe); b; b = Process32Next(hSnapshot, &pe))
        bFound |= pe.th32ProcessID == (DWORD)nChild && strcmp(pe.szExeFile, "LinuxPlatform.exe") == 0;
    CloseHandle(hSnapshot);
    CHECK(bFound);
    CHECK(TerminateProcess(hChild, 1) && WaitForSingleObject(hChild, 5000) == WAIT_OBJECT_0);
    CloseHandle(hChild);
    waitpid(nChild, NULL, 0);
}

static void TestNames()
{
    HANDLE hFirst = CreateSemaphoreA(NULL, 0, 1, "Global\\OpenVSRO.LinuxPlatform");
    CHECK(hFirst && GetLastError() == ERROR_SUCCESS);
    HANDLE hSecond = CreateSemaphoreA(NULL, 0, 1, "Global\\OpenVSRO.LinuxPlatform");
    CHECK(hSecond && GetLastError() == ERROR_ALREADY_EXISTS);
    CloseHandle(hSecond);
    CloseHandle(hFirst);
    hFirst = CreateSemaphoreA(NULL, 0, 1, "Global\\OpenVSRO.LinuxPlatform");
    CHECK(GetLastError() == ERROR_SUCCESS);
    CloseHandle(hFirst);
}

static void TestCrt()
{
    // The numbers of the Microsoft library.
    static const int s_anFirst[] = { 41, 18467, 6334, 26500, 19169 };
    srand(1);
    for (int n : s_anFirst)
        CHECK(rand() == n);
    // The target is an argument too, below and above the size of the stack buffer.
    char sz[4000] = "SELECT ";
    StringCchPrintfA(sz, sizeof(sz), "%s%s,", sz, "a");
    CHECK(!strcmp(sz, "SELECT a,"));
    sprintf_s(sz, "%sFROM %s", sz, "t");
    CHECK(!strcmp(sz, "SELECT a,FROM t"));
    for (int i = 0; i < 300; ++i)
        StringCchPrintfA(sz, sizeof(sz), "%s%08d,", sz, i);
    CHECK(strlen(sz) == 15 + 300 * 9 && !strncmp(sz, "SELECT a,FROM t00000000,00000001,", 33));
    CHECK(StringCchPrintfA(sz, 10, "%s", sz) == STRSAFE_E_INSUFFICIENT_BUFFER && !strcmp(sz, "SELECT a,"));
    strcpy(sz, sz + 7);
    CHECK(!strcmp(sz, "a,"));
    CHECK(strcpy_s(sz, sz) == 0 && !strcmp(sz, "a,"));
    int nOther = 0;
    std::thread([&] { nOther = rand(); }).join();
    CHECK(nOther == 41);
    CHECK(atol("4294967295") == INT_MAX && atoi("-99999999999") == INT_MIN && atoi("12x") == 12);
    CHECK(strtoul("4294967295", NULL, 10) == 0xFFFFFFFF && strtoul("-1", NULL, 10) == 0xFFFFFFFF);
    CHECK(strtoul("99999999999", NULL, 10) == 0xFFFFFFFF && strtol("0x10", NULL, 0) == 16);
    CHECK(sizeof(LONG) == 4 && sizeof(DWORD) == 4 && sizeof(wchar_t) == 2 && sizeof(__time32_t) == 4);
    HANDLE hEvent = CreateEventA(NULL, TRUE, TRUE, NULL);
    CHECK(WaitForSingleObject(IntToPtr(PtrToInt(hEvent)), 0) == WAIT_OBJECT_0);
    CloseHandle(hEvent);
    CHECK(WaitForSingleObject(hEvent, 0) == WAIT_FAILED);
}

static void TestFiles()
{
    std::string strFile = "/tmp/LinuxPlatform." + std::to_string(getpid()) + ".ini";
    FILE* f = fopen(strFile.c_str(), "w");
    fputs("ip = 1.1.1.1\r\n[Other]\r\nip=2.2.2.2\r\n[Billing]\r\n;ip=3.3.3.3\r\nIP = \"10.0.0.1\" \r\nport=0x10\r\n[billing]\r\ntype=5\r\n", f);
    fclose(f);
    char sz[16];
    CHECK(GetPrivateProfileStringA("billing", "ip", "none", sz, 16, strFile.c_str()) == 8 && !strcmp(sz, "10.0.0.1"));
    CHECK(GetPrivateProfileStringA("billing", "ip", "none", sz, 4, strFile.c_str()) == 3 && !strcmp(sz, "10."));
    CHECK(GetPrivateProfileIntA("billing", "port", 7, strFile.c_str()) == 16);
    CHECK(GetPrivateProfileIntA("billing", "type", 7, strFile.c_str()) == 7);
    CHECK(GetPrivateProfileIntA("billing", "port", 7, "/tmp/there is none.ini") == 7);
    unlink(strFile.c_str());
}

static void TestCounters()
{
    PDH_HQUERY hQuery;
    PDH_HCOUNTER hProcessor, hMemory;
    PDH_FMT_COUNTERVALUE value;
    PDH_RAW_COUNTER aRaw[3];
    PDH_STATISTICS stats;
    CHECK(PdhOpenQueryA(NULL, 1, &hQuery) == ERROR_SUCCESS);
    CHECK(PdhAddCounterA(hQuery, "\\Processor(_Total)\\% Processor Time", 0, &hProcessor) == ERROR_SUCCESS);
    CHECK(PdhAddCounterA(hQuery, "\\Memory\\Committed Bytes", 0, &hMemory) == ERROR_SUCCESS);
    CHECK(PdhAddCounterA(hQuery, "\\Memory\\Other", 0, &hMemory) != ERROR_SUCCESS);
    for (int i = 0; i < 3; ++i)
    {
        CHECK(PdhCollectQueryData(hQuery) == ERROR_SUCCESS);
        CHECK((PdhGetFormattedCounterValue(hProcessor, PDH_FMT_LARGE, NULL, &value) == ERROR_SUCCESS) == (i > 0));
        CHECK(PdhGetRawCounterValue(hProcessor, NULL, &aRaw[i]) == ERROR_SUCCESS);
        Sleep(100);
    }
    CHECK(value.largeValue >= 0 && value.largeValue <= 100);
    CHECK(PdhComputeCounterStatistics(hProcessor, PDH_FMT_LARGE, 0, 3, aRaw, &stats) == ERROR_SUCCESS);
    CHECK(stats.count == 2 && stats.min.largeValue <= stats.mean.largeValue && stats.mean.largeValue <= stats.max.largeValue);
    CHECK(PdhGetFormattedCounterValue(hMemory, PDH_FMT_LARGE, NULL, &value) == ERROR_SUCCESS && value.largeValue > 1 << 20);
    PdhCloseQuery(hQuery);
}

// A server on a port of its own: runs fn with each of nConnections accepted sockets.
template <class F> static int Serve(std::thread* pThread, int nConnections, F fn)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in address = {};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t n = sizeof(address);
    CHECK(bind(fd, (sockaddr*)&address, n) == 0 && listen(fd, 5) == 0 && getsockname(fd, (sockaddr*)&address, &n) == 0);
    *pThread = std::thread([=] {
        for (int i = 0; i < nConnections; ++i)
        {
            int nSocket = accept(fd, NULL, NULL);
            fn(nSocket);
            close(nSocket);
        }
        close(fd);
    });
    return ntohs(address.sin_port);
}

static std::string ReadUntil(int fd, const char* pszEnd)
{
    std::string str;
    char c;
    while (str.find(pszEnd) == std::string::npos && recv(fd, &c, 1, 0) == 1)
        str += c;
    return str;
}

static std::string Fetch(const std::string& strURL)
{
    HINTERNET hInternet = InternetOpenA("Test", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
    HINTERNET hURL = InternetOpenUrlA(hInternet, strURL.c_str(), NULL, 0, INTERNET_FLAG_RELOAD, 0);
    std::string str = "error";
    if (hURL)
    {
        DWORD dwAvailable, dwRead;
        str.clear();
        do
        {
            char ab[256];
            InternetQueryDataAvailable(hURL, &dwAvailable, 0, 0);
            InternetReadFile(hURL, ab, dwAvailable < 256 ? dwAvailable : 256, &dwRead);
            str.append(ab, dwRead);
        } while (dwRead);
        InternetCloseHandle(hURL);
    }
    InternetCloseHandle(hInternet);
    return str;
}

static void TestHttp()
{
    std::thread server;
    int nPort = Serve(&server, 4, [](int fd) {
        std::string strRequest = ReadUntil(fd, "\r\n\r\n"), strAnswer;
        if (strRequest.compare(0, 18, "GET /a.asp?JID=1 H") == 0)
            strAnswer = "HTTP/1.1 200 OK\r\ncontent-length: 3\r\n\r\n1:5";
        else if (strRequest.compare(0, 9, "GET /old ") == 0)
            strAnswer = "HTTP/1.1 302 Found\r\nLocation: /a.asp?JID=1\r\n\r\n";
        else
            strAnswer = "HTTP/1.1 200 OK\r\nContent-Length: 100\r\n\r\ncut off";
        send(fd, strAnswer.data(), strAnswer.size(), 0);
    });
    std::string strHost = "http://127.0.0.1:" + std::to_string(nPort);
    CHECK(Fetch(strHost + "/a.asp?JID=1") == "1:5");
    CHECK(Fetch(strHost + "/old") == "1:5");
    CHECK(Fetch(strHost + "/cut") == "error");
    server.join();
    CHECK(Fetch(strHost + "/") == "error" && GetLastError() == ERROR_INTERNET_CANNOT_CONNECT);
    CHECK(Fetch("https://127.0.0.1/") == "error" && GetLastError() == ERROR_INTERNET_SECURITY_CHANNEL_ERROR);
    CHECK(Fetch("nothing") == "error" && GetLastError() == ERROR_INTERNET_INVALID_URL);
    char sz[64];
    DWORD cch = sizeof(sz);
    CHECK(UrlEscapeA("a b&c/\xE4", sz, &cch, URL_ESCAPE_SEGMENT_ONLY) == S_OK && !strcmp(sz, "a%20b%26c%2F%E4"));
}

static void TestFtp()
{
    std::thread server, data;
    static std::string s_strFile, s_strLog;
    int nData = Serve(&data, 1, [](int fd) { s_strFile = ReadUntil(fd, "nothing ends it"); });
    int nPort = Serve(&server, 1, [&](int fd) {
        auto say = [fd](const std::string& str) { send(fd, str.data(), str.size(), 0); };
        say("220-Welcome\r\n220 ready\r\n");
        for (std::string str; !(str = ReadUntil(fd, "\r\n")).empty();)
        {
            s_strLog += str.substr(0, str.size() - 2) + ";";
            std::string strCommand = str.substr(0, 4);
            if (strCommand == "USER")
                say("331 password\r\n");
            else if (strCommand == "PASV")
                say("227 Passive (10,9,8,7," + std::to_string(nData / 256) + "," + std::to_string(nData % 256) + ")\r\n");
            else if (strCommand == "STOR")
            {
                say("150 go\r\n");
                data.join();
                say("226 done\r\n");
            }
            else if (strCommand == "DELE")
                say("550 no such file\r\n");
            else
                say("230 fine\r\n");
        }
    });
    URL_COMPONENTSA url = {};
    char szScheme[16], szHost[64], szUser[16], szPassword[16], szPath[16], szExtra[16];
    url.lpszScheme = szScheme, url.dwSchemeLength = 16;
    url.lpszHostName = szHost, url.dwHostNameLength = 64;
    url.lpszUserName = szUser, url.dwUserNameLength = 16;
    url.lpszPassword = szPassword, url.dwPasswordLength = 16;
    url.lpszUrlPath = szPath, url.dwUrlPathLength = 16;
    url.lpszExtraInfo = szExtra, url.dwExtraInfoLength = 16;
    CHECK(InternetCrackUrlA(("ftp://me:secret@127.0.0.1:" + std::to_string(nPort) + "/x").c_str(), 0, 0, &url));
    CHECK(url.nPort == nPort && !strcmp(szHost, "127.0.0.1") && !strcmp(szUser, "me") && !strcmp(szPassword, "secret"));
    HINTERNET hFtp = InternetConnectA(NULL, szHost, url.nPort, szUser, szPassword, INTERNET_SERVICE_FTP, 0, 0);
    CHECK(hFtp && FtpSetCurrentDirectoryA(hFtp, "./DIR"));
    HINTERNET hFile = FtpOpenFileA(hFtp, "f.bin", GENERIC_WRITE, FTP_TRANSFER_TYPE_BINARY, 0);
    DWORD dwWritten;
    CHECK(hFile && InternetWriteFile(hFile, "\0\1\2", 3, &dwWritten) && dwWritten == 3);
    CHECK(InternetCloseHandle(hFile));
    CHECK(!FtpDeleteFileA(hFtp, "g.bin") && GetLastError() == ERROR_INTERNET_EXTENDED_ERROR);
    char szResponse[64];
    DWORD dwError, cch = sizeof(szResponse);
    CHECK(InternetGetLastResponseInfoA(&dwError, szResponse, &cch) && !strcmp(szResponse, "550 no such file\r\n"));
    CHECK(!FtpDeleteFileA(hFtp, "g\r\nDELE f"));
    InternetCloseHandle(hFtp);
    server.join();
    CHECK(s_strFile == std::string("\0\1\2", 3));
    CHECK(s_strLog == "USER me;PASS secret;CWD ./DIR;TYPE I;PASV;STOR f.bin;DELE g.bin;");
}

int main()
{
    TestQueue();
    TestTimer();
    TestProcess();
    TestNames();
    TestCrt();
    TestFiles();
    TestCounters();
    TestHttp();
    TestFtp();
    printf("LinuxPlatform: %s\n", g_nFailed ? "failed" : "right");
    return g_nFailed != 0;
}
