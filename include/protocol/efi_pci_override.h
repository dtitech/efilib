//------------------------------------------------------------------------------
// @file
// EFI PCI Override Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PCI_OVERRIDE_PROTOCOL
#define _H_EFI_PCI_OVERRIDE_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_pci_platform.h>
//------------------------------------------------------------------------------

#define EFI_PCI_OVERRIDE_GUID          { 0xB5B35764, 0x460C, 0x4A06, { 0x99, 0xFC, 0x77, 0xA1, 0x7C, 0x1B, 0x5C, 0xEB } }

// They are talking about protocol, so PROTOCOL it is
#define EFI_PCI_OVERRIDE_PROTOCOL_GUID EFI_PCI_OVERRIDE_GUID

//------------------------------------------------------------------------------

typedef EFI_PCI_PLATFORM_PROTOCOL EFI_PCI_OVERRIDE_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_PCI_OVERRIDE_PROTOCOL
//------------------------------------------------------------------------------
