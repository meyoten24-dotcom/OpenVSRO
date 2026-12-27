// Files of the Windows API on Linux (include\windows.h).

#include <windows.h>
#include <direct.h>

#include <dirent.h>
#include <fcntl.h>
#include <fnmatch.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

#include "Handle.h"
#include "Path.h"

#undef fopen

// ---------------------------------------------------------------------------------- paths
// The data names the files in any case: a folder is read once and its names are kept without case
// until the folder changes.
namespace
{

struct Folder
{
    timespec tChanged;
    std::unordered_map<std::string, std::string> names;     // lower case, the real name
};

std::string LowerCase(std::string s)
{
    for (char& c : s)
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    return s;
}

// The real name of a file of the folder, or false.
bool FindName(const std::string& strFolder, const std::string& strName, std::string& strReal)
{
    static std::mutex* s_pLock = new std::mutex;
    static std::unordered_map<std::string, Folder>* s_pFolders = new std::unordered_map<std::string, Folder>;

    struct stat st;
    if (stat(strFolder.c_str(), &st) != 0)
        return false;
    std::lock_guard<std::mutex> lock(*s_pLock);
    Folder& folder = (*s_pFolders)[strFolder];
    if (folder.names.empty() || folder.tChanged.tv_sec != st.st_mtim.tv_sec ||
        folder.tChanged.tv_nsec != st.st_mtim.tv_nsec)
    {
        folder.names.clear();
        folder.tChanged = st.st_mtim;
        DIR* pDir = opendir(strFolder.c_str());
        if (!pDir)
            return false;
        while (dirent* pEntry = readdir(pDir))
            folder.names.emplace(LowerCase(pEntry->d_name), pEntry->d_name);
        closedir(pDir);
    }
    auto it = folder.names.find(LowerCase(strName));
    if (it == folder.names.end())
        return false;
    strReal = it->second;
    return true;
}

} // namespace

std::string BSPath(const char* pszPath)
{
    std::string strPath = pszPath ? pszPath : "";
    for (char& c : strPath)
        if (c == '\\')
            c = '/';
    struct stat st;
    if (strPath.empty() || lstat(strPath.c_str(), &st) == 0)
        return strPath;

    // Part by part; the first one that does not exist in any case ends the search.
    std::string strReal = strPath[0] == '/' ? "/" : "";
    for (size_t i = 0; i < strPath.size();)
    {
        size_t nEnd = strPath.find('/', i);
        if (nEnd == std::string::npos)
            nEnd = strPath.size();
        std::string strPart = strPath.substr(i, nEnd - i);
        i = nEnd + 1;
        if (strPart.empty())
            continue;
        std::string strName;
        std::string strNext = strReal + strPart;
        if (lstat(strNext.c_str(), &st) != 0)
        {
            if (!FindName(strReal.empty() ? "." : strReal, strPart, strName))
                return i < strPath.size() ? strNext + "/" + strPath.substr(i) : strNext;
            strNext = strReal + strName;
        }
        strReal = strNext;
        if (i < strPath.size())
            strReal += '/';
    }
    return strReal;
}

FILE* BS_fopen(const char* pszPath, const char* pszMode)
{
    // "t" (text mode) and what follows "," are the Microsoft ones; the files are read as they are.
    std::string strMode;
    for (const char* p = pszMode; *p && *p != ','; ++p)
        if (*p != 't')
            strMode += *p;
    return fopen(BSPath(pszPath).c_str(), (strMode + "e").c_str());
}

