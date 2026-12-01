/*
 * tm.c
 *
 * Part of ktmutil.exe (Kernel Transaction Management Utility), System32.
 * Implements the "tm" subcommand: shows help for the transaction-manager
 * subcommands, and queries/prints information about a KTM transaction
 * manager identified by GUID.
 *
 * Message IDs used from ktmutil's message table (facility 0x0000,
 * message-id 0x400027xx):
 *
 *   0x4000271a  "%1 is an invalid parameter."
 *   0x4000271b  "OldestTransactionTxGuid:  %1!s!"
 *   0x40002726  "Log Path:                 %1!s!"
 *   0x40002727  "TmGuid:                   %1!s!"
 *   0x4000272d  (TmHelp body — no placeholders)
 *   0x4000272e  (usage — no placeholders)
 *
 * DisplayMsg/DisplayErrorMsg are variadic and forward their va_list to
 * FormatMessageW, so passing the extra arguments below causes the %1!s!
 * insertions to be filled in.
 */

#include <windows.h>
#include <winternl.h>
#include <combaseapi.h>
#include <ktmw32.h>
#include "msg.h"

/* Provided by utility.c. Variadic so the %n placeholders in the message
   table are substituted. */
extern void __cdecl DisplayErrorMsg(long dwMessageId, ...);
extern void __cdecl DisplayMsg(long dwMessageId, ...);

/* Ntdll / KTM native APIs used here (not all exposed by the public SDK). */
extern NTSTATUS NTAPI NtQueryInformationTransactionManager(
    HANDLE  TransactionManagerHandle,
    int     TransactionManagerInformationClass,
    PVOID   TransactionManagerInformation,
    ULONG   TransactionManagerInformationLength,
    PULONG  ReturnLength);

extern ULONG NTAPI RtlNtStatusToDosError(NTSTATUS Status);

extern NTSTATUS NTAPI RtlStringFromGUID(
    const GUID*     Guid,
    UNICODE_STRING* GuidString);

int __cdecl TmHelp(int argc, wchar_t** argv)
{
    DisplayMsg(MY_MESSAGE_272D);
    return FALSE;
}

int __cdecl TmInfo(int argc, wchar_t** argv)
{
    GUID            transactionManagerId;
    GUID            oldestTransactionId;
    BYTE            buffer[0x1000];
    UNICODE_STRING  guidString;
    NTSTATUS        status;
    HANDLE          hTransactionManager;
    TRANSACTIONMANAGER_LOGPATH_INFORMATION* logPathInfo;

    if (argc != 1)
    {
        DisplayMsg(MY_MESSAGE_272E);                     /* usage */
        return TRUE;
    }

    if (IIDFromString(argv[0], &transactionManagerId) != S_OK)
    {
        DisplayMsg(MY_MESSAGE_271A, argv[0]);            /* "%1 is an invalid parameter." */
        DisplayMsg(MY_MESSAGE_272E);                     /* usage */
        return TRUE;
    }

    hTransactionManager = OpenTransactionManagerById(
                              &transactionManagerId, 0x20001, 0);
    if (hTransactionManager == INVALID_HANDLE_VALUE)
    {
        DisplayErrorMsg((long)GetLastError());
        return TRUE;
    }

    status = NtQueryInformationTransactionManager(
                 hTransactionManager,
                 TransactionManagerLogPathInformation,
                 buffer, sizeof(buffer), NULL);
    if (status >= 0)
    {
        logPathInfo = (TRANSACTIONMANAGER_LOGPATH_INFORMATION*)buffer;

        DisplayMsg(MY_MESSAGE_2727, argv[0]);              /* "TmGuid:                   %1!s!" */
        DisplayMsg(MY_MESSAGE_2726, logPathInfo->LogPath); /* "Log Path:                 %1!s!" */

        status = NtQueryInformationTransactionManager(
                     hTransactionManager,
                     TransactionManagerOldestTransactionInformation,
                     &oldestTransactionId, sizeof(oldestTransactionId), NULL);
        if (status >= 0)
        {
            RtlStringFromGUID(&oldestTransactionId, &guidString);
            DisplayMsg(MY_MESSAGE_271B, guidString.Buffer); /* "OldestTransactionTxGuid:  %1!s!" */
            CloseHandle(hTransactionManager);
            return FALSE;
        }
    }

    DisplayErrorMsg((long)RtlNtStatusToDosError(status));
    return TRUE;
}

