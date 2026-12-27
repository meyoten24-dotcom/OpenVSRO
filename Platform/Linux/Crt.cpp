// The functions of the Microsoft C library and the text functions of the Windows API on Linux
// (include\crt_win.h, windows.h, strsafe.h).

#include <windows.h>
#include <strsafe.h>

#include <iconv.h>

#include <string>

#include "Path.h"

// The ones of the C library.
#undef printf
#undef fprintf
#undef vfprintf
#undef snprintf
#undef vsnprintf
#undef fopen

// ---------------------------------------------------------------------------------- formats
// A Microsoft format as one of glibc: %I64d is %lld, and "l" goes away, a long there has 4 bytes.

namespace
{

class CFormat
{
public:
    explicit CFormat(const char* psz) : m_psz(psz)
    {
        const char* pLast = psz;    // copied up to here
        for (const char* p = psz; (p = strchr(p, '%')) != NULL;)
        {
            ++p;
            if (*p == '%')
            {
                ++p;
                continue;
            }
            p += strspn(p, "-+ #0123456789.*");
            const char* pszSize = "";
            const char* pSize = p;
            if (strncmp(p, "I64", 3) == 0)
            {
                p += 3;
                pszSize = "ll";
            }
            else if (strncmp(p, "I32", 3) == 0)
                p += 3;
            else if (*p == 'l' && p[1] != 'l' && p[1] != 's' && p[1] != 'c')
                ++p;
            else if (*p == 'I' && p[1] && strchr("dioxXu", p[1]))
            {
                ++p;
                pszSize = "ll";
            }
            else
                continue;
            m_str.append(pLast, pSize - pLast);
            m_str += pszSize;
            pLast = p;
        }
        if (pLast != psz)
        {
            m_str += pLast;
            m_psz = m_str.c_str();
        }
    }
    operator const char*() const { return m_psz; }

private:
    CFormat(const CFormat&);
    void operator=(const CFormat&);

    std::string m_str;
    const char* m_psz;
};

} // namespace

int BS_vsnprintf(char* psz, size_t cch, const char* pszFormat, va_list args)
{
    // The target may be an argument too: sprintf(sz, "%s,%s", sz, ...) is how the servers put their
    // SQL together. The Microsoft functions write it in place; vsnprintf empties the target first.
    CFormat format(pszFormat);
    char szText[1024];
    va_list args2;
    va_copy(args2, args);
    int n = vsnprintf(szText, sizeof(szText), format, args2);
    va_end(args2);
    if (n < 0 || cch == 0)
        return n;
    std::string str;
    const char* pszText = szText;
    if ((size_t)n >= sizeof(szText))
    {
        str.resize(n);
        vsnprintf(&str[0], (size_t)n + 1, format, args);
        pszText = str.c_str();
    }
    size_t nCopy = (size_t)n < cch ? n : cch - 1;
    memmove(psz, pszText, nCopy);
    psz[nCopy] = 0;
    return n;
}

int BS_vfprintf(FILE* pFile, const char* pszFormat, va_list args)
{
    return vfprintf(pFile, CFormat(pszFormat), args);
}

#define BS_FORWARD(call)            \
    va_list args;                   \
    va_start(args, pszFormat);      \
    int nResult = call;             \
    va_end(args);                   \
    return nResult

int BS_snprintf(char* psz, size_t cch, const char* pszFormat, ...)  { BS_FORWARD(BS_vsnprintf(psz, cch, pszFormat, args)); }
int BS_fprintf(FILE* pFile, const char* pszFormat, ...)             { BS_FORWARD(BS_vfprintf(pFile, pszFormat, args)); }
int BS_printf(const char* pszFormat, ...)                           { BS_FORWARD(BS_vfprintf(stdout, pszFormat, args)); }
int sprintf_s(char* psz, size_t cch, const char* pszFormat, ...)    { BS_FORWARD(vsprintf_s(psz, cch, pszFormat, args)); }
int _snprintf_s(char* psz, size_t cch, size_t nCount, const char* pszFormat, ...) { BS_FORWARD(_vsnprintf_s(psz, cch, nCount, pszFormat, args)); }

int _vsnprintf(char* psz, size_t cch, const char* pszFormat, va_list args)
{
    std::string str(cch + 1, 0);
    int n = BS_vsnprintf(&str[0], cch + 1, pszFormat, args);
    memcpy(psz, str.data(), n < 0 || (size_t)n >= cch ? cch : n + 1);
    return n < 0 || (size_t)n > cch ? -1 : n;
}