// ---------------------------------------------------------------------------------- open files
namespace
{

struct File : CHandleObject
{
    int fd = -1;
    virtual ~File()
    {
        if (fd != -1)
            close(fd);
    }
};

struct Mapping : CHandleObject
{
    int       fd = -1;
    bool      bWrite = false;
    ULONGLONG nSize = 0;
    virtual ~Mapping()
    {
        if (fd != -1)
            close(fd);
    }
};

struct Find : CHandleObject
{
    std::string strFolder;
    std::vector<std::string> names;
    size_t nNext = 0;
};

std::mutex g_viewLock;
std::map<const void*, size_t>& Views()
{
    static std::map<const void*, size_t>* s_pViews = new std::map<const void*, size_t>;
    return *s_pViews;
}

void ToFileTime(const timespec& ts, FILETIME* pft)
{
    LONGLONG n = ts.tv_sec * 10000000LL + ts.tv_nsec / 100 + 116444736000000000LL;
    pft->dwLowDateTime = (DWORD)n;
    pft->dwHighDateTime = (DWORD)(n >> 32);
}

DWORD Attributes(const struct stat& st)
{
    DWORD dw = S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_ARCHIVE;
    if (!(st.st_mode & 0222))
        dw |= FILE_ATTRIBUTE_READONLY;
    return dw;
}

} // namespace

// A handle that owns the open file fd, and the file of a handle (-1: none).
HANDLE BSFileHandle(int fd)
{
    if (fd == -1)
        return INVALID_HANDLE_VALUE;
    std::shared_ptr<File> p = std::make_shared<File>();
    p->fd = fd;
    HANDLE hFile = NewHandle(p);
    return hFile ? hFile : INVALID_HANDLE_VALUE;
}

int BSFileOf(HANDLE hFile)
{
    std::shared_ptr<File> p = GetHandleObject<File>(hFile);
    return p ? p->fd : -1;
}

HANDLE CreateFileA(LPCSTR pszPath, DWORD dwAccess, DWORD, LPSECURITY_ATTRIBUTES, DWORD dwCreation,
                   DWORD, HANDLE)
{
    if (strcmp(pszPath, "CONOUT$") == 0)
        return BSFileHandle(dup(1));
    if (strcmp(pszPath, "CONIN$") == 0)
        return BSFileHandle(dup(0));
    int nFlags = O_CLOEXEC;
    if ((dwAccess & GENERIC_WRITE) && (dwAccess & GENERIC_READ))
        nFlags |= O_RDWR;
    else
        nFlags |= (dwAccess & GENERIC_WRITE) ? O_WRONLY : O_RDONLY;
    std::string strPath = BSPath(pszPath);
    struct stat st;
    bool bExists = stat(strPath.c_str(), &st) == 0;
    switch (dwCreation)
    {
    case CREATE_NEW:        nFlags |= O_CREAT | O_EXCL; break;
    case CREATE_ALWAYS:     nFlags |= O_CREAT | O_TRUNC; break;
    case OPEN_ALWAYS:       nFlags |= O_CREAT; break;
    case TRUNCATE_EXISTING: nFlags |= O_TRUNC; break;
    }
    if (bExists && S_ISDIR(st.st_mode))
    {
        SetLastError(ERROR_ACCESS_DENIED);
        return INVALID_HANDLE_VALUE;
    }
    int fd = open(strPath.c_str(), nFlags, 0666);
    if (fd == -1)
    {
        FailErrno();
        if (dwCreation == CREATE_NEW && GetLastError() == ERROR_ALREADY_EXISTS)
            SetLastError(ERROR_FILE_EXISTS);
        return INVALID_HANDLE_VALUE;
    }
    HANDLE hFile = BSFileHandle(fd);
    if (hFile == INVALID_HANDLE_VALUE)
        return hFile;
    SetLastError(bExists && (dwCreation == CREATE_ALWAYS || dwCreation == OPEN_ALWAYS)
                     ? ERROR_ALREADY_EXISTS : ERROR_SUCCESS);
    return hFile;
}

