//------------------------------------------------------------------------------
// @file
// Device Producer
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_DEVICE_PRODUCER
#define _H_DEVICE_PRODUCER
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// Serial Mode values
#define DEVICE_SERIAL_MODE_NORMAL                0x00
#define DEVICE_SERIAL_MODE_IRDA                  0x01
#define DEVICE_SERIAL_MODE_ASK_IR                0x02
#define DEVICE_SERIAL_MODE_DUPLEX_HALF           0x00
#define DEVICE_SERIAL_MODE_DUPLEX_FULL           0x10

// Parallel Mode values
#define DEVICE_PARALLEL_MODE_MODE_OUTPUT_ONLY    0x00
#define DEVICE_PARALLEL_MODE_MODE_BIDIRECTIONAL  0x01
#define DEVICE_PARALLEL_MODE_MODE_EPP            0x02
#define DEVICE_PARALLEL_MODE_MODE_ECP            0x03

//------------------------------------------------------------------------------

typedef UINT8 SERIAL_MODE;
typedef UINT8 PARALLEL_MODE;

typedef struct _DEVICE_PRODUCER_SERIAL {
    UINT16                        Address;
    UINT8                         Irq;
    SERIAL_MODE                   Mode;
} DEVICE_PRODUCER_SERIAL;

typedef struct _DEVICE_PRODUCER_PARALLEL {
    UINT16                        Address;
    UINT8                         Irq;
    UINT8                         Dma;
    PARALLEL_MODE                 Mode;
} DEVICE_PRODUCER_PARALLEL;

typedef struct _DEVICE_PRODUCER_FLOPPY {
    UINT16                        Address;
    UINT8                         Irq;
    UINT8                         Dma;
    UINT8                         NumberOfFloppy;
} DEVICE_PRODUCER_FLOPPY;

typedef struct _LEGACY_DEVICE_FLAGS {
    UINT32                        A20Kybd:1;
    UINT32                        A20Port92:1;
    UINT32                        Reserved:30;
} LEGACY_DEVICE_FLAGS;

typedef struct _DEVICE_PRODUCER_DATA_HEADER {
    DEVICE_PRODUCER_SERIAL        Serial[4];
    DEVICE_PRODUCER_PARALLEL      Parallel[3];
    DEVICE_PRODUCER_FLOPPY        Floppy;
    UINT8                         MousePresent;
    LEGACY_DEVICE_FLAGS           Flags;
} DEVICE_PRODUCER_DATA_HEADER;

//------------------------------------------------------------------------------
#endif // _H_DEVICE_PRODUCER
//------------------------------------------------------------------------------
