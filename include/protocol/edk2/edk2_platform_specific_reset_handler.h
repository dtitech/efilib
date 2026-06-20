//------------------------------------------------------------------------------
// @file
// EDK2 Platform Specific Reset Handler Protocol
//
// This protocol provides services to register a platform specific handler for
// ResetSystem(). The registered handlers are called after the UEFI 2.7 Reset
// Notifications are processed
//
// Copyright (c) 2017 Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_PLATFORM_SPECIFIC_RESET_HANDLER_PROTOCOL
#define _H_EDK2_PLATFORM_SPECIFIC_RESET_HANDLER_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_reset_notification.h>
//------------------------------------------------------------------------------

#define EDKII_PLATFORM_SPECIFIC_RESET_HANDLER_PROTOCOL_GUID { 0x2DF6BA0B, 0x7092, 0x440D, { 0xBD, 0x04, 0xFB, 0x09, 0x1E, 0xC3, 0xF3, 0xC1 } }

//------------------------------------------------------------------------------

typedef EFI_RESET_NOTIFICATION_PROTOCOL EDKII_PLATFORM_SPECIFIC_RESET_HANDLER_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EDK2_PLATFORM_SPECIFIC_RESET_HANDLER_PROTOCOL
//------------------------------------------------------------------------------
