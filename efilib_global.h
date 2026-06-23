//------------------------------------------------------------------------------
// @file
// EFILIB - Global functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_GLOBAL
#define _H_EFILIB_GLOBAL
//------------------------------------------------------------------------------
#include <efi.h>
//------------------------------------------------------------------------------

#ifndef _CONSOLE
#define _M_DefaultAllocType		AllocateAnyPages
#else
#define _M_DefaultAllocType		EfiBootServicesData
#endif

#define ASSERT(expression) if (!(expression)) _F_Exit(EFI_COMPROMISED_DATA)

typedef void * (EFIAPI *_T_MemAlloc)(UINTN Size);

extern EFI_HANDLE               	     gIH;
extern EFI_SYSTEM_TABLE			       * gST;
extern EFI_BOOT_SERVICES		       * gBS;
extern EFI_RUNTIME_SERVICES		       * gRT;

// Compare GUIDs for sorting purposes, output like strcmp
int EFIAPI _F_CmpGUID(const EFI_GUID *GUID1, const EFI_GUID *GUID2);

// Check if GUIDs are equal
static BOOLEAN EFIAPI _F_IsEqualGUID(const EFI_GUID *GUID1, const EFI_GUID *GUID2)
{
    #ifdef MACHINE_64
    if ((((UINT64 *)GUID1)[0] == ((UINT64 *)GUID2)[0]) &&
	    (((UINT64 *)GUID1)[1] == ((UINT64 *)GUID2)[1]))
	    return TRUE;
    #else
    if ((((UINT32 *)GUID1)[0] == ((UINT32 *)GUID2)[0]) &&
	    (((UINT32 *)GUID1)[1] == ((UINT32 *)GUID2)[1]) &&
	    (((UINT32 *)GUID1)[2] == ((UINT32 *)GUID2)[2]) &&
	    (((UINT32 *)GUID1)[3] == ((UINT32 *)GUID2)[3]))
        return TRUE;
    #endif

    return FALSE;
}

void EFIAPI _F_GlobalInit(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable);
EFI_STATUS EFIAPI _F_Exit(EFI_STATUS ExitStatus);

VOID * EFIAPI _F_ST_FindConfigTable(EFI_GUID * GUID);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_GLOBAL
//------------------------------------------------------------------------------
