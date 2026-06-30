//------------------------------------------------------------------------------
// @file
// EFI Compatibility
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_COMPATIBILITY
#define _H_EFI_COMPATIBILITY
//------------------------------------------------------------------------------
#include <legacy/device_producer.h>
#include <legacy/hdd_info.h>
//------------------------------------------------------------------------------

#define EFI_COMPATIBILITY16_TABLE_SIGNATURE      0x24454649

#define EFI_TO_LEGACY_MAJOR_VERSION              0x02
#define EFI_TO_LEGACY_MINOR_VERSION              0x00

#define MAX_IDE_CONTROLLER                       8

//------------------------------------------------------------------------------

typedef enum _EFI_COMPATIBILITY_FUNCTIONS {
    Compatibility16InitializeYourself       = 0,
    Compatibility16UpdateBbs                = 1,
    Compatibility16PrepareToBoot            = 2,
    Compatibility16Boot                     = 3,
    Compatibility16RetrieveLastBootDevice   = 4,
    Compatibility16DispatchOprom            = 5,
    Compatibility16GetTableAddress          = 6,
    Compatibility16SetKeyboardLeds          = 7,
    Compatibility16InstallPciHandler        = 8,
} EFI_COMPATIBILITY_FUNCTIONS;

typedef struct _EFI_COMPATIBILITY16_TABLE {
    UINT32                        Signature;
    UINT8                         TableChecksum;
    UINT8                         TableLength;
    UINT8                         EfiMajorRevision;
    UINT8                         EfiMinorRevision;
    UINT8                         TableMajorRevision;
    UINT8                         TableMinorRevision;
    UINT16                        Reserved;
    UINT16                        Compatibility16CallSegment;
    UINT16                        Compatibility16CallOffset;
    UINT16                        PnPInstallationCheckSegment;
    UINT16                        PnPInstallationCheckOffset;
    UINT32                        EfiSystemTable;
    UINT32                        OemIdStringPointer;
    UINT32                        AcpiRsdPtrPointer;
    UINT16                        OemRevision;
    UINT32                        E820Pointer;
    UINT32                        E820Length;
    UINT32                        IrqRoutingTablePointer;
    UINT32                        IrqRoutingTableLength;
    UINT32                        MpTablePtr;
    UINT32                        MpTableLength;
    UINT16                        OemIntSegment;
    UINT16                        OemIntOffset;
    UINT16                        Oem32Segment;
    UINT16                        Oem32Offset;
    UINT16                        Oem16Segment;
    UINT16                        Oem16Offset;
    UINT16                        TpmSegment;
    UINT16                        TpmOffset;
    UINT32                        IbvPointer;
    UINT32                        PciExpressBase;
    UINT8                         LastPciBus;
} EFI_COMPATIBILITY16_TABLE;

typedef struct _EFI_TO_COMPATIBILITY16_INIT_TABLE {
    UINT32                        BiosLessThan1MB;
    UINT32                        HiPmmMemory;
    UINT32                        HIPmmMemorySizeInBytes;
    UINT16                        ReverseThunkCallSegment;
    UINT16                        ReverseThunkCallOffset;
    UINT32                        NumberE820Entries;
    UINT32                        OsMemorybove1Mb;
    UINT32                        ThunkStart;
    UINT32                        ThunkSizeInBytes;
    UINT32                        LowPmmMemory;
    UINT32                        LowPmmMemorySizeInBytes;
} EFI_TO_COMPATIBILITY16_INIT_TABLE;

typedef struct _EFI_TO_COMPATIBILITY16_BOOT_TABLE {
    UINT16                        MajorVersion;
    UINT16                        MinorVersion;
    UINT32                        AcpiTable; // 4 GB range
    UINT32                        SmbiosTable; // 4 GB range
    UINT32                        SmbiosTableLength;
    // Legacy SIO state
    DEVICE_PRODUCER_DATA_HEADER   SioData;
    UINT16                        DevicePathType;
    UINT16                        PciIrqMask;
    UINT32                        NumberE820Entries;
    // Controller & Drive Identify[2] per controller information
    HDD_INFO                      HddInfo[MAX_IDE_CONTROLLER];
    UINT32                        NumberBbsEntries;
    UINT32                        BbsTable;
    UINT32                        SmmTable;
    UINT32                        OsMemoryAbove1Mb;
    UINT32                        UnconventionalDeviceTable;
} EFI_TO_COMPATIBILITY16_BOOT_TABLE;

//------------------------------------------------------------------------------
#endif // _H_EFI_COMPATIBILITY
//------------------------------------------------------------------------------
