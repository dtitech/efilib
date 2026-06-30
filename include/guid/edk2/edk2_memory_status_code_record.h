//------------------------------------------------------------------------------
// @file
// EDK2 Memory Status Code Record GUID
//
// Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.
// (C) Copyright 2016 Hewlett Packard Enterprise Development LP
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_MEMORY_STATUS_CODE_RECORD
#define _H_EDK2_MEMORY_STATUS_CODE_RECORD
//------------------------------------------------------------------------------
#include <guid/efi_status_code_data.h>
//------------------------------------------------------------------------------

#define EDK2_MEMORY_STATUS_CODE_RECORD_GUID      { 0x60CC026, 0x4C0D, 0x4DDA, { 0x8F, 0x41, 0x59, 0x5F, 0xEF, 0x00, 0xA5, 0x02 } }

//------------------------------------------------------------------------------

typedef struct _EDK2_MEMORY_STATUSCODE_PACKET_HEADER {
    // Index of the packet.
    UINT16                   PacketIndex;
    // The number of active records in the packet.
    UINT16                   RecordIndex;
    // The maximum number of records that the packet can store.
    UINT32                   MaxRecordsNumber;
} EDK2_MEMORY_STATUSCODE_PACKET_HEADER;

typedef struct _EDK2_RUNTIME_MEMORY_STATUSCODE_HEADER {
    // The index pointing to the last recored being stored.
    UINT32                   RecordIndex;
    // The number of records being stored.
    UINT32                   NumberOfRecords;
    // The maximum number of records that can be stored.
    UINT32                   MaxRecordsNumber;
} EDK2_RUNTIME_MEMORY_STATUSCODE_HEADER;

typedef struct {
    // Status Code type to be reported.
    EFI_STATUS_CODE_TYPE     CodeType;
    // An operation, plus value information about the class and subclass, used to
    // classify the hardware and software entity.
    EFI_STATUS_CODE_VALUE    Value;
    // The enumeration of a hardware or software entity within
    // the system. Valid instance numbers start with the number 1.
    UINT32                   Instance;
} MEMORY_STATUSCODE_RECORD;

//------------------------------------------------------------------------------
#endif // _H_EDK2_MEMORY_STATUS_CODE_RECORD
//------------------------------------------------------------------------------
