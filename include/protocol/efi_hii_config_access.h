//------------------------------------------------------------------------------
// @file
// EFI HII Config Access Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_CONFIG_ACCESS_PROTOCOL
#define _H_EFI_HII_CONFIG_ACCESS_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_HII_CONFIG_ACCESS_PROTOCOL_GUID      { 0x330D4706, 0xF2A0, 0x4E4F, { 0xA3, 0x69, 0xB6, 0x6F, 0xA8, 0xD5, 0x43, 0x85 } }

#define EFI_BROWSER_ACTION_CHANGING                   0
#define EFI_BROWSER_ACTION_CHANGED                    1
#define EFI_BROWSER_ACTION_RETRIEVE                   2
#define EFI_BROWSER_ACTION_FORM_OPEN                  3
#define EFI_BROWSER_ACTION_FORM_CLOSE                 4
#define EFI_BROWSER_ACTION_SUBMITTED                  5
#define EFI_BROWSER_ACTION_DEFAULT_STANDARD           0x1000
#define EFI_BROWSER_ACTION_DEFAULT_MANUFACTURING      0x1001
#define EFI_BROWSER_ACTION_DEFAULT_SAFE               0x1002
#define EFI_BROWSER_ACTION_DEFAULT_PLATFORM           0x2000
#define EFI_BROWSER_ACTION_DEFAULT_HARDWARE           0x3000
#define EFI_BROWSER_ACTION_DEFAULT_FIRMWARE           0x4000

#define EFI_BROWSER_ACTION_REQUEST_NONE               0
#define EFI_BROWSER_ACTION_REQUEST_RESET              1
#define EFI_BROWSER_ACTION_REQUEST_SUBMIT             2
#define EFI_BROWSER_ACTION_REQUEST_EXIT               3
#define EFI_BROWSER_ACTION_REQUEST_FORM_SUBMIT_EXIT   4
#define EFI_BROWSER_ACTION_REQUEST_FORM_DISCARD_EXIT  5
#define EFI_BROWSER_ACTION_REQUEST_FORM_APPLY         6
#define EFI_BROWSER_ACTION_REQUEST_FORM_DISCARD       7
#define EFI_BROWSER_ACTION_REQUEST_RECONNECT          8
#define EFI_BROWSER_ACTION_REQUEST_QUESTION_APPLY     9

#define EFI_IFR_TYPE_NUM_SIZE_8     0x00
#define EFI_IFR_TYPE_NUM_SIZE_16    0x01
#define EFI_IFR_TYPE_NUM_SIZE_32    0x02
#define EFI_IFR_TYPE_NUM_SIZE_64    0x03
#define EFI_IFR_TYPE_BOOLEAN        0x04
#define EFI_IFR_TYPE_TIME           0x05
#define EFI_IFR_TYPE_DATE           0x06
#define EFI_IFR_TYPE_STRING         0x07
#define EFI_IFR_TYPE_OTHER          0x08
#define EFI_IFR_TYPE_UNDEFINED      0x09
#define EFI_IFR_TYPE_ACTION         0x0A
#define EFI_IFR_TYPE_BUFFER         0x0B
#define EFI_IFR_TYPE_REF            0x0C

#define EFI_IFR_OPTION_DEFAULT      0x10
#define EFI_IFR_OPTION_DEFAULT_MFG  0x20

//------------------------------------------------------------------------------

typedef UINTN EFI_BROWSER_ACTION;
typedef UINTN EFI_BROWSER_ACTION_REQUEST;

typedef struct _EFI_HII_TIME {
    UINT8               Hour;
    UINT8               Minute;
    UINT8               Second;
} EFI_HII_TIME;

typedef struct _EFI_HII_DATE {
    UINT16              Year;
    UINT8               Month;
    UINT8               Day;
} EFI_HII_DATE;

typedef struct _EFI_HII_REF {
    EFI_QUESTION_ID     QuestionId;
    EFI_FORM_ID         FormId;
    EFI_GUID            FormSetGuid;
    EFI_STRING_ID       DevicePath;
} EFI_HII_REF;

typedef union _EFI_IFR_TYPE_VALUE {
    UINT8               u8;            // EFI_IFR_TYPE_NUM_SIZE_8
    UINT16              u16;           // EFI_IFR_TYPE_NUM_SIZE_16
    UINT32              u32;           // EFI_IFR_TYPE_NUM_SIZE_32
    UINT64              u64;           // EFI_IFR_TYPE_NUM_SIZE_64
    BOOLEAN             b;             // EFI_IFR_TYPE_BOOLEAN
    EFI_HII_TIME        time;          // EFI_IFR_TYPE_TIME
    EFI_HII_DATE        date;          // EFI_IFR_TYPE_DATE
    EFI_STRING_ID       string;        // EFI_IFR_TYPE_STRING,EFI_IFR_TYPE_ACTION
    EFI_HII_REF         ref;           // EFI_IFR_TYPE_REF
//    UINT8               buffer[];     // EFI_IFR_TYPE_BUFFER
} EFI_IFR_TYPE_VALUE;

//------------------------------------------------------------------------------

struct _EFI_HII_CONFIG_ACCESS_PROTOCOL;
typedef struct _EFI_HII_CONFIG_ACCESS_PROTOCOL EFI_HII_CONFIG_ACCESS_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI * EFI_HII_ACCESS_EXTRACT_CONFIG)(IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This, IN CONST EFI_STRING Request, OUT EFI_STRING *Progress, OUT EFI_STRING *Results);
typedef EFI_STATUS (EFIAPI * EFI_HII_ACCESS_ROUTE_CONFIG)(IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This, IN CONST EFI_STRING Configuration, OUT EFI_STRING *Progress);
typedef EFI_STATUS (EFIAPI *EFI_HII_ACCESS_FORM_CALLBACK)(IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This, IN EFI_BROWSER_ACTION Action, IN EFI_QUESTION_ID QuestionId, IN UINT8 Type, IN OUT EFI_IFR_TYPE_VALUE *Value, OUT EFI_BROWSER_ACTION_REQUEST *ActionRequest);

//------------------------------------------------------------------------------

struct _EFI_HII_CONFIG_ACCESS_PROTOCOL {
    EFI_HII_ACCESS_EXTRACT_CONFIG      ExtractConfig;
    EFI_HII_ACCESS_ROUTE_CONFIG        RouteConfig;
    EFI_HII_ACCESS_FORM_CALLBACK       Callback;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_CONFIG_ACCESS_PROTOCOL
//------------------------------------------------------------------------------
