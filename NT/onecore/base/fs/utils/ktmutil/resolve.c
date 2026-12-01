/*
 * resolve.c
 *
 * Part of ktmutil.exe (Kernel Transaction Management Utility), System32.
 * Implements the "forget" subcommand: opens the given transaction manager,
 * resource manager and enlistment by ID, then recovers and forcibly
 * completes the enlistment.
 */

#include <windows.h>
#include <combaseapi.h>
#include <ktmw32.h>
#include "msg.h"

/* Provided by other translation units of ktmutil.exe. */
extern void __cdecl DisplayErrorMsg(long param_1);
extern void __cdecl DisplayMsg(long param_1);

int __cdecl Forget(int argc, wchar_t** argv)
{
    GUID    transactionManagerId;
    GUID    resourceManagerId;
    GUID    enlistmentId;
    HANDLE  hTransactionManager;
    HANDLE  hResourceManager;
    HANDLE  hEnlistment;
    DWORD   dwLastError;

    if (argc != 3 ||
        IIDFromString(argv[0], &transactionManagerId) != S_OK ||
        IIDFromString(argv[1], &resourceManagerId)     != S_OK ||
        IIDFromString(argv[2], &enlistmentId)          != S_OK)
    {
        DisplayMsg(MY_MESSAGE_2713);
        return TRUE;
    }

    hTransactionManager = OpenTransactionManagerById(&transactionManagerId, 1, 0);
    if (hTransactionManager == NULL || hTransactionManager == INVALID_HANDLE_VALUE)
    {
        dwLastError = GetLastError();
        DisplayErrorMsg(dwLastError);
        return TRUE;
    }

    hResourceManager = OpenResourceManager(1, hTransactionManager, &resourceManagerId);
    CloseHandle(hTransactionManager);
    if (hResourceManager == NULL || hResourceManager == INVALID_HANDLE_VALUE)
    {
        dwLastError = GetLastError();
        DisplayErrorMsg(dwLastError);
        return TRUE;
    }

    hEnlistment = OpenEnlistment(0x2001c, hResourceManager, &enlistmentId);
    CloseHandle(hResourceManager);
    if (hEnlistment == NULL || hEnlistment == INVALID_HANDLE_VALUE)
    {
        dwLastError = GetLastError();
        DisplayErrorMsg(dwLastError);
        return TRUE;
    }

    if (!RecoverEnlistment(hEnlistment, NULL) ||
        !CommitComplete(hEnlistment, NULL))
    {
        CloseHandle(hEnlistment);
        dwLastError = GetLastError();
        DisplayErrorMsg(dwLastError);
        return TRUE;
    }

    CloseHandle(hEnlistment);
    return FALSE;
}

