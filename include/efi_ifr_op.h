//------------------------------------------------------------------------------
// @file
// EFI Internal Forms Representation
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_IFR_OP
#define _H_EFI_IFR_OP
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_IFR_FLAG_READ_ONLY              0x01
#define EFI_IFR_FLAG_CALLBACK               0x04
#define EFI_IFR_FLAG_RESET_REQUIRED         0x10
#define EFI_IFR_FLAG_REST_STYLE             0x20
#define EFI_IFR_FLAG_RECONNECT_REQUIRED     0x40
#define EFI_IFR_FLAG_OPTIONS_ONLY           0x80

#define EFI_IFR_ACTION_OP                   0x0C
#define EFI_IFR_ANIMATION_OP                0x1F
#define EFI_IFR_ADD_OP                      0x3A
#define EFI_IFR_AND_OP                      0x15

//------------------------------------------------------------------------------

typedef struct EFI_IFR_OP_HEADER {
	UINT8                                   OpCode;
	UINT8                                   Length:7;
	UINT8                                   Scope:1;
} EFI_IFR_OP_HEADER;

typedef struct EFI_IFR_STATEMENT_HEADER {
	EFI_STRING_ID                           Prompt;
	EFI_STRING_ID                           Help;
} EFI_IFR_STATEMENT_HEADER;

typedef struct EFI_IFR_QUESTION_HEADER {
	EFI_IFR_STATEMENT_HEADER                Header;
	EFI_QUESTION_ID                         QuestionId;
	EFI_VARSTORE_ID                         VarStoreId;
	union {
		EFI_STRING_ID                       VarName;
		UINT16                              VarOffset;
	}                                       VarStoreInfo;
	UINT8                                   Flags;
} EFI_IFR_QUESTION_HEADER;

typedef struct EFI_IFR_ACTION {
	EFI_IFR_OP_HEADER                       Header;
	EFI_IFR_QUESTION_HEADER                 Question;
	EFI_STRING_ID                           QuestionConfig;
} EFI_IFR_ACTION;

typedef struct EFI_IFR_ACTION_1 {
	EFI_IFR_OP_HEADER                       Header;
	EFI_IFR_QUESTION_HEADER                 Question;
} EFI_IFR_ACTION_1;

typedef struct EFI_IFR_ANIMATION {
	EFI_IFR_OP_HEADER                       Header;
	EFI_ANIMATION_ID                        Id;
} EFI_IFR_ANIMATION;

typedef struct EFI_IFR_ADD {
	EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_ADD;

typedef struct EFI_IFR_AND {
	EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_AND;

//------------------------------------------------------------------------------
#endif // _H_EFI_IFR_OP
//------------------------------------------------------------------------------