BOOL ReadFile(HANDLE hFile, LPVOID pData, DWORD nBytes, LPDWORD pnRead, LPOVERLAPPED)
{
    if (pnRead)
        *pnRead = 0;
    std::shared_ptr<File> p = GetHandleObject<File>(hFile);
    if (!p)
        return FALSE;
    DWORD nDone = 0;
    while (nDone < nBytes)
    {
        ssize_t n = read(p->fd, (char*)pData + nDone, nBytes - nDone);
        if (n < 0 && errno == EINTR)
            continue;
        if (n < 0)
            return FailErrno();
        if (n == 0)
            break;
        nDone += (DWORD)n;
        // A terminal or a pipe gives what there is; only a file is read to the end.
        if (nDone < nBytes && lseek(p->fd, 0, SEEK_CUR) == -1)
            break;
    }
    if (pnRead)
        *pnRead = nDone;
    return TRUE;
}

BOOL WriteFile(HANDLE hFile, LPCVOID pData, DWORD nBytes, LPDWORD pnWritten, LPOVERLAPPED)
{
    if (pnWritten)
        *pnWritten = 0;
    std::shared_ptr<File> p = GetHandleObject<File>(hFile);
    if (!p)
        return FALSE;
    DWORD nDone = 0;
    while (nDone < nBytes)
    {
        ssize_t n = write(p->fd, (const char*)pData + nDone, nBytes - nDone);
        if (n < 0 && errno == EINTR)
            continue;
        if (n < 0)
            return FailErrno();
        nDone += (DWORD)n;
    }
    if (pnWritten)
        *pnWritten = nDone;
    return TRUE;
}

BOOL FlushFileBuffers(HANDLE hFile)
{
    std::shared_ptr<File> p = GetHandleObject<File>(hFile);
    return p && (fsync(p->fd) == 0 || FailErrno());
}

BOOL SetEndOfFile(HANDLE hFile)
{
    std::shared_ptr<File> p = GetHandleObject<File>(hFile);
    return p && (ftruncate(p->fd, lseek(p->fd, 0, SEEK_CUR)) == 0 || FailErrno());
}

BOOL SetFilePointerEx(HANDLE hFile, LARGE_INTEGER nDistance, LARGE_INTEGER* pNew, DWORD dwMethod)
{
    std::shared_ptr<File> p = GetHandleObject<File>(hFile);
    if (!p)
        return FALSE;
    off_t n = lseek(p->fd, nDistance.QuadPart, dwMethod == FILE_BEGIN ? SEEK_SET
                                             : dwMethod == FILE_CURRENT ? SEEK_CUR : SEEK_END);
    if (n == -1)
        return FailErrno();
    if (pNew)
        pNew->QuadPart = n;
    return TRUE;
}

DWORD SetFilePointer(HANDLE hFile, LONG lDistance, LPLONG plHigh, DWORD dwMethod)
{
    LARGE_INTEGER n, nNew;
    n.QuadPart = lDistance;
    if (plHigh)
    {
        n.LowPart = (DWORD)lDistance;
        n.HighPart = *plHigh;
    }
    if (!SetFilePointerEx(hFile, n, &nNew, dwMethod))
        return INVALID_SET_FILE_POINTER;
    if (plHigh)
        *plHigh = nNew.HighPart;
    SetLastError(ERROR_SUCCESS);
    return nNew.LowPart;
}

BOOL GetFileSizeEx(HANDLE hFile, LARGE_INTEGER* pSize)
{
    std::shared_ptr<File> p = GetHandleObject<File>(hFile);
    struct stat st;
    if (!p)
        return FALSE;
    if (fstat(p->fd, &st) != 0)
        return FailErrno();
    pSize->QuadPart = st.st_size;
    return TRUE;
}

DWORD GetFileSize(HANDLE hFile, LPDWORD pdwHigh)
{
    LARGE_INTEGER n;
    if (!GetFileSizeEx(hFile, &n))
        return INVALID_FILE_SIZE;
    if (pdwHigh)
        *pdwHigh = n.HighPart;
    SetLastError(ERROR_SUCCESS);
    return n.LowPart;
}

