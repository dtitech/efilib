//------------------------------------------------------------------------------
// @file
// EDK2 Variable Check Protocol
//
// Copyright (c) 2015, Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_VAR_CHECK_PROTOCOL
#define _H_EDK2_VAR_CHECK_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_runtime_services.h>
//------------------------------------------------------------------------------

#define EDKII_VAR_CHECK_PROTOCOL_GUID  { 0xAF23B340, 0x97B4, 0x4685, { 0x8D, 0x4F, 0xA3, 0xF2, 0x81, 0x69, 0xB2, 0x1D } }

#define VAR_CHECK_VARIABLE_PROPERTY_REVISION     0x0001

#define VAR_CHECK_VARIABLE_PROPERTY_READ_ONLY    BIT0

//------------------------------------------------------------------------------

typedef EFI_SET_VARIABLE VAR_CHECK_SET_VARIABLE_CHECK_HANDLER;

typedef struct _VAR_CHECK_VARIABLE_PROPERTY {
    UINT16                        Revision;
    UINT16                        Property;
    UINT32                        Attributes;
    UINTN                         MinSize;
    UINTN                         MaxSize;
} VAR_CHECK_VARIABLE_PROPERTY;

typedef struct _VARIABLE_ENTRY_PROPERTY {
    EFI_GUID                     *Guid;
    CHAR16                       *Name;
    VAR_CHECK_VARIABLE_PROPERTY   VariableProperty;
} VARIABLE_ENTRY_PROPERTY;

struct _EDKII_VAR_CHECK_PROTOCOL;
typedef struct _EDKII_VAR_CHECK_PROTOCOL EDKII_VAR_CHECK_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EDKII_VAR_CHECK_REGISTER_SET_VARIABLE_CHECK_HANDLER)(IN VAR_CHECK_SET_VARIABLE_CHECK_HANDLER Handler);
typedef EFI_STATUS (EFIAPI *EDKII_VAR_CHECK_VARIABLE_PROPERTY_SET)(IN CHAR16 *Name, IN EFI_GUID *Guid, IN VAR_CHECK_VARIABLE_PROPERTY *VariableProperty);
typedef EFI_STATUS (EFIAPI *EDKII_VAR_CHECK_VARIABLE_PROPERTY_GET)(IN CHAR16 *Name,IN EFI_GUID *Guid, OUT VAR_CHECK_VARIABLE_PROPERTY *VariableProperty);

//------------------------------------------------------------------------------

struct _EDKII_VAR_CHECK_PROTOCOL {
    EDKII_VAR_CHECK_REGISTER_SET_VARIABLE_CHECK_HANDLER    RegisterSetVariableCheckHandler;
    EDKII_VAR_CHECK_VARIABLE_PROPERTY_SET                  VariablePropertySet;
    EDKII_VAR_CHECK_VARIABLE_PROPERTY_GET                  VariablePropertyGet;
};

//------------------------------------------------------------------------------
#endif // _H_EDK2_VAR_CHECK_PROTOCOL
//------------------------------------------------------------------------------
