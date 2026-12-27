#pragma once

// Winsock names for the sockets of Linux.
#include <windows.h>

#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/socket.h>

typedef int SOCKET;
#define INVALID_SOCKET      (-1)
#define SOCKET_ERROR        (-1)
#define SD_RECEIVE          SHUT_RD
#define SD_SEND             SHUT_WR
#define SD_BOTH             SHUT_RDWR
#define WSAEWOULDBLOCK      EWOULDBLOCK
#define WSAEINTR            EINTR
#define WSAEINVAL           EINVAL
#define WSAENOPROTOOPT      ENOPROTOOPT
#define WSAEADDRINUSE       EADDRINUSE
#define WSAECONNRESET       ECONNRESET
#define WSAETIMEDOUT        ETIMEDOUT
#define WSAEMSGSIZE         EMSGSIZE
typedef struct WSAData { WORD wVersion, wHighVersion; } WSADATA;
typedef struct sockaddr     SOCKADDR;
typedef struct sockaddr_in  SOCKADDR_IN;
typedef struct in_addr      IN_ADDR;
typedef struct hostent      HOSTENT;
inline int  WSAStartup(WORD wVersion, WSADATA* p)   { p->wVersion = p->wHighVersion = wVersion; return 0; }
inline int  WSACleanup()                            { return 0; }
inline int  WSAGetLastError()                       { return errno; }
inline void WSASetLastError(int nError)             { errno = nError; }
// Closing a socket ends a recvfrom or accept another thread waits in; close() alone does not.
inline int  closesocket(SOCKET s)                   { ::shutdown(s, SHUT_RDWR); return close(s); }
inline int  ioctlsocket(SOCKET s, unsigned long nCommand, unsigned long* p)
{
    int n = (int)*p;
    return ioctl(s, nCommand, &n);
}
// The lengths are int there.
inline int getpeername(SOCKET s, sockaddr* p, int* pn)  { return getpeername(s, p, (socklen_t*)pn); }
inline int getsockname(SOCKET s, sockaddr* p, int* pn)  { return getsockname(s, p, (socklen_t*)pn); }
inline int getsockopt(SOCKET s, int nLevel, int nOption, char* p, int* pn) { return getsockopt(s, nLevel, nOption, p, (socklen_t*)pn); }
inline int recvfrom(SOCKET s, char* p, int n, int nFlags, sockaddr* pFrom, int* pn) { return (int)recvfrom(s, p, (size_t)n, nFlags, pFrom, (socklen_t*)pn); }
