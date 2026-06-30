//------------------------------------------------------------------------------
// @file
// EFI System Management Mode ICHn Dispatch Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_ICHN_DISPATCH_PROTOCOL
#define _H_EFI_SMM_ICHN_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMM_ICHN_DISPATCH_PROTOCOL_GUID { 0xC50B323E, 0x9075, 0x4F2A, { 0xAC, 0x8E, 0xD2, 0x59, 0x6A, 0x10, 0x85, 0xCC } }

//------------------------------------------------------------------------------

typedef enum _EFI_SMM_ICHN_SMI_TYPE {
    // NOTE: NEVER delete items from this list/enumeration!
    // Doing so will prevent other versions of the code
    // from compiling. If the ICH version for which your driver
    // is written does not support some of these SMIs, then
    // simply return EFI_UNSUPPORTED when a child/client tries
    // to register for them.
    IchnMch,
    IchnPme,
    IchnRtcAlarm,
    IchnRingIndicate,
    IchnAc97Wake,
    IchnSerialIrq,
    IchnY2KRollover,
    IchnTcoTimeout,
    IchnOsTco,
    IchnNmi,
    IchnIntruderDetect,
    IchnBiosWp,
    IchnMcSmi,
    IchnPmeB0,
    IchnThrmSts,
    IchnSmBus,
    IchnIntelUsb2,
    IchnMonSmi7,
    IchnMonSmi6,
    IchnMonSmi5,
    IchnMonSmi4,
    IchnDevTrap13,
    IchnDevTrap12,
    IchnDevTrap11,
    IchnDevTrap10,
    IchnDevTrap9,
    IchnDevTrap8,
    IchnDevTrap7,
    IchnDevTrap6,
    IchnDevTrap5,
    IchnDevTrap3,
    IchnDevTrap2,
    IchnDevTrap1,
    IchnDevTrap0,
    // INSERT NEW ITEMS JUST BEFORE THIS LINE
    NUM_ICHN_TYPES // the number of items in this enumeration
} EFI_SMM_ICHN_SMI_TYPE;

typedef struct _EFI_SMM_ICHN_DISPATCH_CONTEXT {
    EFI_SMM_ICHN_SMI_TYPE         Type;
} EFI_SMM_ICHN_DISPATCH_CONTEXT;

struct _EFI_SMM_ICHN_DISPATCH_PROTOCOL;
typedef struct _EFI_SMM_ICHN_DISPATCH_PROTOCOL EFI_SMM_ICHN_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_SMM_ICHN_DISPATCH)(IN EFI_HANDLE DispatchHandle, IN EFI_SMM_ICHN_DISPATCH_CONTEXT *DispatchContext);

typedef EFI_STATUS (EFIAPI *EFI_SMM_ICHN_REGISTER)(IN EFI_SMM_ICHN_DISPATCH_PROTOCOL *This, IN EFI_SMM_ICHN_DISPATCH DispatchFunction, IN EFI_SMM_ICHN_DISPATCH_CONTEXT *DispatchContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_ICHN_UNREGISTER)(IN EFI_SMM_ICHN_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_SMM_ICHN_DISPATCH_PROTOCOL {
    EFI_SMM_ICHN_REGISTER         Register;
    EFI_SMM_ICHN_UNREGISTER       UnRegister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_ICHN_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
