//------------------------------------------------------------------------------
// @file
// EFI NVDIMM Label Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_NVDIMM_LABEL_PROTOCOL
#define _H_EFI_NVDIMM_LABEL_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_NVDIMM_LABEL_PROTOCOL_GUID { 0xD40B6B80, 0x97D5, 0x4282, { 0xBB, 0x1D, 0x22, 0x3A, 0x16, 0x91, 0x80, 0x58 } }

#define EFI_NVDIMM_LABEL_INDEX_SIG_LEN 16
#define EFI_NVDIMM_LABEL_INDEX_ALIGN   256

#define EFI_NVDIMM_LABEL_NAME_LEN      64

// Constants for Flags field
#define EFI_NVDIMM_LABEL_FLAGS_ROLABEL           0x00000001
#define EFI_NVDIMM_LABEL_FLAGS_LOCAL             0x00000002
#define EFI_NVDIMM_LABEL_FLAGS_SPACOOKIE_BOUND   0x00000010

// This reserved flag is utilized on older implementations
// and has been deprecated. DO NOT USE.
#define EFI_NVDIMM_LABEL_FLAGS_RESERVED          0x00000004
#define EFI_NVDIMM_LABEL_FLAGS_UPDATING          0x00000008

//------------------------------------------------------------------------------

typedef struct _EFI_NVDIMM_LABEL_INDEX_BLOCK {
    CHAR8          Sig[EFI_NVDIMM_LABEL_INDEX_SIG_LEN];
    UINT8          Flags[3];
    UINT8          LabelSize;
    UINT32         Seq;
    UINT64         MyOff;
    UINT64         MySize;
    UINT64         OtherOff;
    UINT64         LabelOff;
    UINT32         NSlot;
    UINT16         Major;
    UINT16         Minor;
    UINT64         Checksum;
    UINT8          Free[];
} _EFI_NVDIMM_LABEL_INDEX_BLOCK;

typedef struct _EFI_NVDIMM_LABEL{
    EFI_GUID       Uuid;
    CHAR8          Name[EFI_NVDIMM_LABEL_NAME_LEN];
    UINT32         Flags;
    UINT16         NLabel;
    UINT16         Position;
    UINT64         SetCookie;
    UINT64         LbaSize;
    UINT64         Dpa;
    UINT64         RawSize;
    UINT32         Slot;
    UINT8          Alignment;
    UINT8          Reserved[3];
    EFI_GUID       TypeGuid;
    EFI_GUID       AddressAbstractionGuid;
    UINT64         SPALocationCookie;
    UINT8          Reserved1[80];
    UINT64         Checksum;
} EFI_NVDIMM_LABEL;

typedef struct _EFI_NVDIMM_LABEL_SET_COOKIE_INFO {
    struct _EFI_NVDIMM_LABEL_SET_COOKIE_MAP {
        UINT64     RegionOffset;
        UINT32     SerialNumber;
        UINT16     VendorId;
        UINT16     ManufacturingDate;
        UINT8      ManufacturingLocation;
        UINT8      Reserved[31];
    } Mapping[1];
} EFI_NVDIMM_LABEL_SET_COOKIE_INFO;

//------------------------------------------------------------------------------

struct  _EFI_NVDIMM_LABEL_PROTOCOL;
typedef struct _EFI_NVDIMM_LABEL_PROTOCOL EFI_NVDIMM_LABEL_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_NVDIMM_LABEL_STORAGE_INFORMATION)(IN EFI_NVDIMM_LABEL_PROTOCOL *This, OUT UINT32 *SizeOfLabelStorageArea, OUT UINT32 *MaxTransferLength);
typedef EFI_STATUS (EFIAPI *EFI_NVDIMM_LABEL_STORAGE_READ)(IN CONST EFI_NVDIMM_LABEL_PROTOCOL *This, IN UINT32 Offset, IN UINT32 TransferLength, OUT UINT8 *LabelData);
typedef EFI_STATUS (EFIAPI *EFI_NVDIMM_LABEL_STORAGE_WRITE)(IN CONST EFI_NVDIMM_LABEL_PROTOCOL *This, IN UINT32 Offset, IN UINT32 TransferLength, IN UINT8 *LabelData);

//------------------------------------------------------------------------------

struct _EFI_NVDIMM_LABEL_PROTOCOL {
    EFI_NVDIMM_LABEL_STORAGE_INFORMATION    LabelStorageInformation;
    EFI_NVDIMM_LABEL_STORAGE_READ           LabelStorageRead;
    EFI_NVDIMM_LABEL_STORAGE_WRITE          LabelStorageWrite;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_NVDIMM_LABEL_PROTOCOL
//------------------------------------------------------------------------------
