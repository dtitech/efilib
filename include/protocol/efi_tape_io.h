//------------------------------------------------------------------------------
// @file
// EFI Tape IO Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_TAPE_IO_PROTOCOL
#define _H_EFI_TAPE_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_TAPE_IO_PROTOCOL_GUID      { 0x1E93E633, 0xD65A, 0x459E, { 0xAB, 0x84, 0x93, 0xD9, 0xEC, 0x26, 0x6D, 0x18 } }

//------------------------------------------------------------------------------

typedef struct _EFI_TAPE_HEADER {
    UINT64         Signature;
    UINT32         Revision;
    UINT32         BootDescSize;
    UINT32         BootDescCRC;
    EFI_GUID       TapeGUID;
    EFI_GUID       TapeType;
    EFI_GUID       TapeUnique;
    UINT32         BLLocation;
    UINT32         BLBlocksize;
    UINT32         BLFilesize;
    CHAR8          OSVersion[40];
    CHAR8          AppVersion[40];
    CHAR8          CreationDate[10];
    CHAR8          CreationTime[10];
    CHAR8          SystemName[256];    // UTF-8
    CHAR8          TapeTitle[120];     // UTF-8
    CHAR8          pad[468];           // pad to 1024
} EFI_TAPE_HEADER;

//------------------------------------------------------------------------------

struct _EFI_TAPE_IO_PROTOCOL;
typedef struct _EFI_TAPE_IO_PROTOCOL EFI_TAPE_IO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_TAPE_READ)(IN EFI_TAPE_IO_PROTOCOL *This, IN OUT UINTN *BufferSize, OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_TAPE_WRITE)(IN EFI_TAPE_IO_PROTOCOL *This, IN UINTN *BufferSize, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_TAPE_REWIND)(IN EFI_TAPE_IO_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_TAPE_SPACE)(IN EFI_TAPE_IO_PROTOCOL *This, IN INTN Direction, IN UINTN Type);
typedef EFI_STATUS (EFIAPI *EFI_TAPE_WRITEFM)(IN EFI_TAPE_IO_PROTOCOL *This, IN UINTN Count);
typedef EFI_STATUS (EFIAPI *EFI_TAPE_RESET)(IN EFI_TAPE_IO_PROTOCOL *This, IN BOOLEAN ExtendedVerification);

//------------------------------------------------------------------------------

struct _EFI_TAPE_IO_PROTOCOL {
    EFI_TAPE_READ        TapeRead;
    EFI_TAPE_WRITE       TapeWrite;
    EFI_TAPE_REWIND      TapeRewind;
    EFI_TAPE_SPACE       TapeSpace;
    EFI_TAPE_WRITEFM     TapeWriteFM;
    EFI_TAPE_RESET       TapeReset;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_TAPE_IO_PROTOCOL
//------------------------------------------------------------------------------
