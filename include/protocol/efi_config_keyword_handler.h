//------------------------------------------------------------------------------
// @file
// EFI Config Keyword Handler Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL
#define _H_EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL_GUID { 0x0A8BADD5, 0x03B8, 0x4D19, { 0xB1, 0x28, 0x7B, 0x8F, 0x0E, 0xDA, 0xA5, 0x96 } }

// Progress Errors
#define KEYWORD_HANDLER_NO_ERROR                      0x00000000
#define KEYWORD_HANDLER_NAMESPACE_ID_NOT_FOUND        0x00000001
#define KEYWORD_HANDLER_MALFORMED_STRING              0x00000002
#define KEYWORD_HANDLER_KEYWORD_NOT_FOUND             0x00000004
#define KEYWORD_HANDLER_INCOMPATIBLE_VALUE_DETECTED   0x00000008
#define KEYWORD_HANDLER_ACCESS_NOT_PERMITTED          0x00000010
#define KEYWORD_HANDLER_UNDEFINED_PROCESSING_ERROR    0x80000000

//------------------------------------------------------------------------------

struct _EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL;
typedef struct _EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_CONFIG_KEYWORD_HANDLER_SET_DATA)(IN EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL *This, IN CONST EFI_STRING KeywordString, OUT EFI_STRING *Progress, OUT UINT32 *ProgressErr);
typedef EFI_STATUS (EFIAPI *EFI_CONFIG_KEYWORD_HANDLER_GET_DATA)(IN EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL *This, IN CONST EFI_STRING NameSpaceId OPTIONAL, IN CONST EFI_STRING KeywordString OPTIONAL, OUT EFI_STRING *Progress, OUT UINT32 *ProgressErr, OUT EFI_STRING *Results);

//------------------------------------------------------------------------------

struct _EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL {
    EFI_CONFIG_KEYWORD_HANDLER_SET_DATA     SetData;
    EFI_CONFIG_KEYWORD_HANDLER_GET_DATA     GetData;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_CONFIG_KEYWORD_HANDLER_PROTOCOL
//------------------------------------------------------------------------------
