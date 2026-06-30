//------------------------------------------------------------------------------
// @file
// EFI Legacy 8259 Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_LEGACY_8259_PROTOCOL
#define _H_EFI_LEGACY_8259_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_LEGACY_8259_PROTOCOL_GUID       { 0x38321DBA, 0x4FE0, 0x4E17, { 0x8A, 0xEC, 0x41, 0x30, 0x55, 0xEA, 0xED, 0xC1 } }

//------------------------------------------------------------------------------

typedef enum _EFI_8259_MODE {
    Efi8259LegacyMode,
    Efi8259ProtectedMode,
    Efi8259MaxMode
} EFI_8259_MODE;

typedef enum _EFI_8259_IRQ {
    Efi8259Irq0,
    Efi8259Irq1,
    Efi8259Irq2,
    Efi8259Irq3,
    Efi8259Irq4,
    Efi8259Irq5,
    Efi8259Irq6,
    Efi8259Irq7,
    Efi8259Irq8,
    Efi8259Irq9,
    Efi8259Irq10,
    Efi8259Irq11,
    Efi8259Irq12,
    Efi8259Irq13,
    Efi8259Irq14,
    Efi8259Irq15,
    Efi8259IrqMax
} EFI_8259_IRQ;

struct _EFI_LEGACY_8259_PROTOCOL;
typedef struct _EFI_LEGACY_8259_PROTOCOL EFI_LEGACY_8259_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_LEGACY_8259_SET_VECTOR_BASE)(IN EFI_LEGACY_8259_PROTOCOL *This, IN UINT8 MasterBase, IN UINT8 SlaveBase);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_8259_GET_MASK)(IN EFI_LEGACY_8259_PROTOCOL *This, OUT UINT16 *LegacyMask OPTIONAL, OUT UINT16 *LegacyEdgeLevel OPTIONAL, OUT UINT16 *ProtectedMask OPTIONAL, OUT UINT16 *ProtectedEdgeLevel OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_8259_SET_MASK)(IN EFI_LEGACY_8259_PROTOCOL *This, IN UINT16 *LegacyMask OPTIONAL, IN UINT16 *LegacyEdgeLevel OPTIONAL, IN UINT16 *ProtectedMask OPTIONAL, IN UINT16 *ProtectedEdgeLevel OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_8259_SET_MODE)(IN EFI_LEGACY_8259_PROTOCOL *This, IN EFI_8259_MODE Mode, IN UINT16 *Mask OPTIONAL, IN UINT16 *EdgeLevel OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_8259_GET_VECTOR)(IN EFI_LEGACY_8259_PROTOCOL *This, IN EFI_8259_IRQ Irq, OUT UINT8 *Vector);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_8259_ENABLE_IRQ)(IN EFI_LEGACY_8259_PROTOCOL *This, IN EFI_8259_IRQ Irq, IN BOOLEAN LevelTriggered);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_8259_DISABLE_IRQ)(IN EFI_LEGACY_8259_PROTOCOL *This, IN EFI_8259_IRQ Irq);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_8259_GET_INTERRUPT_LINE)(IN EFI_LEGACY_8259_PROTOCOL *This, IN EFI_HANDLE PciHandle, OUT UINT8 *Vector);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_8259_END_OF_INTERRUPT)(IN EFI_LEGACY_8259_PROTOCOL *This, IN EFI_8259_IRQ Irq);

//------------------------------------------------------------------------------

struct _EFI_LEGACY_8259_PROTOCOL {
    EFI_LEGACY_8259_SET_VECTOR_BASE         SetVectorBase;
    EFI_LEGACY_8259_GET_MASK                GetMask;
    EFI_LEGACY_8259_SET_MASK                SetMask;
    EFI_LEGACY_8259_SET_MODE                SetMode;
    EFI_LEGACY_8259_GET_VECTOR              GetVector;
    EFI_LEGACY_8259_ENABLE_IRQ              EnableIrq;
    EFI_LEGACY_8259_DISABLE_IRQ             DisableIrq;
    EFI_LEGACY_8259_GET_INTERRUPT_LINE      GetInterruptLine;
    EFI_LEGACY_8259_END_OF_INTERRUPT        EndOfInterrupt;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_LEGACY_8259_PROTOCOL
//------------------------------------------------------------------------------
