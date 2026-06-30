//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure Keyboard Package
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_KEYBOARD_PACKAGE
#define _H_EFI_HII_KEYBOARD_PACKAGE
//------------------------------------------------------------------------------
#include <defs/efi_hii_defs.h>
//------------------------------------------------------------------------------

// Modifier values
#define EFI_NULL_MODIFIER                   0x0000
#define EFI_LEFT_CONTROL_MODIFIER           0x0001
#define EFI_RIGHT_CONTROL_MODIFIER          0x0002
#define EFI_LEFT_ALT_MODIFIER               0x0003
#define EFI_RIGHT_ALT_MODIFIER              0x0004
#define EFI_ALT_GR_MODIFIER                 0x0005
#define EFI_INSERT_MODIFIER                 0x0006
#define EFI_DELETE_MODIFIER                 0x0007
#define EFI_PAGE_DOWN_MODIFIER              0x0008
#define EFI_PAGE_UP_MODIFIER                0x0009
#define EFI_HOME_MODIFIER                   0x000A
#define EFI_END_MODIFIER                    0x000B
#define EFI_LEFT_SHIFT_MODIFIER             0x000C
#define EFI_RIGHT_SHIFT_MODIFIER            0x000D
#define EFI_CAPS_LOCK_MODIFIER              0x000E
#define EFI_NUM_LOCK_MODIFIER               0x000F
#define EFI_LEFT_ARROW_MODIFIER             0x0010
#define EFI_RIGHT_ARROW_MODIFIER            0x0011
#define EFI_DOWN_ARROW_MODIFIER             0x0012
#define EFI_UP_ARROW_MODIFIER               0x0013
#define EFI_NS_KEY_MODIFIER                 0x0014
#define EFI_NS_KEY_DEPENDENCY_MODIFIER      0x0015
#define EFI_FUNCTION_KEY_ONE_MODIFIER       0x0016
#define EFI_FUNCTION_KEY_TWO_MODIFIER       0x0017
#define EFI_FUNCTION_KEY_THREE_MODIFIER     0x0018
#define EFI_FUNCTION_KEY_FOUR_MODIFIER      0x0019
#define EFI_FUNCTION_KEY_FIVE_MODIFIER      0x001A
#define EFI_FUNCTION_KEY_SIX_MODIFIER       0x001B
#define EFI_FUNCTION_KEY_SEVEN_MODIFIER     0x001C
#define EFI_FUNCTION_KEY_EIGHT_MODIFIER     0x001D
#define EFI_FUNCTION_KEY_NINE_MODIFIER      0x001E
#define EFI_FUNCTION_KEY_TEN_MODIFIER       0x001F
#define EFI_FUNCTION_KEY_ELEVEN_MODIFIER    0x0020
#define EFI_FUNCTION_KEY_TWELVE_MODIFIER    0x0021
// Keys that have multiple control functions
#define EFI_PRINT_MODIFIER                  0x0022
#define EFI_SYS_REQUEST_MODIFIER            0x0023
#define EFI_SCROLL_LOCK_MODIFIER            0x0024
#define EFI_PAUSE_MODIFIER                  0x0025
#define EFI_BREAK_MODIFIER                  0x0026
#define EFI_LEFT_LOGO_MODIFIER              0x0027
#define EFI_RIGHT_LOGO_MODIFIER             0x0028
#define EFI_MENU_MODIFIER                   0x0029

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_HII_KEYBOARD_PACKAGE_HDR {
    EFI_HII_PACKAGE_HEADER         Header;
    UINT16                         LayoutCount;
    UINT8                          Layout[]; // Array of EFI_HII_KEYBOARD_LAYOUT
} EFI_HII_KEYBOARD_PACKAGE_HDR;

typedef enum _EFI_KEY {
    EfiKeyLCtrl, EfiKeyA0, EfiKeyLAlt, EfiKeySpaceBar, EfiKeyA2,
    EfiKeyA3, EfiKeyA4, EfiKeyRCtrl, EfiKeyLeftArrow,
    EfiKeyDownArrow, EfiKeyRightArrow, EfiKeyZero, EfiKeyPeriod,
    EfiKeyEnter, EfiKeyLShift, EfiKeyB0, EfiKeyB1, EfiKeyB2,
    EfiKeyB3, EfiKeyB4, EfiKeyB5, EfiKeyB6, EfiKeyB7, EfiKeyB8,
    EfiKeyB9, EfiKeyB10, EfiKeyRShift, EfiKeyUpArrow, EfiKeyOne,
    EfiKeyTwo, EfiKeyThree, EfiKeyCapsLock, EfiKeyC1, EfiKeyC2,
    EfiKeyC3, EfiKeyC4, EfiKeyC5, EfiKeyC6, EfiKeyC7, EfiKeyC8,
    EfiKeyC9, EfiKeyC10, EfiKeyC11, EfiKeyC12, EfiKeyFour,
    EfiKeyFive, EfiKeySix, EfiKeyPlus, EfiKeyTab, EfiKeyD1,
    EfiKeyD2, EfiKeyD3, EfiKeyD4, EfiKeyD5, EfiKeyD6, EfiKeyD7,
    EfiKeyD8, EfiKeyD9, EfiKeyD10, EfiKeyD11, EfiKeyD12, EfiKeyD13,
    EfiKeyDel, EfiKeyEnd, EfiKeyPgDn, EfiKeySeven, EfiKeyEight,
    EfiKeyNine, EfiKeyE0, EfiKeyE1, EfiKeyE2, EfiKeyE3, EfiKeyE4,
    EfiKeyE5, EfiKeyE6, EfiKeyE7, EfiKeyE8, EfiKeyE9, EfiKeyE10,
    EfiKeyE11, EfiKeyE12, EfiKeyBackSpace, EfiKeyIns, EfiKeyHome,
    EfiKeyPgUp, EfiKeyNLck, EfiKeySlash, EfiKeyAsterisk,
    EfiKeyMinus, EfiKeyEsc, EfiKeyF1, EfiKeyF2, EfiKeyF3, EfiKeyF4,
    EfiKeyF5, EfiKeyF6, EfiKeyF7, EfiKeyF8, EfiKeyF9, EfiKeyF10,
    EfiKeyF11, EfiKeyF12, EfiKeyPrint, EfiKeySLck, EfiKeyPause,
    EfiKeyIntl0, EfiKeyIntl1, EfiKeyIntl2, EfiKeyIntl3,
    EfiKeyIntl4, EfiKeyIntl5, EfiKeyIntl6, EfiKeyIntl7,
    EfiKeyIntl8, EfiKeyIntl9
} EFI_KEY;

typedef struct _EFI_KEY_DESCRIPTOR {
    EFI_KEY                                 Key;
    CHAR16                                  Unicode;
    CHAR16                                  ShiftedUnicode;
    CHAR16                                  AltGrUnicode;
    CHAR16                                  ShiftedAltGrUnicode;
    UINT16                                  Modifier;
    UINT16                                  AffectedAttribute;
} EFI_KEY_DESCRIPTOR;

typedef struct _EFI_HII_KEYBOARD_LAYOUT {
    UINT16                                  LayoutLength;
    EFI_GUID                                Guid;
    UINT32                                  LayoutDescriptorStringOffset;
    UINT8                                   DescriptorCount;
    EFI_KEY_DESCRIPTOR                      Descriptors[];
} EFI_HII_KEYBOARD_LAYOUT;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_KEYBOARD_PACKAGE
//------------------------------------------------------------------------------
