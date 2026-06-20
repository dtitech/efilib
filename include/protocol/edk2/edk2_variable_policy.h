//------------------------------------------------------------------------------
// @file
// EDK2 Variable Policy Protocol
//
// Copyright (c) Microsoft Corporation.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_VARIABLE_POLICY_PROTOCOL
#define _H_EDK2_VARIABLE_POLICY_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EDKII_VARIABLE_POLICY_PROTOCOL_GUID { 0x81D1675C, 0x86F6, 0x48DF, { 0xBD, 0x95, 0x9A, 0x6E, 0x4F, 0x09, 0x25, 0xC3 } }

#define EDKII_VARIABLE_POLICY_PROTOCOL_REVISION  0x0000000000020000

#define VARIABLE_POLICY_ENTRY_REVISION           0x00010000

#define VARIABLE_POLICY_NO_MIN_SIZE              0
#define VARIABLE_POLICY_NO_MAX_SIZE              UINT32_MAX
#define VARIABLE_POLICY_NO_MUST_ATTR             0
#define VARIABLE_POLICY_NO_CANT_ATTR             0

#define VARIABLE_POLICY_TYPE_NO_LOCK             0
#define VARIABLE_POLICY_TYPE_LOCK_NOW            1
#define VARIABLE_POLICY_TYPE_LOCK_ON_CREATE      2
#define VARIABLE_POLICY_TYPE_LOCK_ON_VAR_STATE   3

//------------------------------------------------------------------------------

#pragma pack(push,1)
typedef struct {
    UINT32         Version;
    UINT16         Size;
    UINT16         OffsetToName;
    EFI_GUID       Namespace;
    UINT32         MinSize;
    UINT32         MaxSize;
    UINT32         AttributesMustHave;
    UINT32         AttributesCantHave;
    UINT8          LockPolicyType;
    UINT8          Padding[3];
    // UINT8          LockPolicy[];
    // CHAR16         Name[];
} VARIABLE_POLICY_ENTRY;

typedef struct {
    EFI_GUID       Namespace;
    UINT8          Value;
    UINT8          Padding;
    CHAR16         Name[];
} VARIABLE_LOCK_ON_VAR_STATE_POLICY;
#pragma pack(pop)

struct _EDKII_VARIABLE_POLICY_PROTOCOL;
typedef struct _EDKII_VARIABLE_POLICY_PROTOCOL EDKII_VARIABLE_POLICY_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *DISABLE_VARIABLE_POLICY)(VOID);
typedef EFI_STATUS (EFIAPI *IS_VARIABLE_POLICY_ENABLED)(OUT BOOLEAN *State);
typedef EFI_STATUS (EFIAPI *REGISTER_VARIABLE_POLICY)(IN CONST VARIABLE_POLICY_ENTRY *PolicyEntry);
typedef EFI_STATUS (EFIAPI *DUMP_VARIABLE_POLICY)(IN OUT UINT8 *Policy, IN OUT UINT32 *Size);
typedef EFI_STATUS (EFIAPI *LOCK_VARIABLE_POLICY)(VOID);
typedef EFI_STATUS (EFIAPI *GET_VARIABLE_POLICY_INFO)(IN CONST CHAR16 *VariableName, IN CONST EFI_GUID *VendorGuid, IN OUT UINTN *VariablePolicyVariableNameBufferSize OPTIONAL, OUT VARIABLE_POLICY_ENTRY *VariablePolicy, OUT CHAR16 *VariablePolicyVariableName OPTIONAL);
typedef EFI_STATUS (EFIAPI *GET_LOCK_ON_VARIABLE_STATE_VARIABLE_POLICY_INFO)(IN CONST CHAR16 *VariableName, IN CONST EFI_GUID *VendorGuid, IN OUT UINTN *VariableLockPolicyVariableNameBufferSize OPTIONAL, OUT VARIABLE_LOCK_ON_VAR_STATE_POLICY *VariablePolicy, OUT CHAR16 *VariableLockPolicyVariableName OPTIONAL);

//------------------------------------------------------------------------------

struct _EDKII_VARIABLE_POLICY_PROTOCOL {
    UINT64                                            Revision;
    DISABLE_VARIABLE_POLICY                           DisableVariablePolicy;
    IS_VARIABLE_POLICY_ENABLED                        IsVariablePolicyEnabled;
    REGISTER_VARIABLE_POLICY                          RegisterVariablePolicy;
    DUMP_VARIABLE_POLICY                              DumpVariablePolicy;
    LOCK_VARIABLE_POLICY                              LockVariablePolicy;
    // Added in revision 0x20000
    GET_VARIABLE_POLICY_INFO                          GetVariablePolicyInfo;
    GET_LOCK_ON_VARIABLE_STATE_VARIABLE_POLICY_INFO   GetLockOnVariableStateVariablePolicyInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EDK2_VARIABLE_POLICY_PROTOCOL
//------------------------------------------------------------------------------
