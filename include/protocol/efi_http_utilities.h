//------------------------------------------------------------------------------
// @file
// EFI HTTP Utilities Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HTTP_UTILITIES_PROTOCOL
#define _H_EFI_HTTP_UTILITIES_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_http.h>
//------------------------------------------------------------------------------

#define EFI_HTTP_UTILITIES_PROTOCOL_GUID    { 0x3E35C163, 0x4074, 0x45DD, { 0x43, 0x1E, 0x23, 0x98, 0x9D, 0xD8, 0x6B, 0x32 } }

//------------------------------------------------------------------------------

struct _EFI_HTTP_UTILITIES_PROTOCOL;
typedef struct _EFI_HTTP_UTILITIES_PROTOCOL EFI_HTTP_UTILITIES_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HTTP_UTILS_BUILD)(IN EFI_HTTP_UTILITIES_PROTOCOL *This, IN UINTN SeedMessageSize, IN VOID *SeedMessage OPTIONAL, IN UINTN DeleteCount, IN CHAR8 *DeleteList[] OPTIONAL, IN UINTN AppendCount, IN EFI_HTTP_HEADER *AppendList[] OPTIONAL, OUT UINTN *NewMessageSize, OUT VOID **NewMessage);
typedef EFI_STATUS (EFIAPI *EFI_HTTP_UTILS_PARSE)(IN EFI_HTTP_PROTOCOL *This, IN CHAR8 *HttpMessage, IN UINTN HttpMessageSize, OUT EFI_HTTP_HEADER **HeaderFields, OUT UINTN *FieldCount);

//------------------------------------------------------------------------------

struct _EFI_HTTP_UTILITIES_PROTOCOL {
    EFI_HTTP_UTILS_BUILD          Build;
    EFI_HTTP_UTILS_PARSE          Parse;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HTTP_UTILITIES_PROTOCOL
//------------------------------------------------------------------------------