int _vsnprintf_s(char* psz, size_t cch, size_t nCount, const char* pszFormat, va_list args)
{
    if (!psz || cch == 0 || !pszFormat)
        return -1;
    // At most nCount characters and the terminator; a text that is cut gives -1.
    size_t nMax = nCount < cch - 1 ? nCount : cch - 1;
    int n = BS_vsnprintf(psz, nMax + 1, pszFormat, args);
    if (n < 0)
        psz[0] = 0;
    return n < 0 || (size_t)n > nMax ? -1 : n;
}

int vsprintf_s(char* psz, size_t cch, const char* pszFormat, va_list args)
{
    int n = _vsnprintf_s(psz, cch, _TRUNCATE, pszFormat, args);
    if (n < 0 && psz && cch != 0)
        psz[0] = 0;
    return n;
}

// ---------------------------------------------------------------------------------- strsafe.h
HRESULT StringCchVPrintfA(char* psz, size_t cch, const char* pszFormat, va_list args)
{
    if (cch == 0 || cch > STRSAFE_MAX_CCH)
        return STRSAFE_E_INVALID_PARAMETER;
    int n = BS_vsnprintf(psz, cch, pszFormat, args);
    return n < 0 || (size_t)n >= cch ? STRSAFE_E_INSUFFICIENT_BUFFER : S_OK;
}

HRESULT StringCchPrintfA(char* psz, size_t cch, const char* pszFormat, ...)
{
    va_list args;
    va_start(args, pszFormat);
    HRESULT hr = StringCchVPrintfA(psz, cch, pszFormat, args);
    va_end(args);
    return hr;
}

template <class C> static HRESULT CopyText(C* pszDst, size_t cch, const C* pszSrc, size_t nMax)
{
    if (cch == 0 || cch > STRSAFE_MAX_CCH)
        return STRSAFE_E_INVALID_PARAMETER;
    size_t i = 0;
    for (; i < nMax && pszSrc[i]; ++i)
    {
        if (i == cch - 1)
        {
            pszDst[i] = 0;
            return STRSAFE_E_INSUFFICIENT_BUFFER;
        }
        pszDst[i] = pszSrc[i];
    }
    pszDst[i] = 0;
    return S_OK;
}

HRESULT StringCchCopyA(char* pszDst, size_t cch, const char* pszSrc)            { return CopyText(pszDst, cch, pszSrc, SIZE_MAX); }
HRESULT StringCchCopyNA(char* pszDst, size_t cch, const char* pszSrc, size_t n) { return CopyText(pszDst, cch, pszSrc, n); }
HRESULT StringCchCopyW(wchar_t* pszDst, size_t cch, const wchar_t* pszSrc)      { return CopyText(pszDst, cch, pszSrc, SIZE_MAX); }

HRESULT StringCchCatNA(char* pszDst, size_t cch, const char* pszSrc, size_t n)
{
    size_t nLength;
    if (FAILED(StringCchLengthA(pszDst, cch, &nLength)))
        return STRSAFE_E_INVALID_PARAMETER;
    return CopyText(pszDst + nLength, cch - nLength, pszSrc, n);
}

HRESULT StringCchCatA(char* pszDst, size_t cch, const char* pszSrc)             { return StringCchCatNA(pszDst, cch, pszSrc, SIZE_MAX); }

template <class C> static HRESULT TextLength(const C* psz, size_t cchMax, size_t* pcch)
{
    size_t n = 0;
    if (psz && cchMax <= STRSAFE_MAX_CCH)
        while (n < cchMax && psz[n])
            ++n;
    bool bOk = psz && n < cchMax;
    if (pcch)
        *pcch = bOk ? n : 0;
    return bOk ? S_OK : STRSAFE_E_INVALID_PARAMETER;
}

HRESULT StringCchLengthA(const char* psz, size_t cchMax, size_t* pcch)          { return TextLength(psz, cchMax, pcch); }
HRESULT StringCchLengthW(const wchar_t* psz, size_t cchMax, size_t* pcch)       { return TextLength(psz, cchMax, pcch); }

// ---------------------------------------------------------------------------------- *_s
errno_t strcpy_s(char* pszDst, size_t cch, const char* pszSrc)
{
    return strncpy_s(pszDst, cch, pszSrc, SIZE_MAX - 1);
}

