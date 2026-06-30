//------------------------------------------------------------------------------
// @file
// EFI Legacy BIOS Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_LEGACY_BIOS_PROTOCOL
#define _H_EFI_LEGACY_BIOS_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
#include <legacy/bbs_table.h>
#include <legacy/hdd_info.h>
#include <legacy/ud_table.h>
//------------------------------------------------------------------------------

#define EFI_LEGACY_BIOS_PROTOCOL_GUID  { 0xDB9A1E3D, 0x45CB, 0x4ABB, { 0x85, 0x3B, 0xE5, 0x38, 0x7F, 0xDB, 0x2E, 0x2D } }

#define BBS_DEVICE_PATH      0x05
#define BBS_BBS_DP           0x01

//------------------------------------------------------------------------------

typedef struct _EFI_EFLAGS_REG {
    UINT32                   CF:1;
    UINT32                   Reserved1:1;
    UINT32                   PF:1;
    UINT32                   Reserved2:1;
    UINT32                   AF:1;
    UINT32                   Reserved3:1;
    UINT32                   ZF:1;
    UINT32                   SF:1;
    UINT32                   TF:1;
    UINT32                   IF:1;
    UINT32                   DF:1;
    UINT32                   OF:1;
    UINT32                   IOPL:2;
    UINT32                   NT:1;
    UINT32                   Reserved4:2;
    UINT32                   VM:1;
    UINT32                   Reserved5:14;
} EFI_EFLAGS_REG;

typedef struct _EFI_FLAGS_REG {
    UINT16                   CF:1;
    UINT16                   Reserved1:1;
    UINT16                   PF:1;
    UINT16                   Reserved2:1;
    UINT16                   AF:1;
    UINT16                   Reserved3:1;
    UINT16                   ZF:1;
    UINT16                   SF:1;
    UINT16                   TF:1;
    UINT16                   IF:1;
    UINT16                   DF:1;
    UINT16                   OF:1;
    UINT16                   IOPL:2;
    UINT16                   NT:1;
    UINT16                   Reserved4:1;
} EFI_FLAGS_REG;

typedef struct _EFI_DWORD_REGS {
    UINT32                   EAX;
    UINT32                   EBX;
    UINT32                   ECX;
    UINT32                   EDX;
    UINT32                   ESI;
    UINT32                   EDI;
    EFI_EFLAGS_REG           EFlags;
    UINT16                   ES;
    UINT16                   CS;
    UINT16                   SS;
    UINT16                   DS;
    UINT16                   FS;
    UINT16                   GS;
    UINT32                   EBP;
    UINT32                   ESP;
} EFI_DWORD_REGS;

typedef struct _EFI_WORD_REGS {
    UINT16                   AX;
    UINT16                   ReservedAX;
    UINT16                   BX;
    UINT16                   ReservedBX;
    UINT16                   CX;
    UINT16                   ReservedCX;
    UINT16                   DX;
    UINT16                   ReservedDX;
    UINT16                   SI;
    UINT16                   ReservedSI;
    UINT16                   DI;
    UINT16                   ReservedDI;
    EFI_FLAGS_REG            Flags;
    UINT16                   ReservedFlags;
    UINT16                   ES;
    UINT16                   CS;
    UINT16                   SS;
    UINT16                   DS;
    UINT16                   FS;
    UINT16                   GS;
    UINT16                   BP;
    UINT16                   ReservedBP;
    UINT16                   SP;
    UINT16                   ReservedSP;
} EFI_WORD_REGS;

typedef struct _EFI_BYTE_REGS {
    UINT8                    AL, AH;
    UINT16                   ReservedAX;
    UINT8                    BL, BH;
    UINT16                   ReservedBX;
    UINT8                    CL, CH;
    UINT16                   ReservedCX;
    UINT8                    DL, DH;
    UINT16                   ReservedDX;
} EFI_BYTE_REGS;

typedef union _EFI_IA32_REGISTER_SET {
    EFI_DWORD_REGS           E;
    EFI_WORD_REGS            X;
    EFI_BYTE_REGS            H;
} EFI_IA32_REGISTER_SET;

typedef struct _BBS_BBS_DEVICE_PATH {
    EFI_DEVICE_PATH_PROTOCOL Header;
    UINT16                   DeviceType;
    UINT16                   StatusFlag;
    CHAR8                    String[];
} BBS_BBS_DEVICE_PATH;

struct _EFI_LEGACY_BIOS_PROTOCOL;
typedef struct _EFI_LEGACY_BIOS_PROTOCOL EFI_LEGACY_BIOS_PROTOCOL;

