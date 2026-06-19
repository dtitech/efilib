//------------------------------------------------------------------------------
// @file
// TCG structures and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_STD_TCG
#define _H_STD_TCG
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define TCG_ALG_SHA                    0x00000004

// Log event types
#define EV_NO_ACTION                   3
#define EV_SEPARATOR                   4
#define EV_ACTION                      5
#define EV_EVENT_TAG                   6
#define EV_CPU_MICROCODE               9
#define EV_PLATFORM_CONFIG_FLAGS       10
#define EV_IPL                         13
#define EV_IPL_PARTITION_DATA          14
#define EV_NONHOST_CODE                15
#define EV_NONHOST_CONFIG              16

#define SHA1_DIGEST_SIZE               20

//------------------------------------------------------------------------------

typedef UINT32 TCG_PCRINDEX;
typedef UINT32 TCG_EVENTTYPE;
typedef UINT8  TCG_DIGEST[SHA1_DIGEST_SIZE];
typedef UINT32 TCG_ALGORITHM_ID;

//------------------------------------------------------------------------------

typedef struct _TPMT_HA {
    UINT16                             AlgorithmId; // ID of hashing algorithm
    UINT8                              Digest[]; // Digest, depends on AlgorithmId
} TPMT_HA;

typedef struct _TPML_DIGEST_VALUES {
    UINT32                             Count; // number of digests
    TPMT_HA                            Digests; // Array[]
} TPML_DIGEST_VALUES;

// SHA1 Event Log Entry Format
typedef struct _TCG_PCR_EVENT {
    TCG_PCRINDEX                       PCRIndex;
    TCG_EVENTTYPE                      EventType;
    TCG_DIGEST                         Digest;
    UINT32                             EventSize;
    UINT8                              Event[]; // Size of EventSize
} TCG_PCR_EVENT;

// Crypto Agile Log Entry Format
typedef struct _TCG_PCR_EVENT2 {
   TCG_PCRINDEX                        PCRIndex;
   TCG_EVENTTYPE                       EventType;
   TPML_DIGEST_VALUES                  Digests;
   //UINT32                              EventSize;
   //UINT8                               Event[EventSize];
} TCG_PCR_EVENT2; 

//------------------------------------------------------------------------------

typedef struct _TCG_EfiSpecIdEventAlgorithmSize {
    UINT16                             algorithmId;
    UINT16                             digestSize;
} TCG_EfiSpecIdEventAlgorithmSize;

typedef struct _TCG_EfiSpecIdEventStruct {
    BYTE                               signature[16];
    UINT32                             platformClass;
    UINT8                              specVersionMinor;
    UINT8                              specVersionMajor;
    UINT8                              specErrata;
    UINT8                              uintnSize;
    UINT32                             numberOfAlgorithms;
    //TCG_EfiSpecIdEventAlgorithmSize    digestSizes[numberOfAlgorithms];
    //UINT8                              vendorInfoSize;
    //BYTE                               vendorInfo[vendorInfoSize];
} TCG_EfiSpecIDEventStruct;

//------------------------------------------------------------------------------
#endif // _H_STD_TCG
//------------------------------------------------------------------------------