errno_t strncpy_s(char* pszDst, size_t cch, const char* pszSrc, size_t nCount)
{
    if (!pszDst || cch == 0)
        return EINVAL;
    if (!pszSrc)
    {
        pszDst[0] = 0;
        return EINVAL;
    }
    size_t nLength = strnlen(pszSrc, nCount == _TRUNCATE ? cch : nCount);
    if (nLength >= cch)
    {
        if (nCount != _TRUNCATE)
        {
            pszDst[0] = 0;
            return ERANGE;
        }
        memcpy(pszDst, pszSrc, cch - 1);
        pszDst[cch - 1] = 0;
        return 80;      // STRUNCATE
    }
    memcpy(pszDst, pszSrc, nLength);
    pszDst[nLength] = 0;
    return 0;
}

errno_t strcat_s(char* pszDst, size_t cch, const char* pszSrc)
{
    size_t nLength = pszDst ? strnlen(pszDst, cch) : 0;
    if (!pszDst || nLength == cch)
        return EINVAL;
    errno_t nError = strcpy_s(pszDst + nLength, cch - nLength, pszSrc);
    if (nError != 0)
        pszDst[0] = 0;
    return nError;
}

errno_t wcscpy_s(wchar_t* pwszDst, size_t cch, const wchar_t* pwszSrc)
{
    if (!pwszDst || cch == 0)
        return EINVAL;
    if (!pwszSrc || FAILED(StringCchCopyW(pwszDst, cch, pwszSrc)))
    {
        pwszDst[0] = 0;
        return pwszSrc ? ERANGE : EINVAL;
    }
    return 0;
}

errno_t _strlwr_s(char* psz, size_t cch)
{
    if (!psz || strnlen(psz, cch) == cch)
        return EINVAL;
    for (; *psz; ++psz)
        if (*psz >= 'A' && *psz <= 'Z')
            *psz += 'a' - 'A';
    return 0;
}

char* BS_strcpy(char* pszDst, const char* pszSrc)
{
    return (char*)memmove(pszDst, pszSrc, strlen(pszSrc) + 1);
}

char* BS_strcat(char* pszDst, const char* pszSrc)
{
    BS_strcpy(pszDst + strlen(pszDst), pszSrc);
    return pszDst;
}

char* BS_strncpy(char* pszDst, const char* pszSrc, size_t nCount)
{
    size_t nLength = strnlen(pszSrc, nCount);
    memmove(pszDst, pszSrc, nLength);
    memset(pszDst + nLength, 0, nCount - nLength);
    return pszDst;
}

// The generator of the Microsoft library.
static thread_local unsigned s_nRandom = 1;

int BS_rand()
{
    s_nRandom = s_nRandom * 214013 + 2531011;
    return (s_nRandom >> 16) & 0x7FFF;
}

void BS_srand(unsigned nSeed)
{
    s_nRandom = nSeed;
}

char* BS_strtok(char* psz, const char* pszDelimiters)
{
    static thread_local char* s_pNext;
    return strtok_r(psz, pszDelimiters, &s_pNext);
}

char* _strlwr(char* psz)
{
    _strlwr_s(psz, SIZE_MAX);
    return psz;
}

char* _strupr(char* psz)
{
    for (char* p = psz; *p; ++p)
        if (*p >= 'a' && *p <= 'z')
            *p -= 'a' - 'A';
    return psz;
}

errno_t _i64toa_s(long long n, char* psz, size_t cch, int nRadix)
{
    char szDigits[72];
    char* p = szDigits + sizeof(szDigits);
    bool bMinus = nRadix == 10 && n < 0;
    unsigned long long u = bMinus ? 0 - (unsigned long long)n : (unsigned long long)n;
    if (!psz || cch == 0)
        return EINVAL;
    psz[0] = 0;
    if (nRadix < 2 || nRadix > 36)
        return EINVAL;
    *--p = 0;
    do
        *--p = "0123456789abcdefghijklmnopqrstuvwxyz"[u % nRadix];
    while ((u /= nRadix) != 0);
    if (bMinus)
        *--p = '-';
    return strcpy_s(psz, cch, p);
}

errno_t _itoa_s(int n, char* psz, size_t cch, int nRadix)
{
    return _i64toa_s(nRadix == 10 ? (long long)n : (long long)(unsigned int)n, psz, cch, nRadix);
}