BOOL GetFileTime(HANDLE hFile, FILETIME* pCreation, FILETIME* pAccess, FILETIME* pWrite)
{
    std::shared_ptr<File> p = GetHandleObject<File>(hFile);
    struct stat st;
    if (!p)
        return FALSE;
    if (fstat(p->fd, &st) != 0)
        return FailErrno();
    if (pCreation)
        ToFileTime(st.st_mtim, pCreation);
    if (pAccess)
        ToFileTime(st.st_atim, pAccess);
    if (pWrite)
        ToFileTime(st.st_mtim, pWrite);
    return TRUE;
}

// ---------------------------------------------------------------------------------- mapped files
HANDLE CreateFileMappingA(HANDLE hFile, LPSECURITY_ATTRIBUTES, DWORD dwProtect, DWORD dwSizeHigh,
                          DWORD dwSizeLow, LPCSTR)
{
    std::shared_ptr<File> pFile = GetHandleObject<File>(hFile);
    struct stat st;
    if (!pFile)
        return NULL;
    if (fstat(pFile->fd, &st) != 0)
    {
        FailErrno();
        return NULL;
    }
    ULONGLONG nSize = ((ULONGLONG)dwSizeHigh << 32) | dwSizeLow;
    bool bWrite = (dwProtect & PAGE_READWRITE) != 0;
    if (nSize == 0)
        nSize = st.st_size;
    if (nSize == 0)
    {
        SetLastError(1006);     // ERROR_FILE_INVALID: an empty file cannot be mapped
        return NULL;
    }
    if (nSize > (ULONGLONG)st.st_size)
    {
        if (!bWrite)
        {
            SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return NULL;
        }
        if (ftruncate(pFile->fd, nSize) != 0)
        {
            FailErrno();
            return NULL;
        }
    }
    std::shared_ptr<Mapping> p = std::make_shared<Mapping>();
    p->fd = fcntl(pFile->fd, F_DUPFD_CLOEXEC, 0);
    p->bWrite = bWrite;
    p->nSize = nSize;
    if (p->fd == -1)
    {
        FailErrno();
        return NULL;
    }
    SetLastError(ERROR_SUCCESS);
    return NewHandle(p);
}

LPVOID MapViewOfFile(HANDLE hMapping, DWORD dwAccess, DWORD dwOffsetHigh, DWORD dwOffsetLow, SIZE_T nBytes)
{
    std::shared_ptr<Mapping> p = GetHandleObject<Mapping>(hMapping);
    if (!p)
        return NULL;
    ULONGLONG nOffset = ((ULONGLONG)dwOffsetHigh << 32) | dwOffsetLow;
    bool bWrite = (dwAccess & FILE_MAP_WRITE) != 0;
    if (nOffset % 0x10000 != 0 || nOffset >= p->nSize || nBytes > p->nSize - nOffset || (bWrite && !p->bWrite))
    {
        SetLastError(bWrite && !p->bWrite ? ERROR_ACCESS_DENIED : ERROR_INVALID_PARAMETER);
        return NULL;
    }
    if (nBytes == 0)
        nBytes = p->nSize - nOffset;
    void* pView = mmap(NULL, nBytes, PROT_READ | (bWrite ? PROT_WRITE : 0), MAP_SHARED, p->fd, nOffset);
    if (pView == MAP_FAILED)
    {
        FailErrno();
        return NULL;
    }
    std::lock_guard<std::mutex> lock(g_viewLock);
    Views()[pView] = nBytes;
    return pView;
}

BOOL UnmapViewOfFile(LPCVOID pView)
{
    std::lock_guard<std::mutex> lock(g_viewLock);
    auto it = Views().find(pView);
    if (it == Views().end())
    {
        SetLastError(487);      // ERROR_INVALID_ADDRESS
        return FALSE;
    }
    munmap((void*)pView, it->second);
    Views().erase(it);
    return TRUE;
}

