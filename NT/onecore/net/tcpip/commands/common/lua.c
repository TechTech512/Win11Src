#include <windows.h>

/*
 * External functions provided by the Windows API / other translation units.
 * AllocateAndInitializeSid, CheckTokenMembership, and FreeSid are declared by
 * <windows.h>.
 */

unsigned char __cdecl IsUserInGroup(unsigned long rid);
unsigned char __cdecl IsUserLocalLogon(void);

unsigned char __cdecl IsAdministrator(void)
{
    if (IsUserInGroup(DOMAIN_ALIAS_RID_ADMINS) == 0) {
        if (IsUserInGroup(DOMAIN_ALIAS_RID_ADMINS) == 0) {
            return 0;
        }
    }

    return 1;
}

unsigned char __cdecl IsAdministratorOrLocalLogon(void)
{
    if (IsAdministrator() == 0) {
        if (IsUserLocalLogon() == 0) {
            return 0;
        }
    }

    return 1;
}

unsigned char __cdecl IsUserInGroup(unsigned long rid)
{
    PSID sid = NULL;
    BOOL isMember = FALSE;
    SID_IDENTIFIER_AUTHORITY authority = SECURITY_NT_AUTHORITY;

    if (!AllocateAndInitializeSid(
            &authority,
            2,
            SECURITY_BUILTIN_DOMAIN_RID,
            rid,
            0,
            0,
            0,
            0,
            0,
            0,
            &sid)) {
        return 0;
    }

    if (!CheckTokenMembership(NULL, sid, &isMember)) {
        FreeSid(sid);
        return 0;
    }

    FreeSid(sid);
    return isMember ? 1 : 0;
}

unsigned char __cdecl IsUserLocalLogon(void)
{
    PSID sid = NULL;
    BOOL isMember = FALSE;
    SID_IDENTIFIER_AUTHORITY authority = SECURITY_LOCAL_SID_AUTHORITY;

    if (!AllocateAndInitializeSid(
            &authority,
            1,
            SECURITY_LOCAL_LOGON_RID,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            &sid)) {
        return 0;
    }

    if (!CheckTokenMembership(NULL, sid, &isMember)) {
        FreeSid(sid);
        return 0;
    }

    FreeSid(sid);
    return isMember ? 1 : 0;
}

