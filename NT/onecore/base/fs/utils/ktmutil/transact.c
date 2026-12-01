/*
 * transact.c
 *
 * Part of ktmutil.exe (Kernel Transaction Management Utility), System32.
 *
 * Implements:
 *   - DisplayEnlistmentCrmInfo     (helper: show CRM ids for an enlistment)
 *   - ForceCommitTransaction       (handler: "tx force commit ...")
 *   - ForceRollbackTransaction     (handler: "tx force rollback ...")
 *   - OpenEnlistmentForForce       (helper: open a forceable enlistment)
 *   - TransactionHelp              (handler: "tx help"/"tx ?")
 *   - TransactionInfo              (handler: "tx info ...")
 *
 * Note: this file is a faithful reconstruction.  In particular,
 *   - handles are not closed on error paths (the decompiled binary leaks
 *     them too);
 *   - RtlStringFromGUID's UNICODE_STRING is never freed;
 *   - the subordinate-enlistment comparison compares EnlistmentId (offset 0)
 *     with the TmGuid, while the superior-enlistment comparison compares
 *     ResourceManagerId (offset 0x10) with the TmGuid.  The asymmetry is in
 *     the binary as decompiled.
 *
 * Message IDs used from ktmutil's message table:
 *   0x40002712  (tx force usage — no placeholders)
 *   0x40002714  (tx info usage — no placeholders)
 *   0x40002715  (tx help — no placeholders)
 *   0x4000271d  "SuperiorResourceManager:  %1!s!"
 *   0x4000271e  "SubordinateResourceManager:  %1!s!"
 *   0x4000271f  "    CrmTransactionManagerId:     %1!s!"
 *   0x40002720  "    CrmResourceManagerId:        %1!s!"
 *   0x40002721  "    CrmEnlistmentId:             %1!s!"
 *   0x40002724  "SuperiorEnlistment:          %1!s!"
 *   0x40002725  "SubordinateEnlistment:       %1!s!"
 *   0x40002728  "TxGuid:                      %1!s!"
 *   0x40002729  "Outcome:                     Undetermined"
 *   0x4000272a  "Outcome:                     Committed"
 *   0x4000272b  "Outcome:                     Rolled Back"
 *   0x4000272c  "TransactionDescription:     %1!s!"
 *   0x4000272f  (force-on-non-undetermined warning — no placeholders)
 */

#pragma warning (disable:4005)
#include <windows.h>
#include <winternl.h>
#include <combaseapi.h>
#include <ktmw32.h>
#include <ntstatus.h>
#include "msg.h"

/* Provided by utility.c (variadic so %n placeholders are substituted). */
extern void __cdecl DisplayMsg(long dwMessageId, ...);
extern void __cdecl DisplayErrorMsg(long dwMessageId, ...);

/* Ntdll / KTM native APIs. */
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

extern NTSTATUS NTAPI NtOpenResourceManager(
    PHANDLE            ResourceManagerHandle,
    ACCESS_MASK        DesiredAccess,
    HANDLE             TransactionManagerHandle,
    LPGUID             ResourceManagerId,
    ULONG              OpenOptions);

extern NTSTATUS NTAPI NtOpenEnlistment(
    PHANDLE            EnlistmentHandle,
    ACCESS_MASK        DesiredAccess,
    HANDLE             ResourceManagerHandle,
    LPGUID             EnlistmentId,
    POBJECT_ATTRIBUTES ObjectAttributes);

extern NTSTATUS NTAPI NtQueryInformationEnlistment(
    HANDLE  EnlistmentHandle,
    int     EnlistmentInformationClass,
    PVOID   EnlistmentInformation,
    ULONG   EnlistmentInformationLength,
    PULONG  ReturnLength);

extern ULONG    NTAPI RtlNtStatusToDosError(NTSTATUS Status);
extern NTSTATUS NTAPI RtlStringFromGUID(const GUID *Guid, UNICODE_STRING *GuidString);

