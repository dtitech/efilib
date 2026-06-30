//------------------------------------------------------------------------------
// @file
// EFI PCD Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PCD_PROTOCOL
#define _H_EFI_PCD_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_PCD_PROTOCOL_GUID          { 0x13A3F0F6, 0x264A, 0x3EF0, { 0xF2, 0xE0, 0xDE, 0xC5, 0x12, 0x34, 0x2F, 0x34 } }

//------------------------------------------------------------------------------

struct _EFI_PCD_PROTOCOL;
typedef struct _EFI_PCD_PROTOCOL EFI_PCD_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_PCD_PROTOCOL_CALLBACK)(IN EFI_GUID *Guid OPTIONAL, IN UINTN CallBackToken, IN OUT VOID *TokenData, IN UINTN TokenDataSize);

typedef VOID (EFIAPI *EFI_PCD_PROTOCOL_SET_SKU)(IN UINTN SkuId);
typedef UINT8 (EFIAPI *EFI_PCD_PROTOCOL_GET_8)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef UINT16 (EFIAPI *EFI_PCD_PROTOCOL_GET_16)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef UINT32 (EFIAPI *EFI_PCD_PROTOCOL_GET_32)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef UINT64 (EFIAPI *EFI_PCD_PROTOCOL_GET_64)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef VOID * (EFIAPI *EFI_PCD_PROTOCOL_GET_POINTER)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef BOOLEAN (EFIAPI *EFI_PCD_PROTOCOL_GET_BOOLEAN)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef UINTN (EFIAPI *EFI_PCD_PROTOCOL_GET_SIZE)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_SET_8)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN UINT8 Value);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_SET_16)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN UINT16 Value);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_SET_32)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN UINT32 Value);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_SET_64)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN UINT64 Value);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_SET_POINTER)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN OUT UINTN *SizeOfValue, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_SET_BOOLEAN)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN BOOLEAN Value);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_CALLBACK_ON_SET)(IN CONST EFI_GUID *Guid OPTIONAL, IN UINTN CallBackToken, IN EFI_PCD_PROTOCOL_CALLBACK CallBackFunction);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_CANCEL_CALLBACK)(IN CONST EFI_GUID *Guid OPTIONAL, IN UINTN CallBackToken, IN EFI_PCD_PROTOCOL_CALLBACK CallBackFunction);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_GET_NEXT_TOKEN)(IN CONST EFI_GUID *Guid OPTIONAL, IN UINTN *TokenNumber);
typedef EFI_STATUS (EFIAPI *EFI_PCD_PROTOCOL_GET_NEXT_TOKEN_SPACE)(IN OUT CONST EFI_GUID **Guid);

//------------------------------------------------------------------------------

struct _EFI_PCD_PROTOCOL {
    EFI_PCD_PROTOCOL_SET_SKU                SetSk ;
    EFI_PCD_PROTOCOL_GET_8                  Get8;
    EFI_PCD_PROTOCOL_GET_16                 Get16;
    EFI_PCD_PROTOCOL_GET_32                 Get32;
    EFI_PCD_PROTOCOL_GET_64                 Get64;
    EFI_PCD_PROTOCOL_GET_POINTER            GetPtr;
    EFI_PCD_PROTOCOL_GET_BOOLEAN            GetBool;
    EFI_PCD_PROTOCOL_GET_SIZE               GetSize;
    EFI_PCD_PROTOCOL_SET_8                  Set8;
    EFI_PCD_PROTOCOL_SET_16                 Set16;
    EFI_PCD_PROTOCOL_SET_32                 Set32;
    EFI_PCD_PROTOCOL_SET_64                 Set64;
    EFI_PCD_PROTOCOL_SET_POINTER            SetPtr;
    EFI_PCD_PROTOCOL_SET_BOOLEAN            SetBool;
    EFI_PCD_PROTOCOL_CALLBACK_ON_SET        CallbackOnSet;
    EFI_PCD_PROTOCOL_CANCEL_CALLBACK        CancelCallback;
    EFI_PCD_PROTOCOL_GET_NEXT_TOKEN         GetNextToken;
    EFI_PCD_PROTOCOL_GET_NEXT_TOKEN_SPACE   GetNextTokenSpace;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_PCD_PROTOCOL
//------------------------------------------------------------------------------
