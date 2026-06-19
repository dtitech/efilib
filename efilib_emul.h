//------------------------------------------------------------------------------
// @file
// EFILIB - Emulation Core
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_EMUL
#define _H_EFILIB_EMUL
//------------------------------------------------------------------------------
#include <efi.h>
//------------------------------------------------------------------------------
#ifdef __EMULATE
//------------------------------------------------------------------------------

#ifdef _WIN32
#define LIBEXPORT __declspec(dllexport)
#elif defined(__GNUC__)
#define LIBEXPORT __attribute__ ((visibility ("default")))
#else
#define LIBEXPORT
#endif

#ifdef _WIN32
#define LIBIMPORT __declspec(dllimport)
#else
#define LIBIMPORT
#endif

//------------------------------------------------------------------------------

#define _D_EFI_APPLICATION             0x0A
#define _D_EFI_BOOT_SERVICE_DRIVER     0x0B
#define _D_EFI_BOOT_RUNTIME_DRIVER     0x0C

//------------------------------------------------------------------------------

extern UINT32      eSubsystem;

LIBEXPORT EFI_STATUS EFIAPI EfiMain(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable);

//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
#endif // _H_EFILIB_EMUL
//------------------------------------------------------------------------------
