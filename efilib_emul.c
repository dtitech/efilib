//------------------------------------------------------------------------------
// @file
// EFILIB - Emulation Core
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifdef __EMULATE
//------------------------------------------------------------------------------
#ifdef _WIN32
#include <windows.h>
#undef BOOLEAN
#endif
//------------------------------------------------------------------------------
#include "efilib_emul.h"
//------------------------------------------------------------------------------

typedef struct _S_EMUL_ImageInfo
{
    UINT32                        s_Size;
    UINT32                        s_Version;
    UINT32                        s_Subsystem;
} _T_EMUL_ImageInfo;

//------------------------------------------------------------------------------

#ifdef __EMULATE_AS
UINT32             eSubSystem = __EMULATE_AS;
#else
UINT32             eSubsystem = _D_EFI_APPLICATION;
#endif

//------------------------------------------------------------------------------

LIBEXPORT EFI_STATUS EFIAPI EfiEmulInfo(_T_EMUL_ImageInfo * ImageInfo);

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI EfiEmulInfo(_T_EMUL_ImageInfo * ImageInfo)
{
    if (!ImageInfo)
        return EFI_INVALID_PARAMETER;

    if (ImageInfo->s_Size < sizeof(_T_EMUL_ImageInfo))
        return EFI_BUFFER_TOO_SMALL;

    ImageInfo->s_Size = sizeof(_T_EMUL_ImageInfo);
    ImageInfo->s_Version = 0;
    ImageInfo->s_Subsystem = eSubsystem;

    return EFI_SUCCESS;
}

#ifdef _WIN32
BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
  {
    switch (fdwReason)
      {
        case DLL_PROCESS_ATTACH:
          break;
        case DLL_THREAD_ATTACH:
          break;
        case DLL_THREAD_DETACH:
          break;
        case DLL_PROCESS_DETACH:
          break;
      }

    return TRUE;
  }
#endif

//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
