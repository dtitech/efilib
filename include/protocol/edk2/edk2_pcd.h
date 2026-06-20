//------------------------------------------------------------------------------
// @file
// EDK2 PCD Protocol
//
// Different with the EFI_PCD_PROTOCOL defined in PI 1.2 specification, the native
// PCD protocol provide interfaces for dynamic and dynamic-ex type PCD.
// The interfaces in dynamic type PCD do not require the token space guid as parameter,
// but interfaces in dynamic-ex type PCD require token space guid as parameter.
//
// Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_PCD_PROTOCOL
#define _H_EDK2_PCD_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define PCD_PROTOCOL_GUID              { 0x11B34006, 0xD85B, 0x4D0A, { 0xA2, 0x90, 0xD5, 0xA5, 0x71, 0x31, 0x0E, 0xF7 } }

//------------------------------------------------------------------------------

struct _PCD_PROTOCOL;
typedef struct _PCD_PROTOCOL PCD_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *PCD_PROTOCOL_CALLBACK)(IN EFI_GUID *Guid OPTIONAL, IN UINTN CallBackToken, IN VOID *TokenData, IN UINTN TokenDataSize);

typedef VOID (EFIAPI *PCD_PROTOCOL_SET_SKU)(IN UINTN SkuId);
typedef UINT8 (EFIAPI *PCD_PROTOCOL_GET8)(IN UINTN TokenNumber);
typedef UINT16 (EFIAPI *PCD_PROTOCOL_GET16)(IN UINTN TokenNumber);
typedef UINT32 (EFIAPI *PCD_PROTOCOL_GET32)(IN UINTN TokenNumber);
typedef UINT64 (EFIAPI *PCD_PROTOCOL_GET64)(IN UINTN TokenNumber);
typedef VOID * (EFIAPI *PCD_PROTOCOL_GET_POINTER)(IN UINTN TokenNumber);
typedef BOOLEAN (EFIAPI *PCD_PROTOCOL_GET_BOOLEAN)(IN UINTN TokenNumber);
typedef UINTN (EFIAPI *PCD_PROTOCOL_GET_SIZE)(IN UINTN TokenNumber);
typedef UINT8 (EFIAPI *PCD_PROTOCOL_GET_EX_8)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef UINT16 (EFIAPI *PCD_PROTOCOL_GET_EX_16)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef UINT32 (EFIAPI *PCD_PROTOCOL_GET_EX_32)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef UINT64 (EFIAPI *PCD_PROTOCOL_GET_EX_64)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef VOID * (EFIAPI *PCD_PROTOCOL_GET_EX_POINTER)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef BOOLEAN (EFIAPI *PCD_PROTOCOL_GET_EX_BOOLEAN)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef UINTN (EFIAPI *PCD_PROTOCOL_GET_EX_SIZE)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET8)(IN UINTN TokenNumber, IN UINT8 Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET16)(IN UINTN TokenNumber, IN UINT16 Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET32)(IN UINTN TokenNumber, IN UINT32 Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET64)(IN UINTN TokenNumber, IN UINT64 Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET_POINTER)(IN UINTN TokenNumber, IN OUT UINTN *SizeOfValue, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET_BOOLEAN)(IN UINTN TokenNumber, IN BOOLEAN Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET_EX_8)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN UINT8 Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET_EX_16)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN UINT16 Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET_EX_32)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN UINT32 Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET_EX_64)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN UINT64 Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET_EX_POINTER)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN UINTN SizeOfValue, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_SET_EX_BOOLEAN)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, IN BOOLEAN Value);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_CALLBACK_ON_SET)(IN CONST EFI_GUID *Guid OPTIONAL, IN UINTN CallBackToken, IN PCD_PROTOCOL_CALLBACK CallBackFunction);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_CANCEL_CALLBACK)(IN CONST EFI_GUID *Guid OPTIONAL, IN UINTN CallBackToken, IN PCD_PROTOCOL_CALLBACK CallBackFunction);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_GET_NEXT_TOKEN)(IN CONST EFI_GUID *Guid OPTIONAL, IN OUT UINTN *TokenNumber);
typedef EFI_STATUS (EFIAPI *PCD_PROTOCOL_GET_NEXT_TOKENSPACE)(IN OUT CONST EFI_GUID **Guid);

//------------------------------------------------------------------------------

struct _PCD_PROTOCOL {
    PCD_PROTOCOL_SET_SKU               SetSku;
    PCD_PROTOCOL_GET8                  Get8;
    PCD_PROTOCOL_GET16                 Get16;
    PCD_PROTOCOL_GET32                 Get32;
    PCD_PROTOCOL_GET64                 Get64;
    PCD_PROTOCOL_GET_POINTER           GetPtr;
    PCD_PROTOCOL_GET_BOOLEAN           GetBool;
    PCD_PROTOCOL_GET_SIZE              GetSize;
    PCD_PROTOCOL_GET_EX_8              Get8Ex;
    PCD_PROTOCOL_GET_EX_16             Get16Ex;
    PCD_PROTOCOL_GET_EX_32             Get32Ex;
    PCD_PROTOCOL_GET_EX_64             Get64Ex;
    PCD_PROTOCOL_GET_EX_POINTER        GetPtrEx;
    PCD_PROTOCOL_GET_EX_BOOLEAN        GetBoolEx;
    PCD_PROTOCOL_GET_EX_SIZE           GetSizeEx;
    PCD_PROTOCOL_SET8                  Set8;
    PCD_PROTOCOL_SET16                 Set16;
    PCD_PROTOCOL_SET32                 Set32;
    PCD_PROTOCOL_SET64                 Set64;
    PCD_PROTOCOL_SET_POINTER           SetPtr;
    PCD_PROTOCOL_SET_BOOLEAN           SetBool;
    PCD_PROTOCOL_SET_EX_8              Set8Ex;
    PCD_PROTOCOL_SET_EX_16             Set16Ex;
    PCD_PROTOCOL_SET_EX_32             Set32Ex;
    PCD_PROTOCOL_SET_EX_64             Set64Ex;
    PCD_PROTOCOL_SET_EX_POINTER        SetPtrEx;
    PCD_PROTOCOL_SET_EX_BOOLEAN        SetBoolEx;
    PCD_PROTOCOL_CALLBACK_ON_SET       CallBackOnSet;
    PCD_PROTOCOL_CANCEL_CALLBACK       CancelCallBackOnSet;
    PCD_PROTOCOL_GET_NEXT_TOKEN        GetNextToken;
    PCD_PROTOCOL_GET_NEXT_TOKENSPACE   GetNextTokenSpace;
};

//------------------------------------------------------------------------------
#endif // _H_EDK2_PCD_PROTOCOL
//------------------------------------------------------------------------------