BOOL FlushViewOfFile(LPCVOID pView, SIZE_T nBytes)
{
    ULONG_PTR nStart = (ULONG_PTR)pView & ~(ULONG_PTR)0xFFF;
    if (nBytes == 0)
    {
        std::lock_guard<std::mutex> lock(g_viewLock);
        auto it = Views().find(pView);
        if (it != Views().end())
            nBytes = it->second;
    }
    return msync((void*)nStart, (ULONG_PTR)pView + nBytes - nStart, MS_SYNC) == 0 || FailErrno();
}

// ---------------------------------------------------------------------------------- names
DWORD GetFileAttributesA(LPCSTR pszPath)
{
    struct stat st;
    if (stat(BSPath(pszPath).c_str(), &st) != 0)
    {
        FailErrno();
        return INVALID_FILE_ATTRIBUTES;
    }
    return Attributes(st);
}

BOOL GetFileAttributesExA(LPCSTR pszPath, GET_FILEEX_INFO_LEVELS, LPVOID pData)
{
    struct stat st;
    if (stat(BSPath(pszPath).c_str(), &st) != 0)
        return FailErrno();
    WIN32_FILE_ATTRIBUTE_DATA* p = (WIN32_FILE_ATTRIBUTE_DATA*)pData;
    p->dwFileAttributes = Attributes(st);
    ToFileTime(st.st_mtim, &p->ftCreationTime);
    ToFileTime(st.st_atim, &p->ftLastAccessTime);
    ToFileTime(st.st_mtim, &p->ftLastWriteTime);
    p->nFileSizeHigh = (DWORD)((ULONGLONG)st.st_size >> 32);
    p->nFileSizeLow = (DWORD)st.st_size;
    return TRUE;
}

BOOL DeleteFileA(LPCSTR pszPath)
{
    return unlink(BSPath(pszPath).c_str()) == 0 || FailErrno();
}

BOOL CreateDirectoryA(LPCSTR pszPath, LPSECURITY_ATTRIBUTES)
{
    return mkdir(BSPath(pszPath).c_str(), 0777) == 0 || FailErrno();
}

BOOL MoveFileA(LPCSTR pszFrom, LPCSTR pszTo)
{
    std::string strTo = BSPath(pszTo);
    if (access(strTo.c_str(), F_OK) == 0)
    {
        SetLastError(ERROR_ALREADY_EXISTS);
        return FALSE;
    }
    return rename(BSPath(pszFrom).c_str(), strTo.c_str()) == 0 || FailErrno();
}

