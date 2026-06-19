//------------------------------------------------------------------------------
// @file
// EFILIB - Helpefor for Formating EFI specific items
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_FMT_EFI
#define _H_EFILIB_FMT_EFI
//------------------------------------------------------------------------------
#include <efi_platform.h>
#include <efilib_fmt_def.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_EFI_GuidA(CHAR8 *Out, UINTN Count, const EFI_GUID * In, BOOLEAN Upper);
UINTN EFIAPI _F_FMT_EFI_GuidW(CHAR16 *Out, UINTN Count, const EFI_GUID * In, BOOLEAN Upper);

UINTN EFIAPI _F_FMT_EFI_TimeA(CHAR8 *Out, UINTN Count, const EFI_TIME * In);
UINTN EFIAPI _F_FMT_EFI_TimeW(CHAR16 *Out, UINTN Count, const EFI_TIME * In);

UINTN EFIAPI _F_FMT_EFI_StatusTA(CHAR8 *Out, UINTN Count, const EFI_STATUS In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_EFI_StatusTW(CHAR16 *Out, UINTN Count, const EFI_STATUS In, _S_FMT_Str *Fmt);

UINTN EFIAPI _F_FMT_EFI_StatusHA(CHAR8 *Out, UINTN Count, const EFI_STATUS In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_EFI_StatusHW(CHAR16 *Out, UINTN Count, const EFI_STATUS In, _S_FMT_Str *Fmt);

UINTN EFIAPI _F_FMT_EFI_DevicePathU(CHAR8 *Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * In);
UINTN EFIAPI _F_FMT_EFI_DevicePathW(CHAR16 *Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * In);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_FMT_SPEC
//------------------------------------------------------------------------------
