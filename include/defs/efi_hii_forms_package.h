//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure Forms Package
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_FORMS_PACKAGE
#define _H_EFI_HII_FORMS_PACKAGE
//------------------------------------------------------------------------------
#include <defs/efi_hii_defs.h>
//------------------------------------------------------------------------------

#define EFI_HII_STANDARD_FORM_GUID     { 0x3BD2F4EC, 0xE524, 0x46E4, { 0xA9, 0xD8, 0x51, 0x01, 0x17, 0x42, 0x55, 0x62 } }

// Flags values
#define EFI_IFR_FLAG_READ_ONLY              0x01
#define EFI_IFR_FLAG_CALLBACK               0x04
#define EFI_IFR_FLAG_RESET_REQUIRED         0x10
#define EFI_IFR_FLAG_REST_STYLE             0x20
#define EFI_IFR_FLAG_RECONNECT_REQUIRED     0x40
#define EFI_IFR_FLAG_OPTIONS_ONLY           0x80

// Checkbox
#define EFI_IFR_CHECKBOX_DEFAULT            0x01
#define EFI_IFR_CHECKBOX_DEFAULT_MFG        0x02

// Subtitle
#define EFI_IFR_FLAGS_HORIZONTAL            0x01

// Date
#define EFI_QF_DATE_YEAR_SUPPRESS           0x01
#define EFI_QF_DATE_MONTH_SUPPRESS          0x02
#define EFI_QF_DATE_DAY_SUPPRESS            0x04
#define EFI_QF_DATE_STORAGE                 0x30

#define EFI_QF_DATE_STORAGE_NORMAL          0x00
#define EFI_QF_DATE_STORAGE_TIME            0x10
#define EFI_QF_DATE_STORAGE_WAKEUP          0x20

// Time
#define EFI_QF_TIME_HOUR_SUPPRESS           0x01
#define EFI_QF_TIME_MINUTE_SUPPRESS         0x02
#define EFI_QF_TIME_SECOND_SUPPRESS         0x04
#define EFI_QF_TIME_STORAGE                 0x30

#define EFI_QF_TIME_STORAGE_NORMAL          0x00
#define EFI_QF_TIME_STORAGE_TIME            0x10
#define EFI_QF_TIME_STORAGE_WAKEUP          0x20

// Find
#define EFI_IFR_FF_CASE_SENSITIVE           0x00
#define EFI_IFR_FF_CASE_INSENSITIVE         0x01

// Numeric
#define EFI_IFR_NUMERIC_SIZE                0x03
#define EFI_IFR_NUMERIC_SIZE_1              0x00
#define EFI_IFR_NUMERIC_SIZE_2              0x01
#define EFI_IFR_NUMERIC_SIZE_4              0x02
#define EFI_IFR_NUMERIC_SIZE_8              0x03

// String
#define EFI_IFR_STRING_MULTI_LINE           0x01

// To String
#define EFI_IFR_TO_STRING_UNSIGNED          0x00
#define EFI_IFR_TO_STRING_SIGNED            0x01
#define EFI_IFR_TO_STRING_HEX_LOWER         0x02
#define EFI_IFR_TO_STRING_HEX_UPPER         0x03

#define EFI_IFR_TO_STRING_ASCII             0x00
#define EFI_IFR_TO_STRING_UCS2              0x08

// Display
#define EFI_IFR_DISPLAY                     0x30
#define EFI_IFR_DISPLAY_INT_DEC             0x00
#define EFI_IFR_DISPLAY_UINT_DEC            0x10
#define EFI_IFR_DISPLAY_UINT_HEX            0x20

// Ordered
#define EFI_IFR_UNIQUE_SET                  0x01
#define EFI_IFR_NO_EMPTY_SET                0x02

// Span
#define EFI_IFR_FLAGS_FIRST_MATCHING        0x00
#define EFI_IFR_FLAGS_FIRST_NON_MATCHING    0x01

// Value Type
#define EFI_IFR_TYPE_NUM_SIZE_8             0x00
#define EFI_IFR_TYPE_NUM_SIZE_16            0x01
#define EFI_IFR_TYPE_NUM_SIZE_32            0x02
#define EFI_IFR_TYPE_NUM_SIZE_64            0x03
#define EFI_IFR_TYPE_BOOLEAN                0x04
#define EFI_IFR_TYPE_TIME                   0x05
#define EFI_IFR_TYPE_DATE                   0x06
#define EFI_IFR_TYPE_STRING                 0x07
#define EFI_IFR_TYPE_OTHER                  0x08
#define EFI_IFR_TYPE_UNDEFINED              0x09
#define EFI_IFR_TYPE_ACTION                 0x0A
#define EFI_IFR_TYPE_BUFFER                 0x0B
#define EFI_IFR_TYPE_REF                    0x0C

