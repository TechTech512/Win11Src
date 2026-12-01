/*
 * list.c
 *
 * Part of ktmutil.exe (Kernel Transaction Management Utility), System32.
 *
 * Implements the "tm list" and "tx list" subcommands:
 *   - ListTms          : enumerates every transaction manager in the global
 *                        namespace and prints each one's GUID and log path.
 *   - ListTransactions : enumerates transactions (globally, or restricted to
 *                        a single transaction manager when a TmGuid is given
 *                        on the command line) and prints each one's GUID and
 *                        description.
 *
 * Message IDs used from ktmutil's message table:
 *   0x40002716  (tx usage text)
 *   0x40002717  "TmGuid ... TmLogPath" header
 *   0x40002718  "TxGuid ... Description" header
 *
 * DisplayErrorMsg/DisplayMsg are variadic (see utility.c).  Calls that only
 * pass the message id therefore rely on the message having no %n inserts.
 */

#pragma warning (disable:4005)
#include <windows.h>
#include <winternl.h>
#include <ntstatus.h>
#include <combaseapi.h>
#include <ktmw32.h>
#include <stddef.h>
#include "msg.h"

/* Provided by utility.c.  Variadic so %n inserts are substituted. */
extern void __cdecl DisplayErrorMsg(long dwMessageId, ...);
extern void __cdecl DisplayMsg(long dwMessageId, ...);
extern void __cdecl OutputMessage(wchar_t *message);

/* Ntdll / KTM native APIs. */
extern NTSTATUS NTAPI NtEnumerateTransactionObject(
    HANDLE  RootObjectHandle,
    int     ObjectType,
    PVOID   ObjectCursor,
    ULONG   ObjectCursorLength,
    PULONG  ReturnLength);

extern NTSTATUS NTAPI NtOpenTransactionManager(
    PHANDLE            TransactionManagerHandle,
    ACCESS_MASK        DesiredAccess,
    POBJECT_ATTRIBUTES ObjectAttributes,
    LPCWSTR            LogFileName,
    LPGUID             TmIdentity,
    ULONG              OpenOptions);

extern NTSTATUS NTAPI NtQueryInformationTransactionManager(
    HANDLE  TransactionManagerHandle,
    int     TransactionManagerInformationClass,
    PVOID   TransactionManagerInformation,
    ULONG   TransactionManagerInformationLength,
    PULONG  ReturnLength);

extern NTSTATUS NTAPI NtOpenTransaction(
    PHANDLE            TransactionHandle,
    ACCESS_MASK        DesiredAccess,
    POBJECT_ATTRIBUTES ObjectAttributes,
    LPGUID             TransactionId,
    HANDLE             TmHandle);

extern NTSTATUS NTAPI NtQueryInformationTransaction(
    HANDLE  TransactionHandle,
    int     TransactionInformationClass,
    PVOID   TransactionInformation,
    ULONG   TransactionInformationLength,
    PULONG  ReturnLength);

extern ULONG    NTAPI RtlNtStatusToDosError(NTSTATUS Status);
extern NTSTATUS NTAPI RtlStringFromGUID(const GUID *Guid, UNICODE_STRING *GuidString);
extern VOID     NTAPI RtlFreeUnicodeString(UNICODE_STRING *UnicodeString);

