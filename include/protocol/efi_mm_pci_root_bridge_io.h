//------------------------------------------------------------------------------
// @file
// EFI Management Mode PCI Root Bridge IO Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_PCI_ROOT_BRIDGE_IO_PROTOCOL
#define _H_EFI_MM_PCI_ROOT_BRIDGE_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_pci_root_bridge_io.h>
//------------------------------------------------------------------------------

#define EFI_MM_PCI_ROOT_BRIDGE_IO_PROTOCOL_GUID  { 0x8BC1714D, 0xFFCB, 0x41C3, { 0x89, 0xDC, 0x6C, 0x74, 0xD0, 0x6D, 0x98, 0xEA } }

//------------------------------------------------------------------------------

typedef EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL EFI_MM_PCI_ROOT_BRIDGE_IO_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_PCI_ROOT_BRIDGE_IO_PROTOCOL
//------------------------------------------------------------------------------