//------------------------------------------------------------------------------

typedef BOOLEAN (EFIAPI *EFI_LEGACY_BIOS_INT86)(IN EFI_LEGACY_BIOS_PROTOCOL *This, IN UINT8 BiosInt, IN OUT EFI_IA32_REGISTER_SET *Regs);
typedef BOOLEAN (EFIAPI *EFI_LEGACY_BIOS_FARCALL86)(IN EFI_LEGACY_BIOS_PROTOCOL *This, IN UINT16 Segment, IN UINT16 Offset, IN EFI_IA32_REGISTER_SET *Regs, IN VOID *Stack, IN UINTN StackSize);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_CHECK_ROM)(IN EFI_LEGACY_BIOS_PROTOCOL *This, IN EFI_HANDLE PciHandle, OUT VOID **RomImage OPTIONAL, OUT UINTN *RomSize OPTIONAL, OUT UINTN *Flags);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_INSTALL_ROM)(IN EFI_LEGACY_BIOS_PROTOCOL *This, IN EFI_HANDLE PciHandle, IN VOID **RomImage, OUT UINTN *Flags, OUT UINT8 *DiskStart OPTIONAL, OUT UINT8 *DiskEnd OPTIONAL, OUT VOID **RomShadowAddress OPTIONAL, OUT UINT32 *ShadowedRomSize OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_BOOT)(IN EFI_LEGACY_BIOS_PROTOCOL *This, IN BBS_BBS_DEVICE_PATH *BootOption, IN UINT32 LoadOptionsSize, IN VOID *LoadOptions);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_UPDATE_KEYBOARD_LED_STATUS)(IN EFI_LEGACY_BIOS_PROTOCOL *This, IN UINT8 Leds);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_GET_BBS_INFO)(IN EFI_LEGACY_BIOS_PROTOCOL *This, OUT UINT16 *HddCount, OUT HDD_INFO **HddInfo, OUT UINT16 *BbsCount, IN OUT BBS_TABLE **BbsTable);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_SHADOW_ALL_LEGACY_OPROMS)(IN EFI_LEGACY_BIOS_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_PREPARE_TO_BOOT_EFI)(IN EFI_LEGACY_BIOS_PROTOCOL *This, OUT UINT16 *BbsCount, OUT BBS_TABLE **BbsTable);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_GET_LEGACY_REGION)(IN EFI_LEGACY_BIOS_PROTOCOL *This, IN UINTN LegacyMemorySize, IN UINTN Region, IN UINTN Alignment, OUT VOID **LegacyMemoryAddress);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_COPY_LEGACY_REGION)(IN EFI_LEGACY_BIOS_PROTOCOL *This, IN UINTN LegacyMemorySize, IN VOID *LegacyMemoryAddress, IN VOID *LegacyMemorySourceAddress);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_BOOT_UNCONVENTIONAL_DEVICE)(IN EFI_LEGACY_BIOS_PROTOCOL *This, IN UDC_ATTRIBUTES Attributes, IN UINTN BbsEntry, IN VOID *BeerData, IN VOID *ServiceAreaData);

//------------------------------------------------------------------------------

struct _EFI_LEGACY_BIOS_PROTOCOL {
    EFI_LEGACY_BIOS_INT86                        Int86;
    EFI_LEGACY_BIOS_FARCALL86                    FarCall86;
    EFI_LEGACY_BIOS_CHECK_ROM                    CheckPciRom;
    EFI_LEGACY_BIOS_INSTALL_ROM                  InstallPciRom;
    EFI_LEGACY_BIOS_BOOT                         LegacyBoot;
    EFI_LEGACY_BIOS_UPDATE_KEYBOARD_LED_STATUS   UpdateKeyboardLedStatus;
    EFI_LEGACY_BIOS_GET_BBS_INFO                 GetBbsInfo;
    EFI_LEGACY_BIOS_SHADOW_ALL_LEGACY_OPROMS     ShadowAllLegacyOproms;
    EFI_LEGACY_BIOS_PREPARE_TO_BOOT_EFI          PrepareToBootEFI;
    EFI_LEGACY_BIOS_GET_LEGACY_REGION            GetLegacyRegion;
    EFI_LEGACY_BIOS_COPY_LEGACY_REGION           CopyLegacyRegion;
    EFI_LEGACY_BIOS_BOOT_UNCONVENTIONAL_DEVICE   BootUnconventionalDevice;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_LEGACY_BIOS_PROTOCOL
//------------------------------------------------------------------------------
