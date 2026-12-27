#pragma once

// The functions of the Microsoft C library the servers use (windows.h includes this).

// First, so that these do not undefine the names replaced below.
#ifdef __cplusplus
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <climits>
#include <cstring>
#include <ctime>
#include <cwchar>
#else
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <wchar.h>
#endif
#include <float.h>
#include <unistd.h>

typedef int         errno_t;
typedef int         __time32_t;
typedef long long   __time64_t;
#define _MAX_PATH   260
#define _MAX_DRIVE  3
#define _MAX_DIR    256
#define _MAX_FNAME  256
#define _MAX_EXT    256

#ifdef __cplusplus
// ------------------------------------------------------------------ text
#define _stricmp        strcasecmp
#define _strnicmp       strncasecmp
// long has 32 bits there, and atoi, atol and strtol stop at the largest number.
inline LONG BS_strtol(const char* psz, char** ppszEnd, int nBase)
{
    long n = strtol(psz, ppszEnd, nBase);
    return n > INT_MAX ? INT_MAX : n < INT_MIN ? INT_MIN : (LONG)n;
}
inline DWORD BS_strtoul(const char* psz, char** ppszEnd, int nBase)
{
    // A negative number is taken by its bits.
    long long n = strtoll(psz, ppszEnd, nBase);
    return n > (long long)UINT_MAX || n < -(long long)UINT_MAX ? UINT_MAX : (DWORD)n;
}
#define strtol(psz, ppszEnd, nBase)     BS_strtol(psz, ppszEnd, nBase)
#define strtoul(psz, ppszEnd, nBase)    BS_strtoul(psz, ppszEnd, nBase)
#define atol(psz)                       BS_strtol((psz), NULL, 10)
#define atoi(psz)                       BS_strtol((psz), NULL, 10)
// The target may overlap the source, as it may there in practice.
char* BS_strcpy(char* pszDst, const char* pszSrc);
char* BS_strcat(char* pszDst, const char* pszSrc);
char* BS_strncpy(char* pszDst, const char* pszSrc, size_t nCount);
#undef  memcpy
#define memcpy                          memmove
#undef  strcpy
#define strcpy(pszDst, pszSrc)          BS_strcpy(pszDst, pszSrc)
#undef  strcat
#define strcat(pszDst, pszSrc)          BS_strcat(pszDst, pszSrc)
#undef  strncpy
#define strncpy(pszDst, pszSrc, nCount) BS_strncpy(pszDst, pszSrc, nCount)
// The numbers are 0 to 32767, as the sources expect (rand() / 32767.0), and each thread has a
// sequence and a strtok text of its own.
int   BS_rand();
void  BS_srand(unsigned nSeed);
char* BS_strtok(char* psz, const char* pszDelimiters);
#undef  RAND_MAX
#define RAND_MAX                        0x7FFF
#define rand()                          BS_rand()
#define srand(nSeed)                    BS_srand(nSeed)
#define strtok(psz, pszDelimiters)      BS_strtok(psz, pszDelimiters)
#define _atoi64(s)      strtoll((s), NULL, 10)
#define _strtoi64       strtoll
#define _strtoui64      strtoull
#define _alloca         __builtin_alloca
#define _isnan(x)       __builtin_isnan(x)
#define _finite(x)      __builtin_isfinite(x)
#define strtok_s        strtok_r
#define _getpid         getpid
#define _getcwd         getcwd
#define _read           read
#define _write          write

// A copy that does not fit: the target becomes empty and an error is returned (the Microsoft
// functions end the process, or call the handler the program sets).
errno_t strcpy_s(char* pszDst, size_t cch, const char* pszSrc);
errno_t strncpy_s(char* pszDst, size_t cch, const char* pszSrc, size_t nCount);
errno_t strcat_s(char* pszDst, size_t cch, const char* pszSrc);
errno_t wcscpy_s(wchar_t* pwszDst, size_t cch, const wchar_t* pwszSrc);
errno_t _strlwr_s(char* psz, size_t cch);
char* _strlwr(char* psz);
char* _strupr(char* psz);
int _access(const char* pszPath, int nMode);
int _vsnprintf(char* psz, size_t cch, const char* pszFormat, va_list args);     // -1: does not fit, not ended
#define _splitpath(pszPath, pszDrive, pszDir, pszName, pszExt) \
    _splitpath_s(pszPath, pszDrive, _MAX_DRIVE, pszDir, _MAX_DIR, pszName, _MAX_FNAME, pszExt, _MAX_EXT)
#define _makepath(pszPath, pszDrive, pszDir, pszName, pszExt) \
    _makepath_s(pszPath, _MAX_PATH, pszDrive, pszDir, pszName, pszExt)
