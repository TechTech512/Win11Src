#include <windows.h>
#include <winsock2.h>
#include <stdlib.h>

wchar_t * __cdecl GetFileFromPath(wchar_t *path)
{
    wchar_t *filename = path;
    wchar_t *p;

    for (p = path; *p != L'\0'; ++p) {
        if (*p == L'\\' || *p == L'/') {
            filename = p + 1;
        }
    }

    for (p = filename; *p != L'\0'; ++p) {
        if (*p == L';') {
            *p = L'\0';
        }
    }

    return filename;
}

int __cdecl tcpcmd_sendA(SOCKET s, char *buf, int len, int flags)
{
    int result;
    int error;
    int backoff = 10;

    (void)flags;

    for (;;) {
        result = send(s, buf, len, 0);
        if (result != -1) {
            return result;
        }

        error = GetLastError();
        if (error != WSAEWOULDBLOCK) {
            break;
        }

        Sleep(backoff);
        backoff *= 10;
    }

    return -1;
}

int __cdecl tcpcmd_sendW(SOCKET s, const wchar_t *text, int len, int flags)
{
    int required;
    char *buffer;
    int result;
    int error;
    int backoff;

    (void)len;
    (void)flags;

    required = WideCharToMultiByte(CP_UTF8, 0, text, -1, NULL, 0, NULL, NULL);
    buffer = (char *)malloc(required);
    if (buffer == NULL) {
        WSASetLastError(WSAEWOULDBLOCK);
        return -1;
    }

    WideCharToMultiByte(CP_UTF8, 0, text, -1, buffer, required, NULL, NULL);

    backoff = 10;
    for (;;) {
        result = send(s, buffer, required, 0);
        if (result != -1) {
            break;
        }

        error = GetLastError();
        if (error != WSAEWOULDBLOCK) {
            break;
        }

        Sleep(backoff);
        backoff *= 10;
    }

    free(buffer);
    return result;
}

/*
 * Neutral entry point. The buffer type is determined by the compilation mode:
 * LPTSTR is char* in ANSI builds and wchar_t* in Unicode builds, so callers
 * use the same signature regardless of how the program is compiled.
 */
int __cdecl tcpcmd_send(SOCKET s, LPTSTR buf, int len, int flags)
{
#ifdef UNICODE
    return tcpcmd_sendW(s, buf, len, flags);
#else
    return tcpcmd_sendA(s, buf, len, flags);
#endif
}
