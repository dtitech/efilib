//------------------------------------------------------------------------------
// @file
// ACPI Boot Graphics Record Table
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_ACPI_BGRT
#define _H_ACPI_BGRT
//------------------------------------------------------------------------------
#include <acpi/acpi.h>
//------------------------------------------------------------------------------

#define ACPI_BGRT_TABLE_SIGNATURE      0x54524742lu

#define ACPI_BGRT_STATUS_DISPLAYED     0x01
#define ACPI_BGRT_STATUS_OROFF0        0x00
#define ACPI_BGRT_STATUS_OROFF90       0x02
#define ACPI_BGRT_STATUS_OROFF180      0x04
#define ACPI_BGRT_STATUS_OROFF270      0x06

//------------------------------------------------------------------------------

#pragma pack(push,1)
typedef struct ACPI_TABLE_BGRT {
	ACPI_DESCRIPTION_HEADER       Header;
	UINT16                        Version;
	UINT8                         Status;
	UINT8                         ImageType;
	UINT64                        ImageAddress;
	UINT32                        ImageOffsetX;
	UINT32                        ImageOffsetY;
} ACPI_TABLE_BGRT;
#pragma pack(pop)

//------------------------------------------------------------------------------
#endif // _H_ACPI_BGRT
//------------------------------------------------------------------------------