// Value Type Option
#define EFI_IFR_OPTION_DEFAULT              0x10
#define EFI_IFR_OPTION_DEFAULT_MFG          0x20

#define EFI_IFR_FORM_OP                     0x01
#define EFI_IFR_SUBTITLE_OP                 0x02
#define EFI_IFR_TEXT_OP                     0x03
#define EFI_IFR_IMAGE_OP                    0x04
#define EFI_IFR_ONE_OF_OP                   0x05
#define EFI_IFR_CHECKBOX_OP                 0x06
#define EFI_IFR_NUMERIC_OP                  0x07
#define EFI_IFR_PASSWORD_OP                 0x08
#define EFI_IFR_ONE_OF_OPTION_OP            0x09
#define EFI_IFR_SUPPRESS_IF_OP              0x0A
#define EFI_IFR_LOCKED_OP                   0x0B
#define EFI_IFR_ACTION_OP                   0x0C
#define EFI_IFR_RESET_BUTTON_OP             0x0D
#define EFI_IFR_FORM_SET_OP                 0x0E
#define EFI_IFR_REF_OP                      0x0F
#define EFI_IFR_NO_SUBMIT_IF_OP             0x10
#define EFI_IFR_INCONSISTENT_IF_OP          0x11
#define EFI_IFR_EQ_ID_VAL_OP                0x12
#define EFI_IFR_EQ_ID_ID_OP                 0x13
#define EFI_IFR_EQ_ID_VAL_LIST_OP           0x14
#define EFI_IFR_AND_OP                      0x15
#define EFI_IFR_OR_OP                       0x16
#define EFI_IFR_NOT_OP                      0x17
#define EFI_IFR_RULE_OP                     0x18
#define EFI_IFR_GRAY_OUT_IF_OP              0x19
#define EFI_IFR_DATE_OP                     0x1A
#define EFI_IFR_TIME_OP                     0x1B
#define EFI_IFR_STRING_OP                   0x1C
#define EFI_IFR_REFRESH_OP                  0x1D
#define EFI_IFR_DISABLE_IF_OP               0x1E
#define EFI_IFR_ANIMATION_OP                0x1F
#define EFI_IFR_TO_LOWER_OP                 0x20
#define EFI_IFR_TO_UPPER_OP                 0x21
#define EFI_IFR_MAP_OP                      0x22
#define EFI_IFR_ORDERED_LIST_OP             0x23
#define EFI_IFR_VARSTORE_OP                 0x24
#define EFI_IFR_VARSTORE_NAME_VALUE_OP      0x25
#define EFI_IFR_VARSTORE_EFI_OP             0x26
#define EFI_IFR_VARSTORE_DEVICE_OP          0x27
#define EFI_IFR_VERSION_OP                  0x28
#define EFI_IFR_END_OP                      0x29
#define EFI_IFR_MATCH_OP                    0x2A
#define EFI_IFR_GET_OP                      0x2B
#define EFI_IFR_SET_OP                      0x2C
#define EFI_IFR_READ_OP                     0x2D
#define EFI_IFR_WRITE_OP                    0x2E
#define EFI_IFR_EQUAL_OP                    0x2F
#define EFI_IFR_NOT_EQUAL_OP                0x30
#define EFI_IFR_GREATER_THAN_OP             0x31
#define EFI_IFR_GREATER_EQUAL_OP            0x32
#define EFI_IFR_LESS_THAN_OP                0x33
#define EFI_IFR_LESS_EQUAL_OP               0x34
#define EFI_IFR_BITWISE_AND_OP              0x35
#define EFI_IFR_BITWISE_OR_OP               0x36
#define EFI_IFR_BITWISE_NOT_OP              0x37
#define EFI_IFR_SHIFT_LEFT_OP               0x38
#define EFI_IFR_SHIFT_RIGHT_OP              0x39
#define EFI_IFR_ADD_OP                      0x3A
#define EFI_IFR_SUBTRACT_OP                 0x3B
#define EFI_IFR_MULTIPLY_OP                 0x3C
#define EFI_IFR_DIVIDE_OP                   0x3D
#define EFI_IFR_MODULO_OP                   0x3E
#define EFI_IFR_RULE_REF_OP                 0x3F
#define EFI_IFR_QUESTION_REF1_OP            0x40
#define EFI_IFR_QUESTION_REF2_OP            0x41
#define EFI_IFR_UINT8_OP                    0x42
#define EFI_IFR_UINT16_OP                   0x43
#define EFI_IFR_UINT32_OP                   0x44
#define EFI_IFR_UINT64_OP                   0x45
#define EFI_IFR_TRUE_OP                     0x46
#define EFI_IFR_FALSE_OP                    0x47
#define EFI_IFR_TO_UINT_OP                  0x48
#define EFI_IFR_TO_STRING_OP                0x49
#define EFI_IFR_TO_BOOLEAN_OP               0x4A
#define EFI_IFR_MID_OP                      0x4B
#define EFI_IFR_FIND_OP                     0x4C
#define EFI_IFR_TOKEN_OP                    0x4D
#define EFI_IFR_STRING_REF1_OP              0x4E
#define EFI_IFR_STRING_REF2_OP              0x4F
#define EFI_IFR_CONDITIONAL_OP              0x50
#define EFI_IFR_QUESTION_REF3_OP            0x51
#define EFI_IFR_ZERO_OP                     0x52
#define EFI_IFR_ONE_OP                      0x53
#define EFI_IFR_ONES_OP                     0x54
#define EFI_IFR_UNDEFINED_OP                0x55
#define EFI_IFR_LENGTH_OP                   0x56
#define EFI_IFR_DUP_OP                      0x57
#define EFI_IFR_THIS_OP                     0x58
#define EFI_IFR_SPAN_OP                     0x59
#define EFI_IFR_VALUE_OP                    0x5A
#define EFI_IFR_DEFAULT_OP                  0x5B
#define EFI_IFR_DEFAULTSTORE_OP             0x5C
#define EFI_IFR_FORM_MAP_OP                 0x5D
#define EFI_IFR_CATENATE_OP                 0x5E
#define EFI_IFR_GUID_OP                     0x5F
#define EFI_IFR_SECURITY_OP                 0x60
#define EFI_IFR_MODAL_TAG_OP                0x61
#define EFI_IFR_REFRESH_ID_OP               0x62
#define EFI_IFR_WARNING_IF_OP               0x63
#define EFI_IFR_MATCH2_OP                   0x64

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_HII_FORM_PACKAGE_HDR {
    EFI_HII_PACKAGE_HEADER                  Header;
   // EFI_IFR_OP_HEADER                     OpCodeHeader;
} EFI_HII_FORM_PACKAGE_HDR;

