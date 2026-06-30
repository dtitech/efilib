//------------------------------------------------------------------------------
// @file
// EFI Security 2 Arch Protocol
// ADDED: PI 1.3
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SECURITY2_ARCH_PROTOCOL
#define _H_EFI_SECURITY2_ARCH_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_security_arch.h>
//------------------------------------------------------------------------------

#define EFI_SECURITY2_ARCH_PROTOCOL_GUID    { 0x94AB2F58, 0x1438, 0x4EF1, { 0x91, 0x52, 0x18, 0x94, 0x1A, 0x3A, 0x0E, 0x68 } }

//------------------------------------------------------------------------------

struct _EFI_SECURITY2_ARCH_PROTOCOL;
typedef struct _EFI_SECURITY2_ARCH_PROTOCOL EFI_SECURITY2_ARCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SECURITY2_FILE_AUTHENTICATION)(IN CONST EFI_SECURITY2_ARCH_PROTOCOL *This, IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePat, IN VOID *FileBuffer, IN UINTN FileSize, IN BOOLEAN BootPolicy);

//------------------------------------------------------------------------------

struct _EFI_SECURITY2_ARCH_PROTOCOL {
    EFI_SECURITY2_FILE_AUTHENTICATION            FileAuthentication;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SECURITY2_ARCH_PROTOCOL
//------------------------------------------------------------------------------
