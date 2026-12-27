// HTTP and FTP over plain sockets (include\wininet.h).

#include <wininet.h>

#include <netdb.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <string>

static const int TIMEOUT = 30;              // seconds, for each step
static const size_t MAX_ANSWER = 16 << 20;  // bytes of an HTTP answer

struct INTERNET_OBJECT
{
    int fd = -1;                    // an FTP connection, or the data connection of an FTP file
    std::string strText;            // the agent; the body of an HTTP answer; what the FTP server sent
    size_t nRead = 0;
    INTERNET_OBJECT* pFtp = NULL;   // of an FTP file

    ~INTERNET_OBJECT()
    {
        if (fd != -1)
            close(fd);
    }
};

static thread_local std::string s_strLastResponse;

static int FtpAnswer(INTERNET_OBJECT* pFtp);

static int Connect(const std::string& strHost, int nPort)
{
    addrinfo hints = {}, *pList;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(strHost.c_str(), std::to_string(nPort).c_str(), &hints, &pList) != 0)
    {
        SetLastError(ERROR_INTERNET_NAME_NOT_RESOLVED);
        return -1;
    }
    int fd = -1;
    timeval tv = { TIMEOUT, 0 };
    for (addrinfo* p = pList; p && fd == -1; p = p->ai_next)
    {
        fd = socket(p->ai_family, SOCK_STREAM | SOCK_CLOEXEC, 0);
        if (fd == -1)
            continue;
        // The time to send is also the time to connect.
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        if (connect(fd, p->ai_addr, p->ai_addrlen) != 0)
        {
            close(fd);
            fd = -1;
        }
    }
    freeaddrinfo(pList);
    if (fd == -1)
        SetLastError(ERROR_INTERNET_CANNOT_CONNECT);
    return fd;
}

static bool SendAll(int fd, const char* p, size_t n)
{
    while (n)
    {
        ssize_t nSent = send(fd, p, n, MSG_NOSIGNAL);
        if (nSent < 0 && errno == EINTR)
            continue;
        if (nSent <= 0)
        {
            SetLastError(ERROR_INTERNET_CONNECTION_ABORTED);
            return false;
        }
        p += nSent;
        n -= nSent;
    }
    return true;
}

static ssize_t Receive(int fd, std::string* pstr)
{
    char ab[4096];
    ssize_t n;
    while ((n = recv(fd, ab, sizeof(ab), 0)) < 0 && errno == EINTR) {}
    if (n > 0)
        pstr->append(ab, n);
    return n;
}

HINTERNET InternetOpenA(LPCSTR pszAgent, DWORD, LPCSTR, LPCSTR, DWORD)
{
    INTERNET_OBJECT* p = new INTERNET_OBJECT;
    p->strText = pszAgent;
    return p;
}

BOOL InternetCloseHandle(HINTERNET h)
{
    if (!h)
        return FALSE;
    BOOL bResult = TRUE;
    if (h->pFtp)
    {
        // The end of the data connection is the end of the file; the server confirms it.
        close(h->fd);
        h->fd = -1;
        bResult = FtpAnswer(h->pFtp) / 100 == 2;
    }
    delete h;
    return bResult;
}

BOOL InternetGetLastResponseInfoA(LPDWORD pdwError, LPSTR psz, LPDWORD pcch)
{
    *pdwError = 0;
    if (*pcch == 0)
        return FALSE;
    size_t n = s_strLastResponse.copy(psz, *pcch - 1);
    psz[n] = 0;
    *pcch = (DWORD)n;
    return TRUE;
}

// ---------------------------------------------------------------------------------- URLs
namespace
{

struct Url
{
    std::string strScheme, strUser, strPassword, strHost, strPath, strExtra;
    int nPort = 0;

