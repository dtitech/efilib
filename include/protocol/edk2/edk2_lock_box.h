//------------------------------------------------------------------------------
// @file
// EDK2 LockBox Protocol
//
// This is used to resolve dependency problem. The LockBox implementation
// install this to broadcast that LockBox API is ready. The driver who will
// use LockBox at its ENTRYPOINT should add this dependency.
//
// Copyright (c) 2010 - 2011, Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_LOCK_BOX_PROTOCOL
#define _H_EDK2_LOCK_BOX_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_LOCK_BOX_PROTOCOL_GUID     { 0xbd445d79, 0xb7ad, 0x4f04, { 0x9a, 0xd8, 0x29, 0xbd, 0x20, 0x40, 0xeb, 0x3c } }

//------------------------------------------------------------------------------
#endif // _H_EDK2_LOCK_BOX_PROTOCOL
//------------------------------------------------------------------------------