BOOL CopyFileA(LPCSTR pszFrom, LPCSTR pszTo, BOOL bFailIfExists)
{
    HANDLE hFrom = CreateFileA(pszFrom, GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
    if (hFrom == INVALID_HANDLE_VALUE)
        return FALSE;
    HANDLE hTo = CreateFileA(pszTo, GENERIC_WRITE, 0, NULL, bFailIfExists ? CREATE_NEW : CREATE_ALWAYS, 0, NULL);
    BOOL bResult = hTo != INVALID_HANDLE_VALUE;
    std::vector<char> data(0x10000);
    DWORD nRead, nWritten;
    while (bResult)
    {
        bResult = ReadFile(hFrom, data.data(), (DWORD)data.size(), &nRead, NULL);
        if (!bResult || nRead == 0)
            break;
        bResult = WriteFile(hTo, data.data(), nRead, &nWritten, NULL);
    }
    DWORD dwError = GetLastError();
    CloseHandle(hFrom);
    if (hTo != INVALID_HANDLE_VALUE)
        CloseHandle(hTo);
    SetLastError(dwError);
    return bResult;
}

HANDLE FindFirstFileA(LPCSTR pszPattern, WIN32_FIND_DATAA* pData)
{
    std::string strPattern = pszPattern;
    for (char& c : strPattern)
        if (c == '\\')
            c = '/';
    size_t nSlash = strPattern.rfind('/');
    std::shared_ptr<Find> p = std::make_shared<Find>();
    p->strFolder = nSlash == std::string::npos ? "." : BSPath(strPattern.substr(0, nSlash + 1).c_str());
    std::string strName = nSlash == std::string::npos ? strPattern : strPattern.substr(nSlash + 1);
    if (strName == "*.*")
        strName = "*";
    DIR* pDir = opendir(p->strFolder.c_str());
    if (!pDir)
    {
        SetLastError(ERROR_PATH_NOT_FOUND);
        return INVALID_HANDLE_VALUE;
    }
    while (dirent* pEntry = readdir(pDir))
        if (fnmatch(strName.c_str(), pEntry->d_name, FNM_CASEFOLD | FNM_NOESCAPE) == 0)
            p->names.push_back(pEntry->d_name);
    closedir(pDir);
    // By name without case, the order of NTFS.
    std::sort(p->names.begin(), p->names.end(), [](const std::string& a, const std::string& b)
    {
        int n = strcasecmp(a.c_str(), b.c_str());
        return n != 0 ? n < 0 : a < b;
    });
    HANDLE hFind = NewHandle(p);
    if (!hFind)
        return INVALID_HANDLE_VALUE;
    if (!FindNextFileA(hFind, pData))
    {
        CloseHandle(hFind);
        SetLastError(ERROR_FILE_NOT_FOUND);
        return INVALID_HANDLE_VALUE;
    }
    return hFind;
}

BOOL FindNextFileA(HANDLE hFind, WIN32_FIND_DATAA* pData)
{
    std::shared_ptr<Find> p = GetHandleObject<Find>(hFind);
    if (!p)
        return FALSE;
    while (p->nNext < p->names.size())
    {
        const std::string& strName = p->names[p->nNext++];
        WIN32_FILE_ATTRIBUTE_DATA info;
        if (strName.size() >= MAX_PATH ||
            !GetFileAttributesExA((p->strFolder + "/" + strName).c_str(), GetFileExInfoStandard, &info))
            continue;
        memset(pData, 0, sizeof(*pData));
        pData->dwFileAttributes = info.dwFileAttributes;
        pData->ftCreationTime = info.ftCreationTime;
        pData->ftLastAccessTime = info.ftLastAccessTime;
        pData->ftLastWriteTime = info.ftLastWriteTime;
        pData->nFileSizeHigh = info.nFileSizeHigh;
        pData->nFileSizeLow = info.nFileSizeLow;
        strcpy(pData->cFileName, strName.c_str());
        return TRUE;
    }
    SetLastError(ERROR_NO_MORE_FILES);
    return FALSE;
}

BOOL FindClose(HANDLE hFind)
{
    return CloseHandle(hFind);
}

static DWORD CopyPath(const char* pszPath, LPSTR psz, DWORD cch)
{
    size_t nLength = strlen(pszPath);
    if (cch == 0)
        return 0;
    if (nLength >= cch)
    {
        memcpy(psz, pszPath, cch - 1);
        psz[cch - 1] = 0;
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return cch;
    }
    memcpy(psz, pszPath, nLength + 1);
    return (DWORD)nLength;
}

// The servers look for the last "\" of it: the path has those. Every file function takes both.
DWORD GetModuleFileNameA(HMODULE, LPSTR psz, DWORD cch)
{
    char szPath[4096];
    ssize_t n = readlink("/proc/self/exe", szPath, sizeof(szPath) - 1);
    if (n <= 0)
    {
        FailErrno();
        return 0;
    }
    szPath[n] = 0;
    for (char* p = szPath; *p; ++p)
        if (*p == '/')
            *p = '\\';
    return CopyPath(szPath, psz, cch);
}

DWORD GetCurrentDirectoryA(DWORD cch, LPSTR psz)
{
    char szPath[4096];
    if (!getcwd(szPath, sizeof(szPath)))
    {
        FailErrno();
        return 0;
    }
    for (char* p = szPath; *p; ++p)
        if (*p == '/')
            *p = '\\';
    return CopyPath(szPath, psz, cch);
}

BOOL SetCurrentDirectoryA(LPCSTR pszPath)
{
    return chdir(BSPath(pszPath).c_str()) == 0 || FailErrno();
}

char* _getcwd(char* psz, int cch)
{
    return GetCurrentDirectoryA(cch, psz) - 1 < (DWORD)cch - 1 ? psz : NULL;
}

// The value of a key; the first section and key of the name count. Spaces and one pair of quotes
// around it are not part of it.
DWORD GetPrivateProfileStringA(LPCSTR pszSection, LPCSTR pszKey, LPCSTR pszDefault, LPSTR psz, DWORD cch, LPCSTR pszFile)
{
    std::string strValue = pszDefault ? pszDefault : "";
    FILE* pFile = fopen(BSPath(pszFile).c_str(), "r");
    char* pszLine = NULL;
    size_t nLine = 0;
    bool bSection = false;
    auto trim = [](std::string str)
    {
        size_t nFirst = str.find_first_not_of(" \t\r\n");
        return nFirst == std::string::npos ? "" : str.substr(nFirst, str.find_last_not_of(" \t\r\n") - nFirst + 1);
    };
    while (pFile && getline(&pszLine, &nLine, pFile) > 0)
    {
        std::string str = trim(pszLine);
        if (str[0] == '[')
        {
            if (bSection)
                break;
            bSection = strcasecmp(str.substr(1, str.find(']') - 1).c_str(), pszSection) == 0;
            continue;
        }
        size_t nEqual = str.find('=');
        if (!bSection || str[0] == ';' || nEqual == std::string::npos
            || strcasecmp(trim(str.substr(0, nEqual)).c_str(), pszKey) != 0)
        {
            continue;
        }
        strValue = trim(str.substr(nEqual + 1));
        size_t n = strValue.size();
        if (n >= 2 && (strValue[0] == '"' || strValue[0] == '\'') && strValue[n - 1] == strValue[0])
            strValue = strValue.substr(1, n - 2);
        break;
    }
    free(pszLine);
    if (pFile)
        fclose(pFile);
    if (cch == 0)
        return 0;
    size_t n = strValue.copy(psz, cch - 1);
    psz[n] = 0;
    return (DWORD)n;
}

UINT GetPrivateProfileIntA(LPCSTR pszSection, LPCSTR pszKey, INT nDefault, LPCSTR pszFile)
{
    char sz[64];
    return GetPrivateProfileStringA(pszSection, pszKey, "", sz, sizeof(sz), pszFile) ? (UINT)strtol(sz, NULL, 0) : nDefault;
}

BOOL SetFileAttributesA(LPCSTR pszPath, DWORD dwAttributes)
{
    std::string strPath = BSPath(pszPath);
    struct stat st;
    if (stat(strPath.c_str(), &st) != 0)
        return FailErrno();
    mode_t nMode = dwAttributes & FILE_ATTRIBUTE_READONLY ? st.st_mode & ~0222 : st.st_mode | 0200;
    return nMode == st.st_mode || chmod(strPath.c_str(), nMode & 07777) == 0 || FailErrno();
}

BOOL RemoveDirectoryA(LPCSTR pszPath)
{
    return rmdir(BSPath(pszPath).c_str()) == 0 || FailErrno();
}

// Linux has no time of creation to set.
BOOL SetFileTime(HANDLE hFile, const FILETIME*, const FILETIME* pAccess, const FILETIME* pWrite)
{
    int fd = BSFileOf(hFile);
    auto time = [](const FILETIME* pft)
    {
        timespec ts = { 0, UTIME_OMIT };
        if (pft)
        {
            long long n = (long long)(((ULONGLONG)pft->dwHighDateTime << 32) | pft->dwLowDateTime) - 116444736000000000LL;
            ts.tv_sec = n / 10000000;
            ts.tv_nsec = n % 10000000 * 100;
        }
        return ts;
    };
    timespec ats[2] = { time(pAccess), time(pWrite) };
    return futimens(fd, ats) == 0 || FailErrno();
}

int _access(const char* pszPath, int nMode)
{
    return access(BSPath(pszPath).c_str(), nMode);
}
