//------------------------------------------------------------------------------
// @file
// EFI Security Arch Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SECURITY_ARCH_PROTOCOL
#define _H_EFI_SECURITY_ARCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_SECURITY_ARCH_PROTOCOL_GUID     { 0xA46423E3, 0x4617, 0x49F1, { 0xB9, 0xFF, 0xD1, 0xBF, 0xA9, 0x11, 0x58, 0x39 } }
#define EFI_SECURITY2_ARCH_PROTOCOL_GUID    { 0x94AB2F58, 0x1438, 0x4EF1, { 0x91, 0x52, 0x18, 0x94, 0x1A, 0x3A, 0x0E, 0x68 } }

#define EFI_SECURITY_POLICY_PROTOCOL_GUID   { 0x78E4D245, 0xCD4D, 0x4A05, { 0xA2, 0xBA, 0x47, 0x43, 0xE8, 0x6C, 0xFC, 0xAB } }

//------------------------------------------------------------------------------

struct _EFI_SECURITY_ARCH_PROTOCOL;
struct _EFI_SECURITY2_ARCH_PROTOCOL;
typedef struct _EFI_SECURITY_ARCH_PROTOCOL EFI_SECURITY_ARCH_PROTOCOL;
typedef struct _EFI_SECURITY2_ARCH_PROTOCOL EFI_SECURITY2_ARCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SECURITY_FILE_AUTHENTICATION_STATE)(IN CONST EFI_SECURITY_ARCH_PROTOCOL *This, IN UINT32 AuthenticationStatus, IN CONST EFI_DEVICE_PATH_PROTOCOL *File);
typedef EFI_STATUS (EFIAPI *EFI_SECURITY2_FILE_AUTHENTICATION)(IN CONST EFI_SECURITY2_ARCH_PROTOCOL *This, IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePat, IN VOID *FileBuffer, IN UINTN FileSize, IN BOOLEAN BootPolicy);

//------------------------------------------------------------------------------

struct _EFI_SECURITY_ARCH_PROTOCOL {
    EFI_SECURITY_FILE_AUTHENTICATION_STATE       FileAuthenticationState;
};

struct _EFI_SECURITY2_ARCH_PROTOCOL {
    EFI_SECURITY2_FILE_AUTHENTICATION            FileAuthentication;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SECURITY_ARCH_PROTOCOL
//------------------------------------------------------------------------------