    bool Parse(const std::string& str)
    {
        size_t n = str.find("://");
        for (char c : str)
            if ((unsigned char)c <= ' ')
                return false;
        if (n == std::string::npos)
            return false;
        strScheme = str.substr(0, n);
        size_t nHost = n + 3, nPath = str.find_first_of("/?#", nHost);
        std::string strServer = str.substr(nHost, nPath == std::string::npos ? nPath : nPath - nHost);
        strPath = nPath == std::string::npos ? "" : str.substr(nPath);
        size_t nExtra = strPath.find_first_of("?#");
        if (nExtra != std::string::npos)
        {
            strExtra = strPath.substr(nExtra);
            strPath.erase(nExtra);
        }
        size_t nAt = strServer.rfind('@');
        if (nAt != std::string::npos)
        {
            strUser = strServer.substr(0, nAt);
            strServer.erase(0, nAt + 1);
            size_t nColon = strUser.find(':');
            if (nColon != std::string::npos)
            {
                strPassword = strUser.substr(nColon + 1);
                strUser.erase(nColon);
            }
        }
        size_t nColon = strServer.rfind(':');
        if (nColon != std::string::npos)
        {
            nPort = atoi(strServer.c_str() + nColon + 1);
            strServer.erase(nColon);
        }
        strHost = strServer;
        return !strHost.empty() && nPort >= 0 && nPort <= 65535;
    }
};

} // namespace

BOOL InternetCrackUrlA(LPCSTR pszURL, DWORD, DWORD, URL_COMPONENTSA* p)
{
    Url url;
    if (!url.Parse(pszURL))
    {
        SetLastError(ERROR_INTERNET_INVALID_URL);
        return FALSE;
    }
    auto copy = [](const std::string& str, LPSTR psz, DWORD* pcch)
    {
        if (str.size() >= *pcch)
            return false;
        memcpy(psz, str.c_str(), str.size() + 1);
        *pcch = (DWORD)str.size();
        return true;
    };
    if (!copy(url.strScheme, p->lpszScheme, &p->dwSchemeLength)
        || !copy(url.strHost, p->lpszHostName, &p->dwHostNameLength)
        || !copy(url.strUser, p->lpszUserName, &p->dwUserNameLength)
        || !copy(url.strPassword, p->lpszPassword, &p->dwPasswordLength)
        || !copy(url.strPath, p->lpszUrlPath, &p->dwUrlPathLength)
        || !copy(url.strExtra, p->lpszExtraInfo, &p->dwExtraInfoLength))
    {
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return FALSE;
    }
    p->nPort = (INTERNET_PORT)url.nPort;
    return TRUE;
}

// The characters Windows escapes in a part of a path.
HRESULT UrlEscapeA(LPCSTR psz, LPSTR pszOut, DWORD* pcch, DWORD)
{
    std::string str;
    for (; *psz; ++psz)
    {
        unsigned char c = *psz;
        if (c <= ' ' || c >= 127 || strchr("<>\"{}|\\^][`&/?#", c))
        {
            char sz[4];
            snprintf(sz, sizeof(sz), "%%%02X", c);
            str += sz;
        }
        else
            str += (char)c;
    }
    if (str.size() >= *pcch)
    {
        *pcch = (DWORD)str.size() + 1;
        return (HRESULT)0x80004003;     // E_POINTER
    }
    memcpy(pszOut, str.c_str(), str.size() + 1);
    *pcch = (DWORD)str.size();
    return S_OK;
}

// ---------------------------------------------------------------------------------- HTTP
// The value of a header, "" without it. strHead ends in an empty line.
static std::string Header(const std::string& strHead, const char* pszName)
{
    size_t nName = strlen(pszName);
    for (size_t n = strHead.find('\n'); n != std::string::npos; n = strHead.find('\n', n + 1))
    {
        const char* p = strHead.c_str() + n + 1;
        if (strncasecmp(p, pszName, nName) != 0 || p[nName] != ':')
            continue;
        p += nName + 1;
        p += strspn(p, " \t");
        return std::string(p, strcspn(p, "\r\n"));
    }
    return "";
}