errno_t _itoa_s(int n, char* psz, size_t cch, int nRadix);
errno_t _i64toa_s(long long n, char* psz, size_t cch, int nRadix);
errno_t _dupenv_s(char** ppsz, size_t* pcch, const char* pszName);
errno_t _splitpath_s(const char* pszPath, char* pszDrive, size_t cchDrive, char* pszDir, size_t cchDir,
                     char* pszName, size_t cchName, char* pszExt, size_t cchExt);
errno_t _makepath_s(char* pszPath, size_t cch, const char* pszDrive, const char* pszDir,
                    const char* pszName, const char* pszExt);
template <size_t N> inline errno_t strcpy_s(char (&sz)[N], const char* psz)             { return strcpy_s(sz, N, psz); }
template <size_t N> inline errno_t strcat_s(char (&sz)[N], const char* psz)             { return strcat_s(sz, N, psz); }
template <size_t N> inline errno_t strncpy_s(char (&sz)[N], const char* psz, size_t n)  { return strncpy_s(sz, N, psz, n); }
template <size_t N> inline errno_t _itoa_s(int n, char (&sz)[N], int nRadix)            { return _itoa_s(n, sz, N, nRadix); }
template <size_t N> inline errno_t _i64toa_s(long long n, char (&sz)[N], int nRadix)    { return _i64toa_s(n, sz, N, nRadix); }

unsigned char* _mbsstr(const unsigned char* psz, const unsigned char* pszFind);
unsigned char* _mbsrchr(const unsigned char* psz, unsigned int ch);
unsigned char* _mbstok_s(unsigned char* psz, const unsigned char* pszDelim, unsigned char** ppContext);

// ------------------------------------------------------------------ formatted text
// The formats are the Microsoft ones: %I64d, and %ld is 4 bytes (a DWORD).
int BS_vsnprintf(char* psz, size_t cch, const char* pszFormat, va_list args);
int BS_snprintf(char* psz, size_t cch, const char* pszFormat, ...);
int BS_vfprintf(FILE* pFile, const char* pszFormat, va_list args);
int BS_fprintf(FILE* pFile, const char* pszFormat, ...);
int BS_printf(const char* pszFormat, ...);
int _vsnprintf_s(char* psz, size_t cch, size_t nCount, const char* pszFormat, va_list args);
int _snprintf_s(char* psz, size_t cch, size_t nCount, const char* pszFormat, ...);
int vsprintf_s(char* psz, size_t cch, const char* pszFormat, va_list args);
int sprintf_s(char* psz, size_t cch, const char* pszFormat, ...);
template <size_t N> inline int vsprintf_s(char (&sz)[N], const char* pszFormat, va_list args) { return vsprintf_s(sz, N, pszFormat, args); }
template <size_t N, class... A> inline int sprintf_s(char (&sz)[N], const char* pszFormat, A... args) { return sprintf_s(sz, N, pszFormat, args...); }
#define printf      BS_printf
#define fprintf     BS_fprintf
#define vfprintf    BS_vfprintf
#define fprintf_s   BS_fprintf
#define snprintf    BS_snprintf
#define vsnprintf   BS_vsnprintf
// No %s, %c or %l in the formats of the servers.
#define sscanf_s    sscanf
#define fscanf_s    fscanf
namespace std
{
using ::BS_printf;
using ::BS_fprintf;
using ::BS_vfprintf;
using ::BS_snprintf;
using ::BS_vsnprintf;
}

// ------------------------------------------------------------------ files
FILE* BS_fopen(const char* pszPath, const char* pszMode);
errno_t fopen_s(FILE** ppFile, const char* pszPath, const char* pszMode);
#define fopen       BS_fopen
namespace std { using ::BS_fopen; }

// ------------------------------------------------------------------ time
__time32_t _time32(__time32_t* pt);
__time64_t _time64(__time64_t* pt);
__time32_t _mktime32(struct tm* ptm);
__time64_t _mktime64(struct tm* ptm);
__time64_t _mkgmtime64(struct tm* ptm);
errno_t _localtime32_s(struct tm* ptm, const __time32_t* pt);
errno_t _localtime64_s(struct tm* ptm, const __time64_t* pt);
errno_t localtime_s(struct tm* ptm, const time_t* pt);
errno_t _get_timezone(long* plSeconds);
#define _tzset      tzset

inline unsigned int _rotr(unsigned int n, int s) { s &= 31; return s ? (n >> s) | (n << (32 - s)) : n; }

typedef int (*_onexit_t)();
_onexit_t _onexit(_onexit_t pfn);
typedef void (*_invalid_parameter_handler)(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t);
inline _invalid_parameter_handler _set_invalid_parameter_handler(_invalid_parameter_handler) { return NULL; }
#define _OUT_TO_STDERR      1
#define _WRITE_ABORT_MSG    1
#define _CALL_REPORTFAULT   2
inline int _set_error_mode(int n)                                   { return n; }
inline unsigned _set_abort_behavior(unsigned nFlags, unsigned)      { return nFlags; }
#define _ReturnAddress()    __builtin_return_address(0)
#endif // __cplusplus