/* KTM APIs imported from ktmw32.dll. */
extern HANDLE WINAPI OpenTransactionManagerById(
    LPGUID TmIdentity,
    ACCESS_MASK DesiredAccess,
    ULONG OpenOptions);

extern BOOL WINAPI CommitEnlistment(HANDLE EnlistmentHandle, PLARGE_INTEGER TmVirtualClock);
extern BOOL WINAPI RollbackEnlistment(HANDLE EnlistmentHandle, PLARGE_INTEGER TmVirtualClock);

/*
 * DisplayEnlistmentCrmInfo
 *   Given a transaction-manager handle and an enlistment pair
 *   (EnlistmentId + ResourceManagerId), opens the enlistment and prints the
 *   three CRM GUIDs associated with it.
 */
int __cdecl DisplayEnlistmentCrmInfo(HANDLE hTm, TRANSACTION_ENLISTMENT_PAIR *pair)
{
    NTSTATUS  status;
    HANDLE    hRm;
    HANDLE    hEn;
    ENLISTMENT_CRM_INFORMATION crmInfo;
    UNICODE_STRING guidString;

    status = NtOpenResourceManager(&hRm, 0x120001, hTm,
                                   &pair->ResourceManagerId, 0);
    if (status >= 0)
    {
        status = NtOpenEnlistment(&hEn, 0x20001, hRm,
                                  &pair->EnlistmentId, 0);
        if (status >= 0)
        {
            status = NtQueryInformationEnlistment(
                         hEn, EnlistmentCrmInformation,
                         &crmInfo, sizeof(crmInfo), NULL);
            if (status >= 0)
            {
                RtlStringFromGUID(&crmInfo.CrmTransactionManagerId, &guidString);
                DisplayMsg(MY_MESSAGE_271F, guidString.Buffer);

                RtlStringFromGUID(&crmInfo.CrmResourceManagerId, &guidString);
                DisplayMsg(MY_MESSAGE_2720, guidString.Buffer);

                RtlStringFromGUID(&crmInfo.CrmEnlistmentId, &guidString);
                DisplayMsg(MY_MESSAGE_2721, guidString.Buffer);

                CloseHandle(hEn);
                CloseHandle(hRm);
                return 0;
            }
        }
    }

    DisplayErrorMsg((long)RtlNtStatusToDosError(status));
    return 1;
}

/*
 * OpenEnlistmentForForce
 *   Given a transaction-manager handle and a transaction GUID, opens the
 *   transaction, verifies that its outcome is still undetermined, and then
 *   opens the superior enlistment that can be forced to a final outcome.
 *   Returns that enlistment handle, or (void *)-1 on any failure.
 */
void * __cdecl OpenEnlistmentForForce(HANDLE hTm, GUID *txGuid)
{
    NTSTATUS status;
    HANDLE   hTx;
    HANDLE   hRm;
    HANDLE   hEn;
    TRANSACTION_PROPERTIES_INFORMATION  props;
    TRANSACTION_ENLISTMENT_PAIR         superiorPair;

    status = NtOpenTransaction(&hTx, 0x120001, NULL, txGuid, hTm);
    if (status < 0)
    {
        DisplayErrorMsg((long)RtlNtStatusToDosError(status));
        return (void *)-1;
    }

    status = NtQueryInformationTransaction(
                 hTx, TransactionPropertiesInformation,
                 &props, 0x1000, NULL);
    if (status < 0)
    {
        DisplayErrorMsg((long)RtlNtStatusToDosError(status));
        return (void *)-1;
    }

    if (props.Outcome != TransactionOutcomeUndetermined)
    {
        DisplayMsg(MY_MESSAGE_272F);
        return (void *)-1;
    }

    status = NtQueryInformationTransaction(
                 hTx, TransactionSuperiorEnlistmentInformation,
                 &superiorPair, 0x20, NULL);
    if (status < 0)
    {
        DisplayErrorMsg((long)RtlNtStatusToDosError(status));
        return (void *)-1;
    }

    status = NtOpenResourceManager(&hRm, 0x120001, hTm,
                                   &superiorPair.ResourceManagerId, 0);
    if (status < 0)
    {
        DisplayErrorMsg((long)RtlNtStatusToDosError(status));
        return (void *)-1;
    }

    status = NtOpenEnlistment(&hEn, 0x2001c, hRm,
                              &superiorPair.EnlistmentId, 0);
    if (status < 0)
    {
        DisplayErrorMsg((long)RtlNtStatusToDosError(status));
        return (void *)-1;
    }

    CloseHandle(hTx);
    CloseHandle(hTm);
    CloseHandle(hRm);
    return hEn;
}

