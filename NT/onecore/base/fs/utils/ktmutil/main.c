/*
 * main.c
 *
 * Part of ktmutil.exe (Kernel Transaction Management Utility), System32.
 *
 * Entry point and command dispatch:
 *   - FindCommand : case-insensitive lookup in a COMMAND_VECTOR table.
 *   - Force       : dispatcher for "ktmutil tx force commit|rollback ...".
 *   - wmain       : checks admin membership and dispatches the top-level
 *                   "tx"/"Tm" command to its handler.
 *
 * Message IDs used from ktmutil's message table:
 *   0x40002710  "---- Commands Supported ----"
 *   0x40002719  "The KTMUTIL utility requires that you have administrative privileges."
 *   0x4000271a  "%1 is an invalid parameter."
 */

#include <windows.h>
#include <combaseapi.h>
#include <locale.h>
#include <wchar.h>
#include "msg.h"

#pragma warning(disable: 4996)  /* GetVersionExW is deprecated */

/* Provided by utility.c (variadic so %n placeholders are substituted). */
extern void __cdecl DisplayMsg(long dwMessageId, ...);

/*
 * A single command-table entry.  The union at offset 0x4 lets a given entry
 * be a handler function, a pointer to a nested command table, or a literal
 * help-message id, depending on how that table is consumed.
 */
typedef struct _COMMAND_VECTOR {
    wchar_t *CommandName;
    union _COMMAND_VECTOR_u_4 {
        void *make_it_compile;
        int (__cdecl *CommandFunc)(int argc, wchar_t **argv);
        struct _COMMAND_VECTOR *CommandVector;
        unsigned long HelpMessage;
    } u;
} COMMAND_VECTOR;

/* Command handlers defined in other translation units. */
extern int __cdecl TmHelp(int argc, wchar_t **argv);
extern int __cdecl TmInfo(int argc, wchar_t **argv);
extern int __cdecl ListTms(int argc, wchar_t **argv);

extern int __cdecl TransactionHelp(int argc, wchar_t **argv);
extern int __cdecl TransactionInfo(int argc, wchar_t **argv);
extern int __cdecl ListTransactions(int argc, wchar_t **argv);

extern int __cdecl ForceHelp(int argc, wchar_t **argv);
extern int __cdecl ForceCommitTransaction(int argc, wchar_t **argv);
extern int __cdecl ForceRollbackTransaction(int argc, wchar_t **argv);

/* Handlers defined in this file. */
int __cdecl Force(int argc, wchar_t **argv);
int __cdecl Forget(int argc, wchar_t **argv);

/*
 * Command tables, mirroring the .data image at 0x403000..0x40309c exactly.
 *   CmdVectorTm         @ 0x403000
 *   CmdVectorTransaction@ 0x403028
 *   CmdVectorForce      @ 0x403060
 *   CmdVectorGroups     @ 0x403088
 *
 * Note that CmdVectorGroups entries use the CommandVector union member
 * (they point at nested tables), while the three sub-tables use the
 * CommandFunc member (they point at handler functions).
 */
static COMMAND_VECTOR CmdVectorTm[] = {
    { L"?",    { .CommandFunc = TmHelp           } },
    { L"help", { .CommandFunc = TmHelp           } },
    { L"list", { .CommandFunc = ListTms          } },
    { L"info", { .CommandFunc = TmInfo           } },
    { NULL,    { .make_it_compile = NULL         } }
};

static COMMAND_VECTOR CmdVectorTransaction[] = {
    { L"?",      { .CommandFunc = TransactionHelp          } },
    { L"help",   { .CommandFunc = TransactionHelp          } },
    { L"list",   { .CommandFunc = ListTransactions} },
    { L"info",   { .CommandFunc = TransactionInfo          } },
    { L"force",  { .CommandFunc = Force           } },
    { L"forget", { .CommandFunc = Forget          } },
    { NULL,      { .make_it_compile = NULL        } }
};

static COMMAND_VECTOR CmdVectorForce[] = {
    { L"?",        { .CommandFunc = ForceHelp      } },
    { L"help",     { .CommandFunc = ForceHelp      } },
    { L"commit",   { .CommandFunc = ForceCommitTransaction    } },
    { L"rollback", { .CommandFunc = ForceRollbackTransaction  } },
    { NULL,        { .make_it_compile = NULL       } }
};

static COMMAND_VECTOR CmdVectorGroups[] = {
    { L"tx", { .CommandVector = CmdVectorTransaction } },
    { L"Tm", { .CommandVector = CmdVectorTm          } },
    { NULL,  { .make_it_compile = NULL               } }
};

/*
 * FindCommand
 *   Case-insensitive linear search for a command entry by name.
 *   Returns the matching entry, or NULL if not found (the table is
 *   terminated by an entry whose CommandName is NULL).
 */
