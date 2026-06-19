//------------------------------------------------------------------------------
// @file
// EFILIB - ANSI/UCS-2 String formating functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_FMT
#define _H_EFILIB_FMT
//------------------------------------------------------------------------------
#include <efilib_fmt_def.h>
//------------------------------------------------------------------------------
//
// [flags]:
// '-'   
//       The field is left justified.  If not flag is not specified, then the
//       field is right justified.
// 
// ' '   
//       Prefix a space character to a number. Only valid for types X, x and d.
// 
// '+'   
//       Prefix a plus character to a number. Only valid for types X, x and d.
//       If both space and + are specified, then space is ignored.
// 
// '0'   
//       Pad with 0 characters to the left of a number. Only valid for types
//       X, x, and d.
// 
// ','   (TODO, accepted but not working)
//       Place a comma every 3rd digit of the number. Only valid for type d.
//       If 0 is also specified, then 0 is ignored.
// 
// 'z'
//       The number being printed is size SIZE_T. Only valid for types X, x and d.
// 
// 'hh', 'I8'
//       The number being printed is size UINT8. Only valid for types X, x and d.
// 
// 'h', 'I16'
//       The number being printed is size UINT16. Only valid for types X, x and d.
// 
// 'l', 'I32'
//       The number being printed is size UINT32. Only valid for types X, x and d.
// 
// 'll', 'I64'
//       The number being printed is size UINT64. Only valid for types X, x and d.
//       If no 'h', 'l', 'll', or 'Ixx' is prefixed, then UINTN is assumed.
// 
// NOTE: All invalid flags are ignored.
//
// [width]:
// '*'   
//       The width of the field is specified by a UINTN argument in the
//       argument list.
// number
//       The number specified as a decimal value represents the width of
//       the field.
// 
// NOTE: If [width] is not specified, then a field width of 0 is assumed.
//
// [.precision]:
// '*'
//       The precision of the field is specified by a UINTN argument in the
//       argument list.
// number
//       The number specified as a decimal value represents the precision of
//       the field.
// 
// NOTE: If [.precision] is not specified, then a precision of 0 is assumed.
//
// type:
// '%'
//       Print a %%.
// 
// 'c'
//       The argument is a Unicode character.  ASCII characters can be printed
//       using this type too by making sure bits 8..15 of the argument are set to 0.
// 
// 'x', 'X'
//       The argument is an unsigned hexadecimal number. 'x' for lower case, and
//       'X' for upper case.
// 
// 'd'
//       The argument is a signed decimal number. If the flag 'L' is not specified,
//       then the argument is assumed to be size int.
// 
// 'u'
//       The argument is a unsigned decimal number. If the flag 'L' is not specified,
//       then the argument is assumed to be size int.
// 
// 'p', 'P'
//       The argument is a pointer that is a (VOID *), and it is printed as an
//       unsigned hexadecimal number. 'p' for lower case, and 'X' for upper case.
// 
// 'a'
//       The argument is a pointer to an ASCII string.
// 
// 's'
//       THe argument is a pointer to compatible string, ANSI for ANSI, Unicode for
//       Unicode.
// 
// 'S'
//       The argument is a pointer to a Unicode string.
// 
// 'g', 'G'
//       The argument is a pointer to a GUID structure. The GUID is printed
//       in the format XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX. 'g' for lower case and
//       'G' for upper case.
//       (standardised form is in lower case)
// 
// 't'
//       The argument is a pointer to an EFI_TIME structure. The time and
//       date are printed in the format "mm/dd/yyyy hh:mm" where mm is the
//       month zero padded, dd is the day zero padded, yyyy is the year zero
//       padded, hh is the hour zero padded, and mm is minutes zero padded.
// 
// 'r'
//       The argument is a RETURN_STATUS value. This value is converted to a human
//       readable short description.
//
// 'R'
//       The argument is a RETURN_STATUS value. This value is converted to textual
//       C definition name of the status code.
//
// 'D'
//       The argument is pointer to an EFI_DEVICE_PATH_PROTOCOL structure.
//       The Device Path is printed in human readable format with shortcuts enabled.
//

//
// [Out]
//       Output buffer will always be NUL terminated if not NULL, Count > 0 and Return >= 0
// [Count]
//       Capacity of buffer in count of elements, including NUL
// [Format]
//       See above
// [VA]
//       Variable argument list, it will be spent, so do not reuse
// [Return]
//       If positive is count of elements that was or would be produced, not including NUL
//       If negative is index of input element where error has been encountered
//
SINTN EFIAPI _F_StrFormatVA(CHAR8 *Out, UINTN Count, const CHAR8 *Format, VA_LIST VA);
SINTN EFIAPI _F_StrFormatVW(CHAR16 *Out, UINTN Count, const CHAR16 *Format, VA_LIST VA);

//
// Same as above except Output will be put to a newly allocated buffer presented as Return
//
CHAR8 * EFIAPI _F_StrFormatVDA(const CHAR8 *Format, VA_LIST VA);
CHAR16 * EFIAPI _F_StrFormatVDW(const CHAR16 *Format, VA_LIST VA);

//
// Same as above, but Output will be prefixed by string contained in In
//
CHAR8 * EFIAPI _F_StrCatFormatVDA(const CHAR8 * In, const CHAR8 *Format, VA_LIST VA);
CHAR16 * EFIAPI _F_StrCatFormatVDW(const CHAR16 * In, const CHAR16 *Format, VA_LIST VA);

//
// [Out]
//       Output buffer will be NUL terminated if not NULL, Count > 0 and Return >= 0
// [Count]
//       Capacity of buffer in count of elements, including NUL
// [Format]
//       See above
// [...]
//       Variable arguments
// [Return]
//       If positive is count of elements that was or would be produced, not including NUL
//       If negative is index of input element where error has been encountered
//
SINTN EFIAPI _F_StrFormatA(CHAR8 *Out, UINTN Count, const CHAR8 *Format, ...);
SINTN EFIAPI _F_StrFormatW(CHAR16 *Out, UINTN Count, const CHAR16 *Format, ...);

//
// Same as above except Output will be put to a newly allocated buffer presented as Return
//
CHAR8 * EFIAPI _F_StrFormatDA(const CHAR8 *Format, ...);
CHAR16 * EFIAPI _F_StrFormatDW(const CHAR16 *Format, ...);

//
// Same as above, but Output will be prefixed by string contained in In
//
CHAR8 * EFIAPI _F_StrCatFormatDA(const CHAR8 * In, const CHAR8 *Format, ...);
CHAR16 * EFIAPI _F_StrCatFormatDW(const CHAR16 * In, const CHAR16 *Format, ...);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_FMT
//------------------------------------------------------------------------------