/*
 * ForceCommitTransaction
 *   "ktmutil tx force commit {TmGuid} {TxGuid}"
 */
int __cdecl ForceCommitTransaction(int argc, wchar_t **argv)
{
    GUID   tmGuid;
    GUID   txGuid;
    HANDLE hTm;
    HANDLE hEn;

    if (argc == 2 &&
        IIDFromString(argv[0], &tmGuid) == 0 &&
        IIDFromString(argv[1], &txGuid) == 0)
    {
        hTm = OpenTransactionManagerById(&tmGuid, 0x20001, 0);
        if (hTm != INVALID_HANDLE_VALUE)
        {
            hEn = (HANDLE)OpenEnlistmentForForce(hTm, &txGuid);
            if (hEn == INVALID_HANDLE_VALUE)
            {
                return TRUE;
            }
            if (CommitEnlistment(hEn, 0))
            {
                CloseHandle(hEn);
                return FALSE;
            }
        }
        DisplayErrorMsg((long)GetLastError());
        return TRUE;
    }

    DisplayMsg(MY_MESSAGE_2712);
    return TRUE;
}

/*
 * ForceRollbackTransaction
 *   "ktmutil tx force rollback {TmGuid} {TxGuid}"
 */
int __cdecl ForceRollbackTransaction(int argc, wchar_t **argv)
{
    GUID   tmGuid;
    GUID   txGuid;
    HANDLE hTm;
    HANDLE hEn;

    if (argc == 2 &&
        IIDFromString(argv[0], &tmGuid) == 0 &&
        IIDFromString(argv[1], &txGuid) == 0)
    {
        hTm = OpenTransactionManagerById(&tmGuid, 0x20001, 0);
        if (hTm != INVALID_HANDLE_VALUE)
        {
            hEn = (HANDLE)OpenEnlistmentForForce(hTm, &txGuid);
            if (hEn == INVALID_HANDLE_VALUE)
            {
                return TRUE;
            }
            if (RollbackEnlistment(hEn, 0))
            {
                CloseHandle(hEn);
                return FALSE;
            }
        }
        DisplayErrorMsg((long)GetLastError());
        return TRUE;
    }

    DisplayMsg(MY_MESSAGE_2712);
    return TRUE;
}

/*
 * TransactionHelp
 *   "ktmutil tx help" / "ktmutil tx ?"
 */
int __cdecl TransactionHelp(int argc, wchar_t **argv)
{
    DisplayMsg(MY_MESSAGE_2715);
    return FALSE;
}

/*
 * TransactionInfo
 *   "ktmutil tx info {TmGuid} {TxGuid}"
 */