// One GET with the whole answer. HTTP/1.0: the answer is not in chunks and ends with the connection.
static bool Get(const std::string& strAgent, const Url& url, std::string* pstrHead, std::string* pstrBody)
{
    int fd = Connect(url.strHost, url.nPort ? url.nPort : 80);
    if (fd == -1)
        return false;
    std::string strRequest = "GET " + (url.strPath.empty() ? "/" : url.strPath) + url.strExtra.substr(0, url.strExtra.find('#'))
        + " HTTP/1.0\r\nUser-Agent: " + strAgent + "\r\nHost: " + url.strHost
        + (url.nPort ? ":" + std::to_string(url.nPort) : "") + "\r\nPragma: no-cache\r\nConnection: close\r\n\r\n";
    std::string strAnswer;
    ssize_t n = -1;
    if (SendAll(fd, strRequest.data(), strRequest.size()))
        while ((n = Receive(fd, &strAnswer)) > 0 && strAnswer.size() < MAX_ANSWER) {}
    close(fd);
    size_t nEnd = strAnswer.find("\r\n\r\n");
    if (n == 0 && nEnd != std::string::npos && strAnswer.compare(0, 5, "HTTP/") == 0)
    {
        *pstrHead = strAnswer.substr(0, nEnd + 4);
        *pstrBody = strAnswer.substr(nEnd + 4);
        std::string strLength = Header(*pstrHead, "Content-Length");
        if (strLength.empty() || strtoull(strLength.c_str(), NULL, 10) <= pstrBody->size())
            return true;
    }
    SetLastError(ERROR_INTERNET_CONNECTION_ABORTED);
    return false;
}

HINTERNET InternetOpenUrlA(HINTERNET hInternet, LPCSTR pszURL, LPCSTR, DWORD, DWORD, DWORD_PTR)
{
    std::string strURL = pszURL;
    for (int nRedirect = 0; nRedirect < 5; ++nRedirect)
    {
        Url url;
        if (!url.Parse(strURL))
        {
            SetLastError(ERROR_INTERNET_INVALID_URL);
            return NULL;
        }
        if (strcasecmp(url.strScheme.c_str(), "http") != 0)
        {
            SetLastError(ERROR_INTERNET_SECURITY_CHANNEL_ERROR);
            return NULL;
        }
        std::string strHead, strBody;
        if (!Get(hInternet->strText, url, &strHead, &strBody))
            return NULL;
        int nStatus = atoi(strHead.c_str() + strHead.find(' ') + 1);
        std::string strLocation = Header(strHead, "Location");
        if ((nStatus == 301 || nStatus == 302 || nStatus == 303 || nStatus == 307 || nStatus == 308)
            && !strLocation.empty())
        {
            if (strLocation[0] == '/')
                strLocation = "http://" + url.strHost + (url.nPort ? ":" + std::to_string(url.nPort) : "") + strLocation;
            strURL = strLocation;
            continue;
        }
        INTERNET_OBJECT* p = new INTERNET_OBJECT;
        p->strText = strBody;
        return p;
    }
    SetLastError(12156);        // ERROR_INTERNET_REDIRECT_FAILED
    return NULL;
}

BOOL InternetQueryDataAvailable(HINTERNET hFile, LPDWORD pdwAvailable, DWORD, DWORD_PTR)
{
    *pdwAvailable = (DWORD)(hFile->strText.size() - hFile->nRead);
    return TRUE;
}

BOOL InternetReadFile(HINTERNET hFile, LPVOID pBuffer, DWORD nBytes, LPDWORD pdwRead)
{
    *pdwRead = (DWORD)hFile->strText.copy((char*)pBuffer, nBytes, hFile->nRead);
    hFile->nRead += *pdwRead;
    return TRUE;
}

// ---------------------------------------------------------------------------------- FTP
// The code of the next answer, 0 when the connection is gone. An answer of several lines ends with
// a line of its code and a space.
static int FtpAnswer(INTERNET_OBJECT* pFtp)
{
    s_strLastResponse.clear();
    for (std::string strCode;;)
    {
        size_t nEnd;
        while ((nEnd = pFtp->strText.find('\n')) == std::string::npos)
        {
            if (pFtp->strText.size() > 65536 || Receive(pFtp->fd, &pFtp->strText) <= 0)
            {
                SetLastError(ERROR_INTERNET_CONNECTION_ABORTED);
                return 0;
            }
        }
        std::string strLine = pFtp->strText.substr(0, nEnd + 1);
        pFtp->strText.erase(0, nEnd + 1);
        s_strLastResponse += strLine;
        if (strCode.empty())
            strCode = strLine.substr(0, 3);
        if (strLine.compare(0, 3, strCode) == 0 && (strLine.size() < 4 || strLine[3] != '-'))
        {
            int nCode = atoi(strCode.c_str());
            if (nCode >= 400)
                SetLastError(ERROR_INTERNET_EXTENDED_ERROR);
            return nCode;
        }
    }
}