errno_t _dupenv_s(char** ppsz, size_t* pcch, const char* pszName)
{
    const char* psz = getenv(pszName);
    *ppsz = psz ? strdup(psz) : NULL;
    if (pcch)
        *pcch = psz ? strlen(psz) + 1 : 0;
    return 0;
}

static bool CopyPart(char* pszDst, size_t cch, const char* pFrom, const char* pTo)
{
    if (!pszDst)
        return true;
    return cch != 0 && strncpy_s(pszDst, cch, pFrom, pTo - pFrom) == 0;
}

errno_t _splitpath_s(const char* pszPath, char* pszDrive, size_t cchDrive, char* pszDir, size_t cchDir,
                     char* pszName, size_t cchName, char* pszExt, size_t cchExt)
{
    if (!pszPath)
        return EINVAL;
    const char* pDir = pszPath[0] && pszPath[1] == ':' ? pszPath + 2 : pszPath;
    const char* pName = pDir;
    const char* pEnd = pDir;
    const char* pExt = NULL;
    for (; *pEnd; ++pEnd)
    {
        if (*pEnd == '\\' || *pEnd == '/')
        {
            pName = pEnd + 1;
            pExt = NULL;
        }
        else if (*pEnd == '.')
            pExt = pEnd;
    }
    if (!pExt)
        pExt = pEnd;
    bool bOk = CopyPart(pszDrive, cchDrive, pszPath, pDir);
    bOk = CopyPart(pszDir, cchDir, pDir, pName) && bOk;
    bOk = CopyPart(pszName, cchName, pName, pExt) && bOk;
    bOk = CopyPart(pszExt, cchExt, pExt, pEnd) && bOk;
    return bOk ? 0 : ERANGE;
}

errno_t _makepath_s(char* pszPath, size_t cch, const char* pszDrive, const char* pszDir,
                    const char* pszName, const char* pszExt)
{
    if (!pszPath || cch == 0)
        return EINVAL;
    std::string str;        // the folder may be the target itself
    if (pszDrive && *pszDrive)
        str.append(1, *pszDrive).append(":");
    if (pszDir && *pszDir)
    {
        str += pszDir;
        if (str.back() != '\\' && str.back() != '/')
            str += '\\';
    }
    if (pszName)
        str += pszName;
    if (pszExt && *pszExt)
    {
        if (*pszExt != '.')
            str += '.';
        str += pszExt;
    }
    return strcpy_s(pszPath, cch, str.c_str());
}

errno_t fopen_s(FILE** ppFile, const char* pszPath, const char* pszMode)
{
    *ppFile = BS_fopen(pszPath, pszMode);
    return *ppFile ? 0 : errno;
}

// ---------------------------------------------------------------------------------- code pages
UINT GetACP()
{
    static const UINT s_nCodePage = []
    {
        const char* psz = getenv("OPENVSRO_CODEPAGE");
        int n = psz ? atoi(psz) : 0;
        return (UINT)(n > 0 ? n : 1252);
    }();
    return s_nCodePage;
}

BOOL IsDBCSLeadByte(BYTE by)
{
    switch (GetACP())
    {
    case 932:   return (by >= 0x81 && by <= 0x9F) || (by >= 0xE0 && by <= 0xFC);
    case 936:
    case 949:
    case 950:   return by >= 0x81 && by <= 0xFE;
    }
    return FALSE;
}

namespace
{

// The converters of a thread for one code page.
struct Converter
{
    UINT    nCodePage = 0;
    iconv_t toWide = (iconv_t)-1, fromWide = (iconv_t)-1;