typedef struct _EFI_IFR_OP_HEADER {
    UINT8                                   OpCode;
    UINT8                                   Length:7;
    UINT8                                   Scope:1;
} EFI_IFR_OP_HEADER;

typedef struct _EFI_IFR_STATEMENT_HEADER {
    EFI_STRING_ID                           Prompt;
    EFI_STRING_ID                           Help;
} EFI_IFR_STATEMENT_HEADER;

typedef struct _EFI_IFR_QUESTION_HEADER {
    EFI_IFR_STATEMENT_HEADER                Header;
    EFI_QUESTION_ID                         QuestionId;
    EFI_VARSTORE_ID                         VarStoreId;
    union {
        EFI_STRING_ID                       VarName;
        UINT16                              VarOffset;
    }                                       VarStoreInfo;
    UINT8                                   Flags;
} EFI_IFR_QUESTION_HEADER;

typedef struct _EFI_HII_TIME {
    UINT8                                   Hour;
    UINT8                                   Minute;
    UINT8                                   Second;
} EFI_HII_TIME;

typedef struct _EFI_HII_DATE {
    UINT16                                  Year;
    UINT8                                   Month;
    UINT8                                   Day;
} EFI_HII_DATE;

typedef struct _EFI_HII_REF {
    EFI_QUESTION_ID                         QuestionId;
    EFI_FORM_ID                             FormId;
    EFI_GUID                                FormSetGuid;
    EFI_STRING_ID                           DevicePath;
} EFI_HII_REF;

typedef union _EFI_IFR_TYPE_VALUE {
    UINT8                                   u8;            // EFI_IFR_TYPE_NUM_SIZE_8
    UINT16                                  u16;           // EFI_IFR_TYPE_NUM_SIZE_16
    UINT32                                  u32;           // EFI_IFR_TYPE_NUM_SIZE_32
    UINT64                                  u64;           // EFI_IFR_TYPE_NUM_SIZE_64
    BOOLEAN                                 b;             // EFI_IFR_TYPE_BOOLEAN
    EFI_HII_TIME                            time;          // EFI_IFR_TYPE_TIME
    EFI_HII_DATE                            date;          // EFI_IFR_TYPE_DATE
    EFI_STRING_ID                           string;        // EFI_IFR_TYPE_STRING,EFI_IFR_TYPE_ACTION
    EFI_HII_REF                             ref;           // EFI_IFR_TYPE_REF
    UINT8                                   buffer[0];     // EFI_IFR_TYPE_BUFFER
} EFI_IFR_TYPE_VALUE;

// 0x01 - Creates a form
typedef struct _EFI_IFR_FORM {
    EFI_IFR_OP_HEADER                       Header;
    EFI_FORM_ID                             FormId;
    EFI_STRING_ID                           FormTitle;
} EFI_IFR_FORM;

// 0x02 - Creates a sub-title in the current form
typedef struct _EFI_IFR_SUBTITLE {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_STATEMENT_HEADER                Statement;
    UINT8                                   Flags;
} EFI_IFR_SUBTITLE;