static int FtpCommand(INTERNET_OBJECT* pFtp, const char* pszCommand, const std::string& strArgument = "")
{
    if (strArgument.find_first_of("\r\n") != std::string::npos)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return 0;
    }
    std::string str = pszCommand + (strArgument.empty() ? "" : " " + strArgument) + "\r\n";
    return SendAll(pFtp->fd, str.data(), str.size()) ? FtpAnswer(pFtp) : 0;
}

HINTERNET InternetConnectA(HINTERNET, LPCSTR pszHost, INTERNET_PORT nPort, LPCSTR pszUser, LPCSTR pszPassword,
                           DWORD, DWORD, DWORD_PTR)
{
    int fd = Connect(pszHost, nPort ? nPort : 21);
    if (fd == -1)
        return NULL;
    INTERNET_OBJECT* p = new INTERNET_OBJECT;
    p->fd = fd;
    bool bUser = pszUser && *pszUser;
    int nCode = FtpAnswer(p) / 100 == 2 ? FtpCommand(p, "USER", bUser ? pszUser : "anonymous") : 0;
    if (nCode == 331)
        nCode = FtpCommand(p, "PASS", bUser ? pszPassword : "anonymous@");
    if (nCode / 100 == 2)
        return p;
    delete p;
    return NULL;
}

BOOL FtpSetCurrentDirectoryA(HINTERNET hFtp, LPCSTR pszDir)
{
    return FtpCommand(hFtp, "CWD", pszDir) / 100 == 2;
}

BOOL FtpDeleteFileA(HINTERNET hFtp, LPCSTR pszFile)
{
    return FtpCommand(hFtp, "DELE", pszFile) / 100 == 2;
}

HINTERNET FtpOpenFileA(HINTERNET hFtp, LPCSTR pszFile, DWORD, DWORD, DWORD_PTR)
{
    if (FtpCommand(hFtp, "TYPE", "I") / 100 != 2 || FtpCommand(hFtp, "PASV") != 227)
        return NULL;
    unsigned an[6];
    size_t n = s_strLastResponse.find('(');
    if (n == std::string::npos || sscanf(s_strLastResponse.c_str() + n, "(%u,%u,%u,%u,%u,%u", &an[0], &an[1], &an[2],
                                         &an[3], &an[4], &an[5]) != 6)
    {
        SetLastError(ERROR_INTERNET_EXTENDED_ERROR);
        return NULL;
    }
    // To the server itself, whatever address it names.
    sockaddr_storage peer;
    socklen_t nPeer = sizeof(peer);
    char szHost[NI_MAXHOST];
    if (getpeername(hFtp->fd, (sockaddr*)&peer, &nPeer) != 0
        || getnameinfo((sockaddr*)&peer, nPeer, szHost, sizeof(szHost), NULL, 0, NI_NUMERICHOST) != 0)
    {
        SetLastError(ERROR_INTERNET_CONNECTION_ABORTED);
        return NULL;
    }
    int fd = Connect(szHost, (an[4] & 0xFF) * 256 + (an[5] & 0xFF));
    if (fd == -1)
        return NULL;
    INTERNET_OBJECT* p = new INTERNET_OBJECT;
    p->fd = fd;
    if (FtpCommand(hFtp, "STOR", pszFile) / 100 != 1)
    {
        delete p;
        return NULL;
    }
    p->pFtp = hFtp;
    return p;
}

BOOL InternetWriteFile(HINTERNET hFile, LPCVOID pBuffer, DWORD nBytes, LPDWORD pdwWritten)
{
    *pdwWritten = 0;
    if (!SendAll(hFile->fd, (const char*)pBuffer, nBytes))
        return FALSE;
    *pdwWritten = nBytes;
    return TRUE;
}
