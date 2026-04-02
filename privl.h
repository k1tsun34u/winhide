#pragma once
#ifndef PRIVL_H
#define PRIVL_H

#include <Windows.h>
#pragma comment(lib, "advapi32.lib")

BOOL privl_set(
    HANDLE hToken,
    LPCTSTR lpszPrivilege,
    BOOL bEnablePrivilege
);

#endif