//------------------------------------------------------------------------------
// @file
// EFI REST JSON Structure Protocol
// ADDED: UEFI 2.8
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_REST_JSON_STRUCTURE_PROTOCOL
#define _H_EFI_REST_JSON_STRUCTURE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_REST_JSON_STRUCTURE_PROTOCOL_GUID    { 0xA9A048F6, 0x48A0, 0x4714, {0xB7, 0xDA, 0xA9, 0xAD, 0x87, 0xD4, 0xDA, 0xC9 } }

//------------------------------------------------------------------------------

typedef CHAR8 *EFI_REST_JSON_RESOURCE_TYPE_DATATYPE;

typedef struct _EFI_REST_JSON_RESOURCE_TYPE_NAMESPACE {
    CHAR8                                       *ResourceTypeName;
    CHAR8                                       *MajorVersion;
    CHAR8                                       *MinorVersion;
    CHAR8                                       *ErrataVersion;
} EFI_REST_JSON_RESOURCE_TYPE_NAMESPACE;

typedef struct _EFI_REST_JSON_RESOURCE_TYPE_IDENTIFIER {
    EFI_REST_JSON_RESOURCE_TYPE_NAMESPACE        Namespace;
    EFI_REST_JSON_RESOURCE_TYPE_DATATYPE         Datatype;
} EFI_REST_JSON_RESOURCE_TYPE_IDENTIFIER;

struct _EFI_REST_JSON_STRUCTURE_SUPPORTED;
typedef struct _EFI_REST_JSON_STRUCTURE_SUPPORTED EFI_REST_JSON_STRUCTURE_SUPPORTED;

struct _EFI_REST_JSON_STRUCTURE_SUPPORTED {
    EFI_REST_JSON_STRUCTURE_SUPPORTED           *Next;
    EFI_REST_JSON_RESOURCE_TYPE_IDENTIFIER       JsonResourceType;
};

typedef struct _EFI_REST_JSON_STRUCTURE_HEADER {
    EFI_REST_JSON_RESOURCE_TYPE_IDENTIFIER       JsonRsrcIdentifier;
    // Follow by a pointer points to JSON structure, the content in the
    // JSON structure is implementation-specific according to converter producer.
    VOID                                        *JsonStructurePointer;
} EFI_REST_JSON_STRUCTURE_HEADER;

struct _EFI_REST_JSON_STRUCTURE_PROTOCOL;
typedef struct _EFI_REST_JSON_STRUCTURE_PROTOCOL EFI_REST_JSON_STRUCTURE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_REST_JSON_STRUCTURE_TO_STRUCTURE)(IN EFI_REST_JSON_STRUCTURE_PROTOCOL *This, IN EFI_REST_JSON_RESOURCE_TYPE_IDENTIFIER *JsonRsrcIdentifier OPTIONAL, IN CHAR8 *ResourceJsonText, OUT EFI_REST_JSON_STRUCTURE_HEADER **JsonStructure);
typedef EFI_STATUS (EFIAPI *EFI_REST_JSON_STRUCTURE_TO_JSON)(IN EFI_REST_JSON_STRUCTURE_PROTOCOL *This, IN EFI_REST_JSON_STRUCTURE_HEADER *JsonStructureHeader, OUT CHAR8 **ResourceJsonText);
typedef EFI_STATUS (EFIAPI *EFI_REST_JSON_STRUCTURE_DESTORY_STRUCTURE)(IN EFI_REST_JSON_STRUCTURE_PROTOCOL *This, IN EFI_REST_JSON_STRUCTURE_HEADER *JsonStructureHeader);

typedef EFI_STATUS (EFIAPI *EFI_REST_JSON_STRUCTURE_REGISTER)(IN EFI_REST_JSON_STRUCTURE_PROTOCOL *This, IN EFI_REST_JSON_STRUCTURE_SUPPORTED *JsonStructureSupported, IN EFI_REST_JSON_STRUCTURE_TO_STRUCTURE ToStructure, IN EFI_REST_JSON_STRUCTURE_TO_JSON ToJson, IN EFI_REST_JSON_STRUCTURE_DESTORY_STRUCTURE DestroyStructure);

//------------------------------------------------------------------------------

struct _EFI_REST_JSON_STRUCTURE_PROTOCOL {
    EFI_REST_JSON_STRUCTURE_REGISTER             Register;
    EFI_REST_JSON_STRUCTURE_TO_STRUCTURE         ToStructure;
    EFI_REST_JSON_STRUCTURE_TO_JSON              ToJson;
    EFI_REST_JSON_STRUCTURE_DESTORY_STRUCTURE    DestoryStructure;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_REST_JSON_STRUCTURE_PROTOCOL
//------------------------------------------------------------------------------
