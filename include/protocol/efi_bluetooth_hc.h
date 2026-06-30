//------------------------------------------------------------------------------
// @file
// EFI Bluetooth Host Controller Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_BLUETOOTH_HC_PROTOCOL
#define _H_EFI_BLUETOOTH_HC_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_BLUETOOTH_HC_PROTOCOL_GUID { 0xB3930571, 0xBEBA, 0x4FC5, { 0x92, 0x03, 0x94, 0x27, 0x24, 0x2E, 0x6A, 0x43 } }

//------------------------------------------------------------------------------

struct  _EFI_BLUETOOTH_HC_PROTOCOL;
typedef struct  _EFI_BLUETOOTH_HC_PROTOCOL EFI_BLUETOOTH_HC_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_ASYNC_FUNC_CALLBACK)(IN VOID *Data, IN UINTN DataLength, IN VOID *Context);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_SEND_COMMAND)(IN EFI_BLUETOOTH_HC_PROTOCOL *This, IN OUT UINTN *BufferSize, IN VOID *Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_RECEIVE_EVENT)(IN EFI_BLUETOOTH_HC_PROTOCOL *This, IN OUT UINTN *BufferSize, OUT VOID *Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_ASYNC_RECEIVE_EVENT)(IN EFI_BLUETOOTH_HC_PROTOCOL *This, IN BOOLEAN IsNewTransfer, IN UINTN PollingInterval, IN UINTN DataLength, IN EFI_BLUETOOTH_HC_ASYNC_FUNC_CALLBACK Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_SEND_ACL_DATA)(IN EFI_BLUETOOTH_HC_PROTOCOL *This, IN OUT UINTN *BufferSize, IN VOID *Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_RECEIVE_ACL_DATA)(IN EFI_BLUETOOTH_HC_PROTOCOL *This, IN OUT UINTN *BufferSize, OUT VOID *Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_ASYNC_RECEIVE_ACL_DATA)(IN EFI_BLUETOOTH_HC_PROTOCOL *This, IN BOOLEAN IsNewTransfer, IN UINTN PollingInterval, IN UINTN DataLength, IN EFI_BLUETOOTH_HC_ASYNC_FUNC_CALLBACK Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_SEND_SCO_DATA)(IN EFI_BLUETOOTH_HC_PROTOCOL *This, IN OUT UINTN *BufferSize, IN VOID *Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_RECEIVE_SCO_DATA)(IN EFI_BLUETOOTH_HC_PROTOCOL *This, IN OUT UINTN *BufferSize, OUT VOID *Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_HC_ASYNC_RECEIVE_SCO_DATA)(IN EFI_BLUETOOTH_HC_PROTOCOL *This, IN BOOLEAN IsNewTransfer, IN UINTN PollingInterval, IN UINTN DataLength, IN EFI_BLUETOOTH_HC_ASYNC_FUNC_CALLBACK Callback, IN VOID *Context);

//------------------------------------------------------------------------------

struct  _EFI_BLUETOOTH_HC_PROTOCOL {
    EFI_BLUETOOTH_HC_SEND_COMMAND            SendCommand;
    EFI_BLUETOOTH_HC_RECEIVE_EVENT           ReceiveEvent;
    EFI_BLUETOOTH_HC_ASYNC_RECEIVE_EVENT     AsyncReceiveEvent;
    EFI_BLUETOOTH_HC_SEND_ACL_DATA           SendACLData;
    EFI_BLUETOOTH_HC_RECEIVE_ACL_DATA        ReceiveACLData;
    EFI_BLUETOOTH_HC_ASYNC_RECEIVE_ACL_DATA  AsyncReceiveACLData;
    EFI_BLUETOOTH_HC_SEND_SCO_DATA           SendSCOData;
    EFI_BLUETOOTH_HC_RECEIVE_SCO_DATA        ReceiveSCOData;
    EFI_BLUETOOTH_HC_ASYNC_RECEIVE_SCO_DATA  AsyncReceiveSCOData;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_BLUETOOTH_HC_PROTOCOL
//------------------------------------------------------------------------------