COMMAND_VECTOR * __cdecl FindCommand(COMMAND_VECTOR *table, wchar_t *name)
{
    COMMAND_VECTOR *entry;

    while ((entry = table, entry->CommandName != NULL) &&
           _wcsicmp(entry->CommandName, name) != 0)
    {
        table = table + 1;
    }

    return (entry->CommandName != NULL) ? entry : NULL;
}

/*
 * Force
 *   Dispatcher for "ktmutil tx force <commit|rollback> ...".
 *     - With no arguments, calls the "?" entry (ForceHelp) to show usage.
 *     - Otherwise dispatches to the matching subcommand handler with the
 *       arguments shifted left by one.
 */
int __cdecl Force(int argc, wchar_t **argv)
{
    int result;
    COMMAND_VECTOR *cmd;
    COMMAND_VECTOR *helpCmd;

    if (argc == 0)
    {
        helpCmd = FindCommand(CmdVectorForce, L"?");
        helpCmd->u.CommandFunc(argc, argv);
        result = 0;
    }
    else
    {
        cmd = FindCommand(CmdVectorForce, argv[0]);
        if (cmd == NULL)
        {
            DisplayMsg(MY_MESSAGE_271A, argv[0]);
            helpCmd = FindCommand(CmdVectorForce, L"?");
            helpCmd->u.CommandFunc(argc - 1, argv + 1);
            result = 1;
        }
        else
        {
            result = cmd->u.CommandFunc(argc - 1, argv + 1);
        }
    }

    return result;
}

/*
 * wmain
 *   Program entry point.
 *     1. Initialise locale / heap / OS version.
 *     2. Verify the process is running as an administrator.
 *     3. Dispatch argv[1] to the top-level command handler.
 *
 * Top-level dispatch is a two-step lookup: CmdVectorGroups gives the nested
 * sub-table, then either "?" (help, argc == 2) or argv[2] (subcommand,
 * argc > 2) is looked up in that sub-table.  The sub-shift for the
 * sub-handler is argc - 3 / argv + 3, matching the decompiled call sites.
 */
int __cdecl wmain(int argc, wchar_t **argv)
{
    int result = 0;
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;
    PSID pAdminSid = NULL;
    BOOL isAdmin = FALSE;
    OSVERSIONINFOEXW osvi;
    COMMAND_VECTOR *cmd;
    COMMAND_VECTOR *subTable;
    COMMAND_VECTOR *subCmd;
    COMMAND_VECTOR *helpCmd;

    setlocale(LC_ALL, ".OCP");
    SetThreadUILanguage(0);
    HeapSetInformation(NULL, HeapEnableTerminationOnCorruption, NULL, 0);

    /* Populate OSVERSIONINFOEXW.  0x11c == sizeof(OSVERSIONINFOEXW); the
       result is unused, but the call is kept for parity with the binary. */
    osvi.dwOSVersionInfoSize = sizeof(osvi);
    GetVersionExW((LPOSVERSIONINFOW)&osvi);

    if (AllocateAndInitializeSid(&ntAuthority, 2,
                                  SECURITY_BUILTIN_DOMAIN_RID,
                                  DOMAIN_ALIAS_RID_ADMINS,
                                  0, 0, 0, 0, 0, 0, &pAdminSid))
    {
        if (!CheckTokenMembership(NULL, pAdminSid, &isAdmin))
        {
            isAdmin = FALSE;
        }
        FreeSid(pAdminSid);

        if (isAdmin)
        {
            if (argc != 1)
            {
                cmd = FindCommand(CmdVectorGroups, argv[1]);
                if (cmd != NULL)
                {
                    subTable = cmd->u.CommandVector;
                    if (argc == 2)
                    {
                        helpCmd = FindCommand(subTable, L"?");
                        helpCmd->u.CommandFunc(0, argv + 2);
                        result = FALSE;
                        goto done;
                    }
                    else
                    {
                        subCmd = FindCommand(subTable, argv[2]);
                        if (subCmd == NULL)
                        {
                            DisplayMsg(MY_MESSAGE_271A, argv[2]);
                            helpCmd = FindCommand(subTable, L"?");
                            helpCmd->u.CommandFunc(argc - 3, argv + 3);
                            result = TRUE;
                        }
                        else
                        {
                            result = subCmd->u.CommandFunc(argc - 3, argv + 3);
                        }
                        goto done;
                    }
                }

                DisplayMsg(MY_MESSAGE_271A, argv[1]);
                result = TRUE;
            }

            DisplayMsg(MY_MESSAGE_2710);
            goto done;
        }
    }

    DisplayMsg(MY_MESSAGE_2719);
    result = TRUE;

done:
    return result;
}

