//------------------------------------------------------------------------------
// @file
// EFI Disk IO Protocols
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DISK_IO_PROTOCOL
#define _H_EFI_DISK_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DISK_IO_PROTOCOL_GUID      { 0xCE345171, 0xBA0B, 0x11D2, { 0x8E, 0x4F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }
#define EFI_DISK_IO2_PROTOCOL_GUID     { 0x151C8EAE, 0x7F2C, 0x472C, { 0x9E, 0x54, 0x98, 0x28, 0x19, 0x4F, 0x6A, 0x88 } }

#define EFI_DISK_IO_PROTOCOL_REVISION  0x00010000
#define EFI_DISK_IO2_PROTOCOL_REVISION 0x00020000

//------------------------------------------------------------------------------

typedef struct _EFI_DISK_IO2_TOKEN {
    EFI_EVENT      Event;
    EFI_STATUS     TransactionStatus;
} EFI_DISK_IO2_TOKEN;

struct _EFI_DISK_IO_PROTOCOL;
struct _EFI_DISK_IO2_PROTOCOL;
typedef struct _EFI_DISK_IO_PROTOCOL EFI_DISK_IO_PROTOCOL;
typedef struct _EFI_DISK_IO2_PROTOCOL EFI_DISK_IO2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DISK_READ)(IN EFI_DISK_IO_PROTOCOL *This, IN UINT32 MediaId, IN UINT64 Offset, IN UINTN BufferSize, OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_DISK_WRITE)(IN EFI_DISK_IO_PROTOCOL *This, IN UINT32 MediaId, IN UINT64 Offset, IN UINTN BufferSize, IN VOID *Buffer);

typedef EFI_STATUS (EFIAPI *EFI_DISK_CANCEL_EX)(IN EFI_DISK_IO2_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_DISK_READ_EX)(IN EFI_DISK_IO2_PROTOCOL *This, IN UINT32 MediaId, IN UINT64 Offset, IN OUT EFI_DISK_IO2_TOKEN *Token, IN UINTN BufferSize, OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_DISK_WRITE_EX)(IN EFI_DISK_IO2_PROTOCOL *This, IN UINT32 MediaId, IN UINT64 Offset, IN OUT EFI_DISK_IO2_TOKEN *Token, IN UINTN BufferSize, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_DISK_FLUSH_EX)(IN EFI_DISK_IO2_PROTOCOL *This, IN OUT EFI_DISK_IO2_TOKEN *Token);

//------------------------------------------------------------------------------

struct _EFI_DISK_IO_PROTOCOL {
    UINT64                   Revision;
    EFI_DISK_READ            ReadDisk;
    EFI_DISK_WRITE           WriteDisk;
};

struct _EFI_DISK_IO2_PROTOCOL {
    UINT64                   Revision;
    EFI_DISK_CANCEL_EX       Cancel;
    EFI_DISK_READ_EX         ReadDiskEx;
    EFI_DISK_WRITE_EX        WriteDiskEx;
    EFI_DISK_FLUSH_EX        FlushDiskEx;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DISK_IO_PROTOCOL
//------------------------------------------------------------------------------