    void Close()
    {
        if (toWide != (iconv_t)-1)
            iconv_close(toWide);
        if (fromWide != (iconv_t)-1)
            iconv_close(fromWide);
        toWide = fromWide = (iconv_t)-1;
    }
    bool Open(UINT n)
    {
        if (n == nCodePage)
            return toWide != (iconv_t)-1 && fromWide != (iconv_t)-1;
        Close();
        nCodePage = n;
        char szName[16];
        snprintf(szName, sizeof(szName), n == CP_UTF8 ? "UTF-8" : n == 949 ? "UHC" : n == 936 ? "GBK" : "CP%u", n);
        toWide = iconv_open("UTF-16LE", szName);
        fromWide = iconv_open(szName, "UTF-16LE");
        return toWide != (iconv_t)-1 && fromWide != (iconv_t)-1;
    }
    ~Converter() { Close(); }
};

// Converts what it can; pfnBad handles one input that has no counterpart.
template <class F>
bool Convert(iconv_t cd, const char* pIn, size_t cbIn, std::string& strOut, F pfnBad)
{
    iconv(cd, NULL, NULL, NULL, NULL);
    char* p = (char*)pIn;
    char buffer[512];
    while (cbIn != 0)
    {
        char* pOut = buffer;
        size_t cbOut = sizeof(buffer);
        size_t n = iconv(cd, &p, &cbIn, &pOut, &cbOut);
        strOut.append(buffer, pOut - buffer);
        if (n != (size_t)-1 || errno == E2BIG)
            continue;
        size_t nSkip = pfnBad(p, cbIn, strOut);
        p += nSkip;
        cbIn -= nSkip;
    }
    return true;
}

int Finish(const std::string& str, void* pOut, int nMax, size_t nUnit)
{
    size_t n = str.size() / nUnit;
    if (nMax == 0)
        return (int)n;
    if (n > (size_t)nMax)
    {
        memcpy(pOut, str.data(), nMax * nUnit);
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return 0;
    }
    memcpy(pOut, str.data(), n * nUnit);
    return (int)n;
}

thread_local Converter t_converter;

} // namespace

int MultiByteToWideChar(UINT nCodePage, DWORD, LPCSTR psz, int cb, LPWSTR pwsz, int cwch)
{
    if (!psz || cb == 0 || cwch < 0 || !t_converter.Open(nCodePage == CP_ACP ? GetACP() : nCodePage))
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return 0;
    }
    std::string strOut;
    Convert(t_converter.toWide, psz, cb < 0 ? strlen(psz) + 1 : cb, strOut,
            [](const char* p, size_t cbLeft, std::string& str) -> size_t
            {
                // A byte the code page does not use keeps its value; a broken pair is a "?".
                bool bPair = IsDBCSLeadByte((BYTE)*p) != FALSE;
                str += bPair ? '?' : *p;
                str += '\0';
                return bPair && cbLeft > 1 && p[1] ? 2 : 1;
            });
    return Finish(strOut, pwsz, cwch, 2);
}

int WideCharToMultiByte(UINT nCodePage, DWORD, LPCWSTR pwsz, int cwch, LPSTR psz, int cb,
                        LPCSTR pszDefault, LPBOOL pbUsedDefault)
{
    if (!pwsz || cwch == 0 || cb < 0 || !t_converter.Open(nCodePage == CP_ACP ? GetACP() : nCodePage))
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return 0;
    }
    BOOL bUsedDefault = FALSE;
    std::string strOut;
    Convert(t_converter.fromWide, (const char*)pwsz, (cwch < 0 ? lstrlenW(pwsz) + 1 : cwch) * sizeof(WCHAR), strOut,
            [&](const char* p, size_t cbLeft, std::string& str) -> size_t
            {
                WCHAR ch;
                memcpy(&ch, p, sizeof(ch));
                if (ch >= 0x80 && ch <= 0x9F)
                    str += (char)ch;
                else
                {
                    str += pszDefault ? *pszDefault : '?';
                    bUsedDefault = TRUE;
                }
                return ch >= 0xD800 && ch <= 0xDBFF && cbLeft >= 4 ? 4 : 2;
            });
    if (pbUsedDefault)
        *pbUsedDefault = bUsedDefault;
    return Finish(strOut, psz, cb, 1);
}

// ---------------------------------------------------------------------------------- lstr*
// A bad pointer gives 0, as on Windows.
int lstrlenA(LPCSTR psz)
{
    if (!psz)
        return 0;
    try
    {
        return (int)strlen(psz);
    }
    catch (...)
    {
        return 0;
    }
}

int lstrlenW(LPCWSTR psz)
{
    int n = 0;
    if (psz)
        while (psz[n])
            ++n;
    return n;
}

static int Sign(int n) { return (n > 0) - (n < 0); }

LPSTR lstrcpynA(LPSTR pszDst, LPCSTR pszSrc, int cch)
{
    size_t n = strnlen(pszSrc, cch - 1);
    memmove(pszDst, pszSrc, n);
    pszDst[n] = 0;
    return pszDst;
}

int lstrcmpA(LPCSTR a, LPCSTR b)
{
    return a && b ? Sign(strcmp(a, b)) : (a != NULL) - (b != NULL);
}

int lstrcmpiA(LPCSTR a, LPCSTR b)
{
    return a && b ? Sign(strcasecmp(a, b)) : (a != NULL) - (b != NULL);
}