// 0x03 - Creates a static text and image
typedef struct _EFI_IFR_TEXT {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_STATEMENT_HEADER                Statement;
    EFI_STRING_ID                           TextTwo;
} EFI_IFR_TEXT;

// 0x04v Creates an image for a statement or question
typedef struct _EFI_IFR_IMAGE {
    EFI_IMAGE_ID                            Id;
} EFI_IFR_IMAGE;

// 0x05 - Creates a select-one-of question
typedef struct _EFI_IFR_ONE_OF {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                *Question;
    UINT8                                   Flags;
    union {
        struct {
            UINT8                           MinValue;
            UINT8                           MaxValue;
            UINT8                           Step;
        } u8;
        struct {
            UINT16                          MinValue;
            UINT16                          MaxValue;
            UINT16                          Step;
        } u16;
        struct {
            UINT32                          MinValue;
            UINT32                          MaxValue;
            UINT32                          Step;
        } u32;
        struct {
            UINT64                          MinValue;
            UINT64                          MaxValue;
            UINT64                          Step;
        } u64;
    } data;
} EFI_IFR_ONE_OF;

// 0x06 - Creates a boolean checkbox
typedef struct _EFI_IFR_CHECKBOX {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    UINT8                                   Flags;
} EFI_IFR_CHECKBOX;

// 0x07 - Creates a number question
typedef struct _EFI_IFR_NUMERIC {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    UINT8                                   Flags;
    union {
        struct {
            UINT8                           MinValue;
            UINT8                           MaxValue;
            UINT8                           Step;
        } u8;
        struct {
            UINT16                          MinValue;
            UINT16                          MaxValue;
            UINT16                          Step;
        } u16;
        struct {
            UINT32                          MinValue;
            UINT32                          MaxValue;
            UINT32                          Step;
        } u32;
        struct {
            UINT64                          MinValue;
            UINT64                          MaxValue;
            UINT64                          Step;
        } u64;
    } data;
} EFI_IFR_NUMERIC;

// 0x08 - Creates a password question
typedef struct _EFI_IFR_PASSWORD {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    UINT16                                  MinSize;
    UINT16                                  MaxSize;
} EFI_IFR_PASSWORD;

// 0x09 - Creates a pre-defined option for a question
typedef struct _EFI_IFR_ONE_OF_OPTION {
    EFI_IFR_OP_HEADER                       Header;
    EFI_STRING_ID                           Option;
    UINT8                                   Flags;
    UINT8                                   Type;
    EFI_IFR_TYPE_VALUE                      Value;
} EFI_IFR_ONE_OF_OPTION;