int __cdecl ListTms(int argc, wchar_t** argv)
{
    KTMOBJECT_CURSOR       cursor;
    ULONG                  returnLength;
    UNICODE_STRING         guidString;
    HANDLE                 hTransactionManager;
    NTSTATUS               status;
    TRANSACTIONMANAGER_LOGPATH_INFORMATION *logPathInfo;
    BYTE                   buffer[0x1000];
    GUID                  *tmGuid;

    DisplayMsg(MY_MESSAGE_2717);                     /* TmGuid / TmLogPath header */

    ZeroMemory(&cursor, sizeof(cursor));

    status = NtEnumerateTransactionObject(
                 NULL,
                 KTMOBJECT_TRANSACTION_MANAGER,
                 &cursor, sizeof(cursor), &returnLength);
    for (;;)
    {
        if (status == STATUS_NO_MORE_ENTRIES)
        {
            return FALSE;
        }

        if (status < 0)
        {
            DisplayErrorMsg((long)RtlNtStatusToDosError(status));
            return TRUE;
        }

        tmGuid = &cursor.ObjectIds[0];
        RtlStringFromGUID(tmGuid, &guidString);

        OutputMessage(guidString.Buffer);
        OutputMessage(L" ");

        status = NtOpenTransactionManager(&hTransactionManager, 0x20001,
                                          NULL, NULL, tmGuid, 0);
        if (status < 0)
        {
            DisplayErrorMsg((long)RtlNtStatusToDosError(status));
        }
        else
        {
            status = NtQueryInformationTransactionManager(
                         hTransactionManager,
                         TransactionManagerLogPathInformation,
                         buffer, sizeof(buffer), NULL);
            if (status < 0)
            {
                DisplayErrorMsg((long)RtlNtStatusToDosError(status));
            }
            else
            {
                logPathInfo = (TRANSACTIONMANAGER_LOGPATH_INFORMATION *)buffer;
                OutputMessage(logPathInfo->LogPath);
                OutputMessage(L"\n");
            }
        }

        RtlFreeUnicodeString(&guidString);

        status = NtEnumerateTransactionObject(
                     NULL,
                     KTMOBJECT_TRANSACTION_MANAGER,
                     &cursor, sizeof(cursor), &returnLength);
    }
}

int __cdecl ListTransactions(int argc, wchar_t** argv)
{
    KTMOBJECT_CURSOR       cursor;
    ULONG                  returnLength;
    UNICODE_STRING         guidString;
    HANDLE                 hTransactionManager = NULL;
    HANDLE                 hTransaction;
    NTSTATUS               status;
    TRANSACTION_PROPERTIES_INFORMATION *txInfo;
    GUID                   tmGuid;
    BYTE                   buffer[0x1000];
    GUID                  *txGuid;

    if (argc == 1)
    {
        if (IIDFromString(argv[0], &tmGuid) != S_OK)
        {
            DisplayMsg(MY_MESSAGE_2716);             /* tx usage */
            return TRUE;
        }

        hTransactionManager = OpenTransactionManagerById(&tmGuid, 0x20001, 0);
        if (hTransactionManager == INVALID_HANDLE_VALUE)
        {
            DisplayErrorMsg((long)GetLastError());
            return TRUE;
        }
    }

    DisplayMsg(MY_MESSAGE_2718);                     /* TxGuid / Description header */

    ZeroMemory(&cursor, sizeof(cursor));

    while ((status = NtEnumerateTransactionObject(
                         hTransactionManager,
                         KTMOBJECT_TRANSACTION,
                         &cursor, sizeof(cursor), &returnLength))
           != STATUS_NO_MORE_ENTRIES)
    {
        if (status < 0)
        {
            DisplayErrorMsg((long)RtlNtStatusToDosError(status));
            return TRUE;
        }

        txGuid = &cursor.ObjectIds[0];
        RtlStringFromGUID(txGuid, &guidString);

        OutputMessage(guidString.Buffer);
        OutputMessage(L" ");

        status = NtOpenTransaction(&hTransaction, 0x120001, NULL,
                                   txGuid, hTransactionManager);
        if (status < 0 ||
            (status = NtQueryInformationTransaction(
                          hTransaction,
                          TransactionPropertiesInformation,
                          buffer, sizeof(buffer), NULL)) < 0)
        {
            DisplayErrorMsg((long)RtlNtStatusToDosError(status));
        }
        else
        {
            txInfo = (TRANSACTION_PROPERTIES_INFORMATION *)buffer;
            OutputMessage(txInfo->Description);
            OutputMessage(L" ");
        }
        OutputMessage(L"\n");

        RtlFreeUnicodeString(&guidString);
    }

    return FALSE;
}