int CompareStringA(LCID, DWORD dwFlags, LPCSTR a, int cchA, LPCSTR b, int cchB)
{
    if (!a || !b)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return 0;
    }
    std::string strA(a, cchA < 0 ? strlen(a) : strnlen(a, cchA));
    std::string strB(b, cchB < 0 ? strlen(b) : strnlen(b, cchB));
    int n = (dwFlags & NORM_IGNORECASE) ? strcasecmp(strA.c_str(), strB.c_str()) : strcmp(strA.c_str(), strB.c_str());
    return Sign(n) + CSTR_EQUAL;
}

// ---------------------------------------------------------------------------------- _mbs*
static const unsigned char* NextChar(const unsigned char* p)
{
    return p + (IsDBCSLeadByte(*p) && p[1] ? 2 : 1);
}

unsigned char* _mbsstr(const unsigned char* psz, const unsigned char* pszFind)
{
    size_t nFind = strlen((const char*)pszFind);
    if (nFind == 0)
        return (unsigned char*)psz;
    for (; *psz; psz = NextChar(psz))
        if (strncmp((const char*)psz, (const char*)pszFind, nFind) == 0)
            return (unsigned char*)psz;
    return NULL;
}

unsigned char* _mbsrchr(const unsigned char* psz, unsigned int ch)
{
    const unsigned char* pFound = NULL;
    for (; *psz; psz = NextChar(psz))
        if (*psz == ch)
            pFound = psz;
    return (unsigned char*)pFound;
}

unsigned char* _mbstok_s(unsigned char* psz, const unsigned char* pszDelim, unsigned char** ppContext)
{
    // The delimiters of the servers are single bytes.
    if (!psz)
        psz = *ppContext;
    while (*psz && !IsDBCSLeadByte(*psz) && strchr((const char*)pszDelim, *psz))
        ++psz;
    if (!*psz)
    {
        *ppContext = psz;
        return NULL;
    }
    unsigned char* pToken = psz;
    while (*psz && (IsDBCSLeadByte(*psz) || !strchr((const char*)pszDelim, *psz)))
        psz = (unsigned char*)NextChar(psz);
    if (*psz)
        *psz++ = 0;
    *ppContext = psz;
    return pToken;
}

// ---------------------------------------------------------------------------------- time
__time64_t _time64(__time64_t* pt)
{
    __time64_t t = time(NULL);
    if (pt)
        *pt = t;
    return t;
}

__time32_t _time32(__time32_t* pt)
{
    __time32_t t = (__time32_t)time(NULL);
    if (pt)
        *pt = t;
    return t;
}

__time64_t _mktime64(struct tm* ptm)            { return mktime(ptm); }
__time32_t _mktime32(struct tm* ptm)            { return (__time32_t)mktime(ptm); }
__time64_t _mkgmtime64(struct tm* ptm)          { return timegm(ptm); }

errno_t localtime_s(struct tm* ptm, const time_t* pt)
{
    if (*pt >= 0 && localtime_r(pt, ptm))
        return 0;
    memset(ptm, 0xFF, sizeof(*ptm));
    return EINVAL;
}

errno_t _localtime32_s(struct tm* ptm, const __time32_t* pt)    { time_t t = *pt; return localtime_s(ptm, &t); }
errno_t _localtime64_s(struct tm* ptm, const __time64_t* pt)    { time_t t = *pt; return localtime_s(ptm, &t); }

errno_t _get_timezone(long* plSeconds)
{
    tzset();
    *plSeconds = timezone;
    return 0;
}