int __cdecl TransactionInfo(int argc, wchar_t **argv)
{
    int     result = 1;
    GUID    tmGuid;
    GUID    txGuid;
    HANDLE  hTm = NULL;
    HANDLE  hTx = NULL;
    NTSTATUS status = 0;
    ULONG   i;
    ULONG   count;
    UNICODE_STRING guidString;

    union {
        TRANSACTION_PROPERTIES_INFORMATION   props;
        TRANSACTION_ENLISTMENTS_INFORMATION  enlistments;
        TRANSACTION_ENLISTMENT_PAIR          superiorPair;
        BYTE                                 raw[0x1000];
    } info;

    if (argc != 2)
    {
        DisplayMsg(MY_MESSAGE_2714);
        goto done;
    }

    if (IIDFromString(argv[0], &tmGuid) != 0)
    {
        DisplayMsg(MY_MESSAGE_2714);
        goto done;
    }

    if (IIDFromString(argv[1], &txGuid) != 0)
    {
        DisplayMsg(MY_MESSAGE_2714);
        goto done;
    }

    hTm = OpenTransactionManagerById(&tmGuid, 0x20001, 0);
    if (hTm == INVALID_HANDLE_VALUE)
    {
        DisplayErrorMsg((long)GetLastError());
        goto done;
    }

    status = NtOpenTransaction(&hTx, 0x120001, NULL, &txGuid, hTm);
    if (status < 0)
    {
        goto error;
    }

    status = NtQueryInformationTransaction(
                 hTx, TransactionPropertiesInformation,
                 info.raw, 0x1000, NULL);
    if (status < 0)
    {
        goto error;
    }

    DisplayMsg(MY_MESSAGE_2728, argv[1]);
    DisplayMsg(MY_MESSAGE_272C, info.props.Description);

    if (info.props.Outcome == TransactionOutcomeUndetermined)
    {
        DisplayMsg(MY_MESSAGE_2729);
    }
    else if (info.props.Outcome == TransactionOutcomeCommitted)
    {
        DisplayMsg(MY_MESSAGE_272A);
    }
    else if (info.props.Outcome == TransactionOutcomeAborted)
    {
        DisplayMsg(MY_MESSAGE_272B);
    }

    /* Superior enlistment (single pair). */
    status = NtQueryInformationTransaction(
                 hTx, TransactionSuperiorEnlistmentInformation,
                 &info.superiorPair, 0x20, NULL);
    if (status != STATUS_TRANSACTION_NO_SUPERIOR)
    {
        if (status < 0)
        {
            goto error;
        }

        RtlStringFromGUID(&info.superiorPair.EnlistmentId, &guidString);
        DisplayMsg(MY_MESSAGE_2724, guidString.Buffer);

        RtlStringFromGUID(&info.superiorPair.ResourceManagerId, &guidString);
        DisplayMsg(MY_MESSAGE_271D, guidString.Buffer);

        if (RtlCompareMemory(&info.superiorPair.ResourceManagerId,
                             &tmGuid, 0x10) == 0x10)
        {
            DisplayEnlistmentCrmInfo(hTm, &info.superiorPair);
        }
    }

    /* Subordinate enlistments (array).  NOTE: the comparison below uses
       EnlistmentId (offset 0) rather than ResourceManagerId (offset 0x10),
       matching the decompiled binary even though it looks inconsistent
       with the superior case above. */
    status = NtQueryInformationTransaction(
                 hTx, TransactionEnlistmentInformation,
                 info.raw, 0x1000, NULL);
    if (status < 0)
    {
        goto error;
    }

    count = info.enlistments.NumberOfEnlistments;
    for (i = 0; i < count; i++)
    {
        TRANSACTION_ENLISTMENT_PAIR *pair = &info.enlistments.EnlistmentPair[i];

        RtlStringFromGUID(&pair->EnlistmentId, &guidString);
        DisplayMsg(MY_MESSAGE_2725, guidString.Buffer);

        RtlStringFromGUID(&pair->ResourceManagerId, &guidString);
        DisplayMsg(MY_MESSAGE_271E, guidString.Buffer);

        if (RtlCompareMemory(&pair->EnlistmentId, &tmGuid, 0x10) == 0x10)
        {
            DisplayEnlistmentCrmInfo(hTm, pair);
        }
    }

    CloseHandle(hTx);
    CloseHandle(hTm);
    result = 0;
    goto done;

error:
    DisplayErrorMsg((long)RtlNtStatusToDosError(status));

done:
    return result;
}

