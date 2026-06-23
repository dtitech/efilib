//------------------------------------------------------------------------------
// @file
// EFI TCG Protocol
// TCG EFI Protocol Specification for TPM 1.2 Version 1.22 Revision 5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_TCG_PROTOCOL
#define _H_EFI_TCG_PROTOCOL
//------------------------------------------------------------------------------
#include <standards/std_tcg.h>
//------------------------------------------------------------------------------

#define EFI_TCG_PROTOCOL_GUID          { 0xF541796D, 0xA62E, 0x4954, { 0xA7, 0x75, 0x95, 0x84, 0xF6, 0x1B, 0x9C, 0xDD } }

//------------------------------------------------------------------------------

typedef TCG_DIGEST TCG_COMPOSITE_HASH;

typedef struct _EFI_TCG_VERSION {
    UINT8                    Major;
    UINT8                    Minor;
    UINT8                    RevMajor;
    UINT8                    RevMinor;
} EFI_TCG_VERSION;

typedef struct {
    UINT8                    Size;
    EFI_TCG_VERSION          StructureVersion;
    EFI_TCG_VERSION          ProtocolSpecVersion;
    UINT8                    HashAlgorithmBitmap;
    BOOLEAN                  TPMPresentFlag;
    BOOLEAN                  TPMDeactivatedFlag;
} TCG_EFI_BOOT_SERVICE_CAPABILITY;

struct _EFI_TCG_PROTOCOL;
typedef struct _EFI_TCG_PROTOCOL EFI_TCG_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_TCG_STATUS_CHECK)(IN struct _EFI_TCG_PROTOCOL *This, OUT TCG_EFI_BOOT_SERVICE_CAPABILITY *ProtocolCapability, OUT UINT32 *TCGFeatureFlags, OUT EFI_PHYSICAL_ADDRESS *EventLogLocation, OUT EFI_PHYSICAL_ADDRESS *EventLogLastEntry);
typedef EFI_STATUS (EFIAPI *EFI_TCG_HASH_ALL)(IN EFI_TCG_PROTOCOL *This, IN UINT8 *HashData, IN UINT64 HashDataLen, IN TCG_ALGORITHM_ID AlgorithmId, IN OUT UINT64 *HashedDataLen, IN OUT UINT8 **HashedDataResult);
typedef EFI_STATUS (EFIAPI *EFI_TCG_LOG_EVENT)(IN struct _EFI_TCG_PROTOCOL *This, IN TCG_PCR_EVENT *TCGLogData, IN OUT UINT32 *EventNumber, IN UINT32 Flags);
typedef EFI_STATUS (EFIAPI *EFI_TCG_PASS_THROUGH_TO_TPM)(IN struct _EFI_TCG_PROTOCOL *This, IN UINT32 TpmInputParameterBlockSize, IN UINT8 *TpmInputParameterBlock, IN UINT32 TpmOutputParameterBlockSize, IN UINT8 *TpmOutputParameterBlock);
typedef EFI_STATUS (EFIAPI *EFI_TCG_HASH_LOG_EXTEND_EVENT)(IN struct _EFI_TCG_PROTOCOL *This, IN EFI_PHYSICAL_ADDRESS HashData, IN UINT64 HashDataLen, IN TCG_ALGORITHM_ID AlgorithmId, IN OUT TCG_PCR_EVENT *TCGLogData, IN OUT UINT32 *EventNumber, OUT EFI_PHYSICAL_ADDRESS *EventLogLastEntry); 

//------------------------------------------------------------------------------

struct _EFI_TCG_PROTOCOL {
    EFI_TCG_STATUS_CHECK               StatusCheck;
    EFI_TCG_HASH_ALL                   HashAll;
    EFI_TCG_LOG_EVENT                  LogEvent;
    EFI_TCG_PASS_THROUGH_TO_TPM        PassThroughToTPM;
    EFI_TCG_HASH_LOG_EXTEND_EVENT      HashLogExtendEvent;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_TCG_PROTOCOL
//------------------------------------------------------------------------------