static const char* const s_apszDays[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
static const char* const s_apszMonths[] = { "January", "February", "March", "April", "May", "June", "July",
                                            "August", "September", "October", "November", "December" };

static int CopyResult(const std::string& str, LPSTR psz, int cch)
{
    if (cch == 0)
        return (int)str.size() + 1;
    if (strcpy_s(psz, cch, str.c_str()) != 0)
    {
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return 0;
    }
    return (int)str.size() + 1;
}

int GetLocaleInfoA(LCID, DWORD dwType, LPSTR psz, int cch)
{
    switch (dwType & ~LOCALE_USE_CP_ACP)
    {
    case LOCALE_SSHORTDATE:     return CopyResult("M/d/yyyy", psz, cch);
    case LOCALE_SLONGDATE:      return CopyResult("dddd, MMMM d, yyyy", psz, cch);
    case LOCALE_STIMEFORMAT:    return CopyResult("h:mm:ss tt", psz, cch);
    }
    SetLastError(ERROR_INVALID_PARAMETER);
    return 0;
}

static std::string FormatTime(const SYSTEMTIME* pst, const char* p)
{
    SYSTEMTIME stNow;
    if (!pst)
    {
        GetLocalTime(&stNow);
        pst = &stNow;
    }
    std::string str;
    while (*p)
    {
        if (*p == '\'')
        {
            for (++p; *p && *p != '\''; ++p)
                str += *p;
            if (*p)
                ++p;
            continue;
        }
        int n = 1;
        while (p[n] == *p)
            ++n;
        int nValue = -1;
        switch (*p)
        {
        case 'd':   if (n >= 3) str += std::string(s_apszDays[pst->wDayOfWeek % 7], n == 3 ? 3 : strlen(s_apszDays[pst->wDayOfWeek % 7]));
                    else nValue = pst->wDay;
                    break;
        case 'M':   if (n >= 3) str += std::string(s_apszMonths[(pst->wMonth + 11) % 12], n == 3 ? 3 : strlen(s_apszMonths[(pst->wMonth + 11) % 12]));
                    else nValue = pst->wMonth;
                    break;
        case 'y':   if (n >= 3) str += std::to_string(pst->wYear);
                    else nValue = pst->wYear % 100;
                    break;
        case 'h':   nValue = (pst->wHour + 11) % 12 + 1; break;
        case 'H':   nValue = pst->wHour; break;
        case 'm':   nValue = pst->wMinute; break;
        case 's':   nValue = pst->wSecond; break;
        case 't':   str += std::string(pst->wHour < 12 ? "AM" : "PM", n == 1 ? 1 : 2); break;
        default:    str.append(p, n); break;
        }
        if (nValue >= 0)
        {
            if (n >= 2 && nValue < 10)
                str += '0';
            str += std::to_string(nValue);
        }
        p += n;
    }
    return str;
}

int GetDateFormatA(LCID, DWORD, const SYSTEMTIME* pst, LPCSTR pszFormat, LPSTR psz, int cch)
{
    return CopyResult(FormatTime(pst, pszFormat ? pszFormat : "M/d/yyyy"), psz, cch);
}

int GetTimeFormatA(LCID, DWORD, const SYSTEMTIME* pst, LPCSTR pszFormat, LPSTR psz, int cch)
{
    return CopyResult(FormatTime(pst, pszFormat ? pszFormat : "h:mm:ss tt"), psz, cch);
}

static _onexit_t s_apfnOnExit[32];
static int       s_nOnExit;

_onexit_t _onexit(_onexit_t pfn)
{
    if (s_nOnExit == 32)
        return NULL;
    s_apfnOnExit[s_nOnExit++] = pfn;
    return atexit([] { s_apfnOnExit[--s_nOnExit](); }) == 0 ? pfn : NULL;
}

// ---------------------------------------------------------------------------------- wide characters
// The C library's have 4 bytes, those of the servers 2 (-fshort-wchar): what std::wstring calls is
// replaced at the link (--wrap).
extern "C" size_t __wrap_wcslen(const wchar_t* p)
{
    size_t n = 0;
    while (p[n])
        ++n;
    return n;
}

extern "C" wchar_t* __wrap_wmemcpy(wchar_t* pDst, const wchar_t* pSrc, size_t n)    { return (wchar_t*)memcpy(pDst, pSrc, n * 2); }
extern "C" wchar_t* __wrap_wmemmove(wchar_t* pDst, const wchar_t* pSrc, size_t n)   { return (wchar_t*)memmove(pDst, pSrc, n * 2); }

extern "C" wchar_t* __wrap_wmemset(wchar_t* p, wchar_t ch, size_t n)
{
    for (size_t i = 0; i < n; ++i)
        p[i] = ch;
    return p;
}

extern "C" int __wrap_wmemcmp(const wchar_t* a, const wchar_t* b, size_t n)
{
    for (size_t i = 0; i < n; ++i)
        if (a[i] != b[i])
            return a[i] < b[i] ? -1 : 1;
    return 0;
}

extern "C" wchar_t* __wrap_wmemchr(const wchar_t* p, wchar_t ch, size_t n)
{
    for (size_t i = 0; i < n; ++i)
        if (p[i] == ch)
            return (wchar_t*)p + i;
    return NULL;
}
