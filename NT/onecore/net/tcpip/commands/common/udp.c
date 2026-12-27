#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <strsafe.h>
#include <time.h>
#include "tcpcmd.h"

/*
 * Opens a UDP socket bound to the given port.
 *
 * port          - port number to bind to, or 0 to request an ephemeral port.
 * assigned_port - receives the actual bound port. If *assigned_port is 0 on
 *                 entry, the port is cleared in the bind address so the OS
 *                 chooses an ephemeral port.
 *
 * Returns the socket handle on success, or INVALID_SOCKET (0xffffffff) on
 * failure.
 */
SOCKET __cdecl
udp_open(
        int port,
        int *assigned_port)
{
    SOCKET s;
    ADDRINFOW hints;
    PADDRINFOW result = NULL;
    wchar_t port_string[20];
    int addrlen;
    HRESULT hr;

    s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == INVALID_SOCKET) {
        return INVALID_SOCKET;
    }

    ZeroMemory(&hints, sizeof(hints));
    hints.ai_flags = AI_PASSIVE;

    hr = StringCchPrintfW(port_string, 20, L"%d", port);
    if (FAILED(hr)) {
        closesocket(s);
        return INVALID_SOCKET;
    }

    if (GetAddrInfoW(NULL, port_string, &hints, &result) != 0) {
        closesocket(s);
        return INVALID_SOCKET;
    }

    if (*assigned_port == 0) {
        ((struct sockaddr_in *)result->ai_addr)->sin_port = 0;
    }

    addrlen = (int)result->ai_addrlen;

    if (bind(s, result->ai_addr, result->ai_addrlen) == SOCKET_ERROR) {
        FreeAddrInfoW(result);
        closesocket(s);
        return INVALID_SOCKET;
    }

    if (getsockname(s, result->ai_addr, &addrlen) == SOCKET_ERROR) {
        FreeAddrInfoW(result);
        closesocket(s);
        return INVALID_SOCKET;
    }

    *assigned_port = ((struct sockaddr_in *)result->ai_addr)->sin_port;
    FreeAddrInfoW(result);

    return s;
}

/*
 * Waits for and reads a UDP datagram.
 *
 * s        - socket descriptor.
 * buf      - destination buffer for the received data.
 * addrlen  - receives the length of the source address copied into "from".
 * timeout  - select() timeout in seconds, clamped to 8.
 * from     - receives the source address of the datagram.
 * flags    - reserved / unused.
 *
 * Returns the number of bytes received, 0 if the timeout expired, or
 * SOCKET_ERROR on failure.
 */
int __cdecl
udp_read(
        SOCKET s,
        char *buf,
        int timeout,
        struct sockaddr_storage *from,
        int *addrlen,
        int flags)
{
    fd_set readfds;
    struct timeval tv;
    struct sockaddr_storage srcaddr;
    int srclen;
    int result;

    (void)flags;

    srclen = sizeof(srcaddr);

    FD_ZERO(&readfds);
    FD_SET(s, &readfds);

    (void)time(NULL);

    if (timeout > 8) {
        timeout = 8;
    }

    tv.tv_sec = timeout;
    tv.tv_usec = 0;

    result = select(0, &readfds, NULL, NULL, &tv);
    if (result < 1) {
        return 0;
    }

    result = recvfrom(s, buf, 0x59e, 0, (struct sockaddr *)&srcaddr, &srclen);

    if (from != NULL && srclen > 0) {
        memcpy(from, &srcaddr, (size_t)srclen);
    }

    *addrlen = srclen;
    return result;
}

