#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include <stdlib.h>
#include "tcpcmd.h"

/*
 * Global path buffer defined in another translation unit.
 */
wchar_t lfile[] = {0};

wchar_t * __cdecl tempfile(wchar_t *param_1)
{
    wchar_t *base = lfile;
    wchar_t *after_last_slash = lfile;
    wchar_t *p;
    wchar_t temp_name[16];
    DWORD pid;
    size_t prefix_len;
    size_t temp_len;
    size_t total;
    wchar_t *result;
    size_t i;

    (void)param_1;

    for (p = lfile; *p != L'\0'; ++p) {
        if (*p == L'/') {
            after_last_slash = p + 1;
        }
    }

    pid = GetCurrentProcessId();
    swprintf_s(temp_name, 0xF, L"TFTP%d", pid);

    temp_len = wcslen(temp_name);
    prefix_len = (size_t)(after_last_slash - base);
    total = prefix_len + temp_len + 1;

    result = (wchar_t *)calloc(total, sizeof(wchar_t));
    if (result != NULL) {
        for (i = 0; i < prefix_len; ++i) {
            result[i] = base[i];
        }
        result[prefix_len] = L'\0';
        wcscat_s(result, total, temp_name);
    }

    return result;
}

