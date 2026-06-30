//------------------------------------------------------------------------------
// @file
// EFI Storage Security Command Protocol
// ADDED: UEFI 2.3.1
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_STORAGE_SECURITY_COMMAND_PROTOCOL
#define _H_EFI_STORAGE_SECURITY_COMMAND_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_STORAGE_SECURITY_COMMAND_PROTOCOL_GUID    { 0xc88B0B6D, 0x0DFC, 0x49A7, {0x9C, 0xB4, 0x49, 0x07, 0x4B, 0x4C, 0x3A, 0x78 } }

//------------------------------------------------------------------------------

struct _EFI_STORAGE_SECURITY_COMMAND_PROTOCOL;
typedef struct _EFI_STORAGE_SECURITY_COMMAND_PROTOCOL EFI_STORAGE_SECURITY_COMMAND_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_STORAGE_SECURITY_RECEIVE_DATA)(IN EFI_STORAGE_SECURITY_COMMAND_PROTOCOL *This, IN UINT32 MediaId, IN UINT64 Timeout, IN UINT8 SecurityProtocol, IN UINT16 SecurityProtocolSpecificData, IN UINTN PayloadBufferSize, OUT VOID *PayloadBuffer, OUT UINTN *PayloadTransferSize);
typedef EFI_STATUS (EFIAPI *EFI_STORAGE_SECURITY_SEND_DATA)(IN EFI_STORAGE_SECURITY_COMMAND_PROTOCOL *This, IN UINT32 MediaId, IN UINT64 Timeout, IN UINT8 SecurityProtocolId, IN UINT16 SecurityProtocolSpecificData, IN UINTN PayloadBufferSize, IN VOID *PayloadBuffer);

//------------------------------------------------------------------------------

typedef struct _EFI_STORAGE_SECURITY_COMMAND_PROTOCOL {
    EFI_STORAGE_SECURITY_RECEIVE_DATA       ReceiveData;
    EFI_STORAGE_SECURITY_SEND_DATA          SendData;
} EFI_STORAGE_SECURITY_COMMAND_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_STORAGE_SECURITY_COMMAND_PROTOCOL
//------------------------------------------------------------------------------
