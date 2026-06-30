//------------------------------------------------------------------------------
// @file
// EFI Guided Section Extraction Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_GUIDED_SECTION_EXTRACTION_PROTOCOL
#define _H_EFI_GUIDED_SECTION_EXTRACTION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

struct _EFI_GUIDED_SECTION_EXTRACTION_PROTOCOL;
typedef struct _EFI_GUIDED_SECTION_EXTRACTION_PROTOCOL EFI_GUIDED_SECTION_EXTRACTION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_EXTRACT_GUIDED_SECTION)(IN CONST EFI_GUIDED_SECTION_EXTRACTION_PROTOCOL *This, IN CONST VOID *InputSection, OUT VOID **OutputBuffer, OUT UINTN *OutputSize, OUT UINT32 *AuthenticationStatus);

//------------------------------------------------------------------------------

struct _EFI_GUIDED_SECTION_EXTRACTION_PROTOCOL {
    EFI_EXTRACT_GUIDED_SECTION         ExtractSection;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_GUIDED_SECTION_EXTRACTION_PROTOCOL
//------------------------------------------------------------------------------
