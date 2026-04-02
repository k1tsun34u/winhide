#include "privl.h"

BOOL privl_set(
    HANDLE hToken,
    LPCTSTR lpszPrivilege,
    BOOL bEnablePrivilege
) {
    LUID luid;
    TOKEN_PRIVILEGES tp;
    if (!LookupPrivilegeValueW(
        NULL,
        lpszPrivilege,
        &luid)
    ) return FALSE;

    tp.PrivilegeCount = 1;
    tp.Privileges[0].Luid = luid;
    if (bEnablePrivilege) tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    else tp.Privileges[0].Attributes = 0;

    if (!AdjustTokenPrivileges(
        hToken,
        FALSE,
        &tp,
        0,
        (PTOKEN_PRIVILEGES)NULL,
        (PDWORD)NULL)
    ) return FALSE;

    return GetLastError() != ERROR_NOT_ALL_ASSIGNED;
}