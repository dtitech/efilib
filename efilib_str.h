//------------------------------------------------------------------------------
// @file
// EFILIB - ANSI/UTF-8/UCS-2 String functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_STR
#define _H_EFILIB_STR
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// Get length of UTF8 character in elements
// Checks NUL termination, and returns 1 on invalid or incomplete character
// [NOTICE] Expects UTF8 character, so > 0x80, or bad things happen
UINTN EFIAPI _F_CharULen(const CHAR8 * In);

// As _F_CharULen, but with max Count
// Count is max count of elements available in In that can be readed
UINTN EFIAPI _F_CharUNLen(const CHAR8 * In, UINTN Count);

// Get UTF8 encoded len from UCS2 character
static UINTN EFIAPI _F_CharW2ULen(CHAR16 In)
{
    if (In < 0x800)
        return 2;
    else
        return 3;
}

// Get UCS2 from UTF8
// Return: Count of elements readed from In
// [NOTICE] Expects UCS2 larger ASCII, so > 0x80, or bad things happen
UINTN EFIAPI _F_CharU2W(CHAR16 * Out, const CHAR8 * In);

// As _F_CharU2W, but with max Count
// Count is max count of elements available in In that can be readed
UINTN EFIAPI _F_CharUN2W(CHAR16 * Out, const CHAR8 * In, UINTN Count);

// Get UTF8 from UCS2
// Count is count of elements available in Out that can be written
// Return: Count of elements that would be written to Out
// [NOTICE] Expects UTF8 character, so > 0x80, or bad things happen
UINTN EFIAPI _F_CharW2U(CHAR8 * Out, CHAR16 In, UINTN Count);

// Get null terminated string length in characters
UINTN EFIAPI _F_StrLenA(const CHAR8 *In);
UINTN EFIAPI _F_StrLenU(const CHAR8 *In);
UINTN EFIAPI _F_StrLenW(const CHAR16 *In);

// Get length of UCS2 null terminated string converted to UTF8
UINTN EFIAPI _F_StrLenW2U(const CHAR16 *In);

// Get null terminated string length, Count is max size in elements including NUL
UINTN EFIAPI _F_StrNLenA(const CHAR8 *In, UINTN Count);
UINTN EFIAPI _F_StrNLenU(const CHAR8 *In, UINTN Count);
UINTN EFIAPI _F_StrNLenW(const CHAR16 *In, UINTN Count);

// Get length of UCS2 null terminated string converted to UTF8, Count is max size
// in clements including NUL
UINTN EFIAPI _F_StrNLenW2U(const CHAR16 *In, UINTN Count);

// Get null terminated string size in bytes
static UINTN EFIAPI _F_StrSizeA(const CHAR8 *In)
{
    return _F_StrLenA(In) + 1;
}

// Get null terminated string size in bytes
static UINTN EFIAPI _F_StrSizeW(const CHAR16 *In)
{
    return (_F_StrLenW(In) + 1) * sizeof(CHAR16);
}

// Get null terminated string size in bytes, Count is max size in elements including NUL
static UINTN EFIAPI _F_StrNSizeA(const CHAR8 *In, UINTN Count)
{
    return _F_StrNLenA(In, Count) + 1;
}

// Get null terminated string size in bytes, Count is max size in elements including NUL
static UINTN EFIAPI _F_StrNSizeW(const CHAR16 *In, UINTN Count)
{
    return (_F_StrNLenW(In, Count) + 1) * sizeof(CHAR16);
}

// Get size of UCS2 null terminated string converted to UTF8
static UINTN EFIAPI _F_StrSizeW2U(const CHAR16 *In)
{
    return _F_StrLenW2U(In) + 1;
}

// Get size of UCS2 null terminated string converted to UTF8, Count is max size in
// elements including NUL
static UINTN EFIAPI _F_StrNSizeW2U(const CHAR16 *In, UINTN Count)
{
    return _F_StrNLenW2U(In, Count) + 1;
}

//------------------------------------------------------------------------------

// Find first occurrence of character, or NULL if not found
CHAR8 * EFIAPI _F_StrChrA(const CHAR8 *In, CHAR8 Chr);
CHAR8 * EFIAPI _F_StrChrU(const CHAR8 *In, CHAR16 Chr);
CHAR16 * EFIAPI _F_StrChrW(const CHAR16 *In, CHAR16 Chr);

// Find last occurrence of character, or NULL if not found
CHAR8 * EFIAPI _F_StrRChrA(const CHAR8 *In, CHAR8 Chr);
CHAR8 * EFIAPI _F_StrRChrU(const CHAR8 *In, CHAR16 Chr);
CHAR16 * EFIAPI _F_StrRChrW(const CHAR16 *In, CHAR16 Chr);

//------------------------------------------------------------------------------

// Compare (case sensitive) two strings
int EFIAPI _F_StrCmpA(const CHAR8 *In1, const CHAR8 *In2);
int EFIAPI _F_StrCmpW(const CHAR16 *In1, const CHAR16 *In2);

// Compare (case sensitive) two strings, limit to first Len of elements
int EFIAPI _F_StrNCmpA(const CHAR8 *In1, const CHAR8 *In2, UINTN Len);
int EFIAPI _F_StrNCmpW(const CHAR16 *In1, const CHAR16 *In2, UINTN Len);

// Compare (case insensitive) two strings
// [NOTICE] Only ASCII range characters are compared insensitive
int EFIAPI _F_StrICmpA(const CHAR8 *In1, const CHAR8 *In2);
int EFIAPI _F_StrICmpW(const CHAR16 *In1, const CHAR16 *In2);

// Compare (case insensitive) two strings, limit to first Len of elements
// [NOTICE] Only ASCII range characters are compared insensitive
int EFIAPI _F_StrNICmpA(const CHAR8 *In1, const CHAR8 *In2, UINTN Len);
int EFIAPI _F_StrNICmpW(const CHAR16 *In1, const CHAR16 *In2, UINTN Len);

//------------------------------------------------------------------------------

// Duplicate string
CHAR8 * EFIAPI _F_StrDupA(const CHAR8 *In);
CHAR16 * EFIAPI _F_StrDupW(const CHAR16 *In);

//------------------------------------------------------------------------------

// Convert IN PLACE string in place to lower case
// [NOTICE] Only ASCII range characters are converted
VOID EFIAPI _F_StrLowerA(CHAR8 *In);
VOID EFIAPI _F_StrLowerW(CHAR16 *In);

// Convert IN PLACE string in place to UPPER case
// [NOTICE] Only ASCII range characters are converted
VOID EFIAPI _F_StrUpperA(CHAR8 *In);
VOID EFIAPI _F_StrUpperW(CHAR16 *In);

//------------------------------------------------------------------------------

// Copy string, Count is size of output buffer in elements including NUL
UINTN EFIAPI _F_StrCpyA(CHAR8 *Out, UINTN Count, const CHAR8 *In);
UINTN EFIAPI _F_StrCpyW(CHAR16 *Out, UINTN Count, const CHAR16 *In);

// Copy string, Count is size of output buffer in elements including NUL,
// limit copy to first Len of elements
UINTN EFIAPI _F_StrNCpyA(CHAR8 *Out, UINTN Count, const CHAR8 *In, UINTN Len);
UINTN EFIAPI _F_StrNCpyW(CHAR16 *Out, UINTN Count, const CHAR16 *In, UINTN Len);

//------------------------------------------------------------------------------

// Convert string between UCS-2/UTF8, Count is size of output buffer in elements including NUL
UINTN EFIAPI _F_StrWToU(CHAR8 *Out, UINTN Count, const CHAR16 *In);
UINTN EFIAPI _F_StrUToW(CHAR16 *Out, UINTN Count, const CHAR8 *In);

// Convert string between UCS-2/UTF8 to newly allocated buffer
CHAR8 * EFIAPI _F_StrWToUD(const CHAR16 *In);
CHAR16 * EFIAPI _F_StrUToWD(const CHAR8 *In);

//------------------------------------------------------------------------------

// Append second string to first string, Count is size of output buffer in elements including NUL
UINTN EFIAPI _F_StrCatA(CHAR8 *Str1, UINTN Count, const CHAR8 *Str2);
UINTN EFIAPI _F_StrCatW(CHAR16 *Str1, UINTN Count, const CHAR16 *Str2);

// Append second string to first string, if string is not empty separate with Sep,
// Count is size of output buffer in elements including NUL
UINTN EFIAPI _F_StrCatSA(CHAR8 *Str1, UINTN Count, CHAR8 Sep, const CHAR8 *Str2);
UINTN EFIAPI _F_StrCatSW(CHAR16 *Str1, UINTN Count, CHAR16 Sep, const CHAR16 *Str2);

// Concatenate first and second strings to newly allocated buffer
CHAR8 * EFIAPI _F_StrCatAD(const CHAR8 *Str1, const CHAR8 *Str2);
CHAR16 * EFIAPI _F_StrCatWD(const CHAR16 *Str1, const CHAR16 *Str2);

// Concatenate first and second strings to newly allocated buffer,
// if Str1 is not empty separate with Sep
CHAR8 * EFIAPI _F_StrCatSAD(const CHAR8 *Str1, CHAR8 Sep, const CHAR8 *Str2);
CHAR16 * EFIAPI _F_StrCatSWD(const CHAR16 *Str1, CHAR16 Sep, const CHAR16 *Str2);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_STR
//------------------------------------------------------------------------------
