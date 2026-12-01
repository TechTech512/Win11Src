/*
 * utility.c
 *
 * Part of ktmutil.exe (Kernel Transaction Management Utility), System32.
 *
 * Message display helpers used by every ktmutil subcommand:
 *   - DisplayErrorMsg : prints a human-readable error / info message, falling
 *                       back to NTDLL's message table when necessary.
 *   - DisplayMsg       : prints a message from ktmutil's own message table.
 *   - OutputMessage    : measures a wide string and forwards to
 *                        OutputMessageLength.
 *   - OutputMessageLength : writes a wide string to stdout, using the console
 *                        API when attached to a console, or converting to the
 *                        current console output code page and using WriteFile
 *                        otherwise.
 */

#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include <stdlib.h>
#include "msg.h"

/* Lazily-resolved module handle for NTDLL, used as a fallback message source.
   Initialised to -1 (0xffffffff) so the first lookup happens on demand. */
void *NtDllHandle = (void *)0xffffffff;

/* Defined below; declared here so DisplayErrorMsg/DisplayMsg can call them. */
void __cdecl OutputMessage(wchar_t *message);
void __cdecl OutputMessageLength(wchar_t *message, int length);

/*
 * DisplayErrorMsg
 *   Prints a Win32/NTSTATUS error (or a ktmutil message id) to stdout.
 *
 *   First, a fixed prefix message (id 0x40002711) is printed using the
 *   application's own message table. Then the actual message text is
 *   retrieved:
 *     - ids <  0x40002710 are treated as system error codes
 *       (FORMAT_MESSAGE_FROM_SYSTEM),
 *     - ids >= 0x40002710 are treated as ktmutil resource ids
 *       (FORMAT_MESSAGE_FROM_HMODULE).
 *   If the app message table cannot supply the string, NTDLL's message
 *   table is tried as a last resort.
 *
 *   Declared variadic because the message may contain %1..%n insertion
 *   placeholders whose values are passed in the varargs.
 */
void __cdecl DisplayErrorMsg(long dwMessageId, ...)
{
    LPWSTR  lpBuffer = NULL;
    DWORD   dwFlags;
    va_list args;

    va_start(args, dwMessageId);

    /* Print the fixed "error:" prefix message from ktmutil's own table. */
    if (FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_HMODULE,
                       NULL, MY_MESSAGE_2711, 0, (LPWSTR)&lpBuffer, 0, NULL) != 0)
    {
        OutputMessage(lpBuffer);
        LocalFree(lpBuffer);
    }

    /* Choose the source of the actual message based on the id range. */
    if (dwMessageId < MY_MESSAGE_2710)
    {
        dwFlags = FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM;
    }
    else
    {
        dwFlags = FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_HMODULE;
    }

    if (FormatMessageW(dwFlags, NULL, dwMessageId, 0, (LPWSTR)&lpBuffer, 0, &args) == 0)
    {
        /* Fall back to NTDLL's own message table (e.g. for NTSTATUS codes). */
        if (NtDllHandle == (void *)0xffffffff)
        {
            NtDllHandle = (void *)GetModuleHandleW(L"NTDLL");
        }

        if (FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_HMODULE,
                           NtDllHandle, dwMessageId, 0, (LPWSTR)&lpBuffer, 0, &args) == 0)
        {
            DWORD dwError = GetLastError();
            wprintf(L"Unable to format message for id %x - %x\n", dwMessageId, dwError);
            va_end(args);
            return;
        }
    }

    OutputMessage(lpBuffer);
    OutputMessage(lpBuffer);
    OutputMessage(lpBuffer);
    LocalFree(lpBuffer);
    va_end(args);
}

/*
 * DisplayMsg
 *   Prints a ktmutil message from the application's own message table.
 *   If that fails, NTDLL's message table is tried as a fallback.
 *
 *   Declared variadic for the same reason as DisplayErrorMsg.
 */
void __cdecl DisplayMsg(long dwMessageId, ...)
{
    LPWSTR  lpBuffer = NULL;
    va_list args;

    va_start(args, dwMessageId);

    if (FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_HMODULE,
                       NULL, dwMessageId, 0, (LPWSTR)&lpBuffer, 0, &args) == 0)
    {
        if (NtDllHandle == (void *)0xffffffff)
        {
            NtDllHandle = (void *)GetModuleHandleW(L"NTDLL");
        }

        if (FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_HMODULE,
                           NtDllHandle, dwMessageId, 0, (LPWSTR)&lpBuffer, 0, &args) == 0)
        {
            DWORD dwError = GetLastError();
            wprintf(L"Unable to format message for id %x - %x\n", dwMessageId, dwError);
            va_end(args);
            return;
        }

        OutputMessage(lpBuffer);
        OutputMessage(lpBuffer);
    }

    OutputMessage(lpBuffer);
    LocalFree(lpBuffer);
    va_end(args);
}

/*
 * OutputMessage
 *   Measures the given wide string and hands it, along with its length,
 *   to OutputMessageLength.
 */
void __cdecl OutputMessage(wchar_t *message)
{
    int length = 0;

    while (message[length] != 0)
    {
        length++;
    }

    OutputMessageLength(message, length);
}

/*
 * OutputMessageLength
 *   Writes a wide string of `length` characters to standard output.
 *     - If stdout is a console, WriteConsoleW is used directly.
 *     - Otherwise the string is converted to the current console output
 *       code page and written with WriteFile.
 */
void __cdecl OutputMessageLength(wchar_t *message, int length)
{
    HANDLE hStdout;

    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hStdout == NULL)
    {
        return;
    }

    if (GetFileType(hStdout) == FILE_TYPE_CHAR)
    {
        DWORD dwMode;
        if (GetConsoleMode(hStdout, &dwMode) != 0)
        {
            DWORD dwWritten;
            WriteConsoleW(hStdout, message, length, &dwWritten, NULL);
            return;
        }
    }

    {
        UINT  cp;
        int   cbMultiByte;
        int   allocSize;
        char *buf;
        DWORD dwWritten;

        cp = GetConsoleOutputCP();
        cbMultiByte = WideCharToMultiByte(cp, 0, message, length,
                                          NULL, 0, NULL, NULL);
        allocSize = cbMultiByte + 1;
        buf = (char *)malloc(allocSize);
        if (buf != NULL)
        {
            WideCharToMultiByte(cp, 0, message, length,
                                buf, allocSize, NULL, NULL);
            WriteFile(hStdout, buf, cbMultiByte, &dwWritten, NULL);
            free(buf);
        }
    }
}