// 0x0A - Creates a group of statements or questions which are conditionally invisible
typedef struct _EFI_IFR_SUPPRESS_IF {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_SUPPRESS_IF;

// 0x0B - Specifies that the statement or question is locked
typedef struct _EFI_IFR_LOCKED {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_LOCKED;

// 0x0C - Create an action button
typedef struct _EFI_IFR_ACTION {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    EFI_STRING_ID                           QuestionConfig;
} EFI_IFR_ACTION;

typedef struct _EFI_IFR_ACTION_1 {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
} EFI_IFR_ACTION_1;

// 0x0D - Create a reset or submit button on the current form
typedef struct _EFI_IFR_RESET_BUTTON {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_STATEMENT_HEADER                Statement;
    EFI_DEFAULT_ID                          DefaultId;
} EFI_IFR_RESET_BUTTON;

// 0x0E - The form set is a collection of forms that are intended to describe the pages that will be displayed to the user
typedef struct _EFI_IFR_FORM_SET {
    EFI_IFR_OP_HEADER                       Header;
    EFI_GUID                                Guid;
    EFI_STRING_ID                           FormSetTitle;
    EFI_STRING_ID                           Help;
    UINT8                                   Flags;
    EFI_GUID                                ClassGuid[];
} EFI_IFR_FORM_SET;

// 0x0F - Creates a cross-reference statement
typedef struct _EFI_IFR_REF {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    EFI_FORM_ID                             FormId;
} EFI_IFR_REF;

typedef struct _EFI_IFR_REF2 {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    EFI_FORM_ID                             FormId;
    EFI_QUESTION_ID                         QuestionId;
} EFI_IFR_REF2;

typedef struct _EFI_IFR_REF3 {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    EFI_FORM_ID                             FormId;
    EFI_QUESTION_ID                         QuestionId;
    EFI_GUID                                FormSetId;
} EFI_IFR_REF3;

typedef struct _EFI_IFR_REF4 {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    EFI_FORM_ID                             FormId;
    EFI_QUESTION_ID                         QuestionId;
    EFI_GUID                                FormSetId;
    EFI_STRING_ID                           DevicePath;
} EFI_IFR_REF4;

typedef struct _EFI_IFR_REF5 {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
} EFI_IFR_REF5;

// 0x10 - Creates a validation expression and error message for a question
typedef struct _EFI_IFR_NO_SUBMIT_IF {
    EFI_IFR_OP_HEADER                       Header;
    EFI_STRING_ID                           Error;
} EFI_IFR_NO_SUBMIT_IF;

// 0x11 - Creates a validation expression and error message for a question
typedef struct _EFI_IFR_INCONSISTENT_IF {
    EFI_IFR_OP_HEADER                       Header;
    EFI_STRING_ID                           Error;
} EFI_IFR_INCONSISTENT_IF;

// 0x12 - Push TRUE if a question’s value is equal to a 16-bit unsigned integer, otherwise FALSE
typedef struct _EFI_IFR_EQ_ID_VAL {
    EFI_IFR_OP_HEADER                       Header;
    EFI_QUESTION_ID                         QuestionId;
    UINT16                                  Value;
} EFI_IFR_EQ_ID_VAL;

// 0x13 - Push TRUE if the two questions have the same value or FALSE if they are not equal
typedef struct _EFI_IFR_EQ_ID_ID {
    EFI_IFR_OP_HEADER                       Header;
    EFI_QUESTION_ID                         QuestionId1;
    EFI_QUESTION_ID                         QuestionId2;
} EFI_IFR_EQ_ID_ID;

// 0x14 - Push TRUE if the question’s value appears in a list of unsigned integers
typedef struct _EFI_IFR_EQ_ID_VAL_LIST {
    EFI_IFR_OP_HEADER                       Header;
    EFI_QUESTION_ID                         QuestionId;
    UINT16                                  ListLength;
    UINT16                                  ValueList[1];
} EFI_IFR_EQ_ID_VAL_LIST;

// 0x15 - Pops two booleans, push TRUE if both are TRUE, otherwise push FALSE
typedef struct _EFI_IFR_AND {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_AND;

// 0x16 - Pop two Booleans, push TRUE if either is TRUE. Otherwise push FALSE
typedef struct _EFI_IFR_OR {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_OR;

// 0x17 - Pop a boolean and, if TRUE, push FALSE. If FALSE, push TRUE
typedef struct _EFI_IFR_NOT {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_NOT;

// 0x18 - Create a rule for use in a form and associate it with an identifier
typedef struct _EFI_IFR_RULE {
    EFI_IFR_OP_HEADER                       Header;
    UINT8                                   RuleId;
} EFI_IFR_RULE;

// 0x19 - Creates a group of statements or questions which are conditionally grayed-out
typedef struct _EFI_IFR_GRAY_OUT_IF {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_GRAY_OUT_IF;

// 0x1A - Create a date question
typedef struct _EFI_IFR_DATE {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    UINT8                                   Flags;
} EFI_IFR_DATE;

// 0x1B - Create a Time question
typedef struct _EFI_IFR_TIME {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    UINT8                                   Flags;
} EFI_IFR_TIME;

// 0x1C - Defines the string question
typedef struct _EFI_IFR_STRING {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    UINT8                                   MinSize;
    UINT8                                   MaxSize;
    UINT8                                   Flags;
} EFI_IFR_STRING;

// 0x1D - Mark a question for periodic refresh
typedef struct _EFI_IFR_REFRESH {
    EFI_IFR_OP_HEADER                       Header;
    UINT8                                   RefreshInterval;
} EFI_IFR_REFRESH;

// 0x1E - Disable all nested questions and expressions if the expression evaluates to TRUE
typedef struct _EFI_IFR_DISABLE_IF {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_DISABLE_IF;

// 0x1F - Creates an image for a statement or question
typedef struct _EFI_IFR_ANIMATION {
    EFI_IFR_OP_HEADER                       Header;
    EFI_ANIMATION_ID                        Id;
} EFI_IFR_ANIMATION;

// 0x20 - Convert a string on the expression stack to lower case
typedef struct _EFI_IFR_TO_LOWER {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_TO_LOWER;

// 0x21 - Convert a string on the expression stack to upper case
typedef struct _EFI_IFR_TO_UPPER {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_TO_UPPER;

// 0x22 - Pops value, compares against an array of comparison values, pushes the corresponding result value
typedef struct _EFI_IFR_MAP {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_MAP;

// 0x23 - Creates a set question using an ordered list
typedef struct _EFI_IFR_ORDERED_LIST {
    EFI_IFR_OP_HEADER                       Header;
    EFI_IFR_QUESTION_HEADER                 Question;
    UINT8                                   MaxContainers;
    UINT8                                   Flags;
} EFI_IFR_ORDERED_LIST;

// 0x24 - Creates a variable storage short-cut for linear buffer storage
typedef struct {
    EFI_IFR_OP_HEADER                       Header;
    EFI_GUID                                Guid;
    EFI_VARSTORE_ID                         VarStoreId;
    UINT16                                  Size;
    UINT8                                   Name[];
} EFI_IFR_VARSTORE;

// 0x25 - Creates a variable storage short-cut for name/value storage
typedef struct _EFI_IFR_VARSTORE_NAME_VALUE {
    EFI_IFR_OP_HEADER                       Header;
    EFI_VARSTORE_ID                         VarStoreId;
    EFI_GUID                                Guid;
} EFI_IFR_VARSTORE_NAME_VALUE;

// 0x26 - Creates a variable storage short-cut for EFI variable storage
typedef struct _EFI_IFR_VARSTORE_EFI {
    EFI_IFR_OP_HEADER                       Header;
    EFI_VARSTORE_ID                         VarStoreId;
    EFI_GUID                                Guid;
    UINT32                                  Attributes;
    UINT16                                  Size;
    UINT8                                   Name[];
} EFI_IFR_VARSTORE_EFI;

// 0x27 - Select the device which contains the variable store
typedef struct _EFI_IFR_VARSTORE_DEVICE {
    EFI_IFR_OP_HEADER                       Header;
    EFI_STRING_ID                           DevicePath;
} EFI_IFR_VARSTORE_DEVICE;

// 0x28 - Push the version of the UEFI specification to which the Forms Processor conforms
typedef struct _EFI_IFR_VERSION {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_VERSION;

// 0x29 - End of the current scope
typedef struct _EFI_IFR_END {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_END;

// 0x2A - Pop a source string and a pattern string, push TRUE if the source string matches the pattern specified by the pattern string, otherwise push FALSE
typedef struct _EFI_IFR_MATCH {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_MATCH;

// 0x2B - Return a stored value
typedef struct _EFI_IFR_GET {
    EFI_IFR_OP_HEADER                       Header;
    EFI_VARSTORE_ID                         VarStoreId;
    union {
        EFI_STRING_ID                       VarName;
        UINT16                              VarOffset;
    } VarStoreInfo;
    UINT8                                   VarStoreType;
} EFI_IFR_GET;

// 0x2C - Change a stored value
typedef struct _EFI_IFR_SET {
    EFI_IFR_OP_HEADER                       Header;
    EFI_VARSTORE_ID                         VarStoreId;
    union {
        EFI_STRING_ID                       VarName;
        UINT16                              VarOffset;
    } VarStoreInfo;
    UINT8                                   VarStoreType;
} EFI_IFR_SET;

// 0x2D - Provides a value for the current question or default
typedef struct _EFI_IFR_READ {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_READ;

// 0x2E - Change a value for the current question
typedef struct _EFI_IFR_WRITE {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_WRITE;

// 0x2F - Pop two values, compare and push TRUE if equal, FALSE if not
typedef struct _EFI_IFR_EQUAL {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_EQUAL;

// 0x30 - Pop two values, compare and push TRUE if not equal, otherwise push FALSE
typedef struct _EFI_IFR_NOT_EQUAL {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_NOT_EQUAL;

// 0x31 - Pop two values, compare, push TRUE if first is greater than the second, otherwise push FALSE
typedef struct _EFI_IFR_GREATER_THAN {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_GREATER_THAN;

// 0x32 - Pop two values, compare, push TRUE if first is greater than or equal the second, otherwise push FALSE
typedef struct _EFI_IFR_GREATER_EQUAL {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_GREATER_EQUAL;

// 0x33 - Pop two values, compare, push TRUE if the first is less than the second, otherwise push FALSE
typedef struct _EFI_IFR_LESS_THAN {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_LESS_THAN;

// 0x34 - Pop two values, compare, push TRUE if first is less than or equal to the second, otherwise push FALSE
typedef struct _EFI_IFR_LESS_EQUAL {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_LESS_EQUAL;

// 0x35 - Pops two unsigned integers, perform bitwise AND and push the result
typedef struct _EFI_IFR_BITWISE_AND {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_BITWISE_AND;

// 0x36 - Pops two unsigned integers, perform bitwise OR and push the result
typedef struct _EFI_IFR_BITWISE_OR {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_BITWISE_OR;

// 0x37 - Pop an unsigned integer, perform a bitwise NOT and push the result
typedef struct _EFI_IFR_BITWISE_NOT {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_BITWISE_NOT;

// 0x38 - Pop two unsigned integers, shift one left by the number of bits specified by the other and push the result
typedef struct _EFI_IFR_SHIFT_LEFT {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_SHIFT_LEFT;

// 0x39 - Pop two unsigned integers, shift one right by the number of bits specified by the other and push the result
typedef struct _EFI_IFR_SHIFT_RIGHT {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_SHIFT_RIGHT;

// 0x3A - Pops two unsigned integers, adds them and pushes the result
typedef struct _EFI_IFR_ADD {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_ADD;

// 0x3B - Pop two unsigned integers, subtract one from the other, push the result
typedef struct _EFI_IFR_SUBTRACT {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_SUBTRACT;

// 0x3C - Multiply one unsigned integer by another and push the result
typedef struct _EFI_IFR_MULTIPLY {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_MULTPLY;

// 0x3D - Pops two unsigned integers, divide one by the other and pushes the result
typedef struct _EFI_IFR_DIVIDE {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_DIVIDE;

// 0x3E - Pop two unsigned integers, divide one by the other and push the remainder
typedef struct _EFI_IFR_MODULO {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_MODULO;

// 0x3F - Evaluate a form rule and push its result on the expression stack
typedef struct _EFI_IFR_RULE_REF {
    EFI_IFR_OP_HEADER                       Header;
    UINT8                                   RuleId;
} EFI_IFR_RULE_REF;

// 0x40 - Push a question’s value on the expression stack
typedef struct _EFI_IFR_QUESTION_REF1 {
    EFI_IFR_OP_HEADER                       Header;
    EFI_QUESTION_ID                         QuestionId;
} EFI_IFR_QUESTION_REF1;

// 0x41 - Pop an integer from the expression stack, convert it to a question id,
//        and push the question value associated with that question id onto the expression stack
typedef struct _EFI_IFR_QUESTION_REF2 {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_QUESTION_REF2;

// 0x42 - Push an unsigned 8 integer on to the expression stack
typedef struct _EFI_IFR_UINT8 {
    EFI_IFR_OP_HEADER                       Header;
    UINT8                                   Value;
} EFI_IFR_UINT8;

// 0x43 - Push an unsigned 16 integer on to the expression stack
typedef struct _EFI_IFR_UINT16 {
    EFI_IFR_OP_HEADER                       Header;
    UINT16                                  Value;
} EFI_IFR_UINT16;

// 0x44 - Push an unsigned 32 integer on to the expression stack
typedef struct _EFI_IFR_UINT32 {
    EFI_IFR_OP_HEADER                       Header;
    UINT32                                  Value;
} EFI_IFR_UINT32;

// 0x45 - Push an unsigned 64 integer on to the expression stack
typedef struct _EFI_IFR_UINT64 {
    EFI_IFR_OP_HEADER                       Header;
    UINT64                                  Value;
} EFI_IFR_UINT64;

// 0x46 - Push a TRUE on to the expression stack
typedef struct _EFI_IFR_TRUE {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_TRUE;

// 0x47 - Push a FALSE on to the expression stack
typedef struct _EFI_IFR_FALSE {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_FALSE;

// 0x48 - Pop a value, convert to an unsigned integer, push the result
typedef struct _EFI_IFR_TO_UINT {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_TO_UINT;

// 0x49 - Pop a value, convert to a string, push the result
typedef struct _EFI_IFR_TO_STRING{
    EFI_IFR_OP_HEADER                       Header;
    UINT8                                   Format;
} EFI_IFR_TO_STRING;

// 0x4A - Pop a value, convert to Boolean and push the result
typedef struct _EFI_IFR_TO_BOOLEAN{
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_TO_BOOLEAN;

// 0x4B - Pop a string or buffer and two unsigned integers, push an extracted portion of the string or buffer
typedef struct _EFI_IFR_MID {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_MID;

// 0x4C - Pop two strings and an unsigned integer, find one string in the other and the index where found
typedef struct _EFI_IFR_FIND {
    EFI_IFR_OP_HEADER                       Header;
    UINT8                                   Format;
} EFI_IFR_FIND;

// 0x4D - Pop two strings and an unsigned integer, then push the nth section of the first string using delimiters from the second string
typedef struct _EFI_IFR_TOKEN {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_TOKEN;

// 0x4E - Push a string on the expression stack
typedef struct _EFI_IFR_STRING_REF1 {
    EFI_IFR_OP_HEADER                       Header;
    EFI_STRING_ID                           StringId;
} EFI_IFR_STRING_REF1;

// 0x4F - Pop a string identifier, push the associated string
typedef struct _EFI_IFR_STRING_REF2 {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_STRING_REF2;

// 0x50 - Pops two values and a boolean, pushes one of the values depending on the boolean
typedef struct _EFI_IFR_CONDITIONAL {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_CONDITIONAL;

// 0x51 - Pop an integer from the expression stack, convert it to a question id,
//        and push the question value associated with that question id onto the expression stack
typedef struct _EFI_IFR_QUESTION_REF3 {
  EFI_IFR_OP_HEADER                         Header;
} EFI_IFR_QUESTION_REF3;

typedef struct _EFI_IFR_QUESTION_REF3_2 {
  EFI_IFR_OP_HEADER                         Header;
  EFI_STRING_ID                             DevicePath;
} EFI_IFR_QUESTION_REF3_2;

typedef struct _EFI_IFR_QUESTION_REF3_3 {
  EFI_IFR_OP_HEADER                         Header;
  EFI_STRING_ID                             DevicePath;
  EFI_GUID                                  Guid;
} EFI_IFR_QUESTION_REF3_3;

// 0x52 - Push a zero on to the expression stack
typedef struct _EFI_IFR_ZERO {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_ZERO;

// 0x53 - Push a one on to the expression stack
typedef struct _EFI_IFR_ONE {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_ONE;

// 0x54 - Push 0xFFFFFFFFFFFFFFFF on to the expression stack
typedef struct _EFI_IFR_ONES {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_ONES;

// 0x55 - Push an Undefined to the expression stack
typedef struct _EFI_IFR_UNDEFINED {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_UNDEFINED;

// 0x56 - Pop a string or buffer, push its length
typedef struct _EFI_IFR_LENGTH {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_LENGTH;

// 0x57 - Duplicate the top value on the expression stack
typedef struct _EFI_IFR_DUP {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_DUP;

// 0x58 - Push current question’s value
typedef struct _EFI_IFR_THIS {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_THIS;

// 0x59 - Pop two strings and an unsigned integer, find the first character from one string that contains characters found in another and push its index
typedef struct _EFI_IFR_SPAN {
    EFI_IFR_OP_HEADER                       Header;
    UINT8                                   Flags;
} EFI_IFR_SPAN;

// 0x5A - Provides a value for the current question or default
typedef struct _EFI_IFR_VALUE {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_VALUE;

// 0x5B - Provides a default value for the current question
typedef struct _EFI_IFR_DEFAULT {
    EFI_IFR_OP_HEADER                       Header;
    UINT16                                  DefaultId;
    UINT8                                   Type;
    EFI_IFR_TYPE_VALUE                      Value;
} EFI_IFR_DEFAULT;

typedef struct _EFI_IFR_DEFAULT_2 {
    EFI_IFR_OP_HEADER                       Header;
    UINT16                                  DefaultId;
    UINT8                                   Type;
} EFI_IFR_DEFAULT_2;

// 0x5C - Provides a declaration for the type of default values that a question can be associated with
typedef struct _EFI_IFR_DEFAULTSTORE {
    EFI_IFR_OP_HEADER                       Header;
    EFI_STRING_ID                           DefaultName;
    UINT16                                  DefaultId;
} EFI_IFR_DEFAULTSTORE;

// 0x5D - Creates a standards map form
typedef struct _EFI_IFR_FORM_MAP_METHOD {
    EFI_STRING_ID                           MethodTitle;
    EFI_GUID                                MethodIdentifier;
} EFI_IFR_FORM_MAP_METHOD;

typedef struct _EFI_IFR_FORM_MAP {
    EFI_IFR_OP_HEADER                       Header;
    EFI_FORM_ID                             FormId;
    EFI_IFR_FORM_MAP_METHOD                 Methods[];
} EFI_IFR_FORM_MAP;

// 0x5E - Pops two buffers or strings, concatenates them and pushes the result
typedef struct _EFI_IFR_CATENATE {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_CATENATE;

// 0x5F - A GUIDed operation. This op-code serves as an extensible op-code which can be defined by the Guid value to have various functionality.
//        It should be noted that IFR browsers or scripts which cannot interpret the meaning of this GUIDed op-code will skip it
typedef struct _EFI_IFR_GUID {
    EFI_IFR_OP_HEADER                       Header;
    EFI_GUID                                Guid;
    UINT8                                   Data[]; // Optional Data Follows
} EFI_IFR_GUID;

// 0x60 - Push TRUE if the current user profile contains the specified setup access permissions
typedef struct _EFI_IFR_SECURITY {
    EFI_IFR_OP_HEADER                       Header;
    EFI_GUID                                Permissions;
} EFI_IFR_SECURITY;

// 0x61 - Specify that the current form is a modal form
typedef struct _EFI_IFR_MODAL_TAG {
    EFI_IFR_OP_HEADER                       Header;
} EFI_IFR_MODAL_TAG;

// 0x62 - Mark an Question for an asynchronous refresh
typedef struct _EFI_IFR_REFRESH_ID {
    EFI_IFR_OP_HEADER                       Header;
    EFI_GUID                                RefreshEventGroupId;
} EFI_IFR_REFRESH_ID;

// 0x63 - Creates a validation expression and warning message for a question
typedef struct _EFI_IFR_WARNING_IF {
    EFI_IFR_OP_HEADER                       Header;
    EFI_STRING_ID                           Warning;
    UINT8                                   TimeOut;
} EFI_IFR_WARNING_IF;

// 0x64 - Pop a source string and a pattern string, push TRUE if the source string matches the Regular Expression pattern specified by the pattern string, otherwise push FALSE
typedef struct _EFI_IFR_MATCH2 {
    EFI_IFR_OP_HEADER                       Header;
    EFI_GUID                                SyntaxType;
} EFI_IFR_MATCH2;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_FORMS_PACKAGE
//------------------------------------------------------------------------------
