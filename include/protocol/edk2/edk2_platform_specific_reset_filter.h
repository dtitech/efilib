//------------------------------------------------------------------------------
// @file
// EDK2 Platform Specific Reset Filter Protocol
//
// This Protocol provides services to register a platform specific reset filter
// for ResetSystem().  A reset filter evaluates the parameters passed to
// ResetSystem() and converts a ResetType of EfiResetPlatformSpecific to a
// non-platform specific reset type.  The registered filters are processed before
// the UEFI 2.7 Reset Notifications.
//
// Copyright (c) 2017 Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_PLATFORM_SPECIFIC_RESET_FILTER_PROTOCOL
#define _H_EDK2_PLATFORM_SPECIFIC_RESET_FILTER_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_reset_notification.h>
//------------------------------------------------------------------------------

#define EDKII_PLATFORM_SPECIFIC_RESET_FILTER_PROTOCOL_GUID { 0x695D7835, 0x8D47, 0x4C11, { 0xAB, 0x22, 0xFA, 0x8A, 0xCC, 0xE7, 0xAE, 0x7A } }

//------------------------------------------------------------------------------

typedef EFI_RESET_NOTIFICATION_PROTOCOL EDKII_PLATFORM_SPECIFIC_RESET_FILTER_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EDK2_PLATFORM_SPECIFIC_RESET_FILTER_PROTOCOL
//------------------------------------------------------------------------------
