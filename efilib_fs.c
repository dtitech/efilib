//------------------------------------------------------------------------------
// @file
// Filesystem functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_fs.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
#include <efilib_mem.h>
#include <efilib_str.h>
#include <efilib_devpath.h>
#include <protocol/efi_simple_file_system.h>
//------------------------------------------------------------------------------

const EFI_GUID gEfiSimpleFileSystemProtocolGuid  = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
const EFI_GUID gEfiFileInfoIdGuid                = EFI_FILE_INFO_ID;
const EFI_GUID gEfiFileSystemInfoIdGuid          = EFI_FILE_SYSTEM_INFO_ID;
const EFI_GUID gEfiFileSystemVolumeLabelIdGuid   = EFI_FILE_SYSTEM_VOLUME_LABEL_ID;

//------------------------------------------------------------------------------

#define FS_RW_BlockSize         524288

//------------------------------------------------------------------------------

EFI_FILE_PROTOCOL * EFIAPI _F_FS_OpenVolumeRootByHandle(EFI_HANDLE DeviceHandle, EFI_STATUS * Status)
{
    EFI_STATUS                        i_Ret;
    EFI_FILE_PROTOCOL               * i_File     = NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL * i_Vol;

    i_Ret = gBS->HandleProtocol(DeviceHandle, (EFI_GUID *)(&gEfiSimpleFileSystemProtocolGuid), (VOID **)&i_Vol);
    if (!EFI_ERROR(i_Ret))
        i_Ret = i_Vol->OpenVolume(i_Vol, &i_File);

    if (Status)
        *Status = i_Ret;

    return (EFI_ERROR(i_Ret)) ? NULL : i_File;
}

//------------------------------------------------------------------------------

SINTN EFIAPI _F_FS_GetPathFromDevPathU(CHAR8 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    BOOLEAN        i_Err     = FALSE;
    CHAR8        * i_Out     = Out;
    CHAR8        * i_OEnd    = (i_Out + Count);
    const BYTE   * i_Buffer  = (BYTE *)DevicePath;
    CHAR16         i_Last    = 0;
    UINTN          i_TLen    = 0;

    for (;;)
    {
        EFI_FILEPATH_DEVICE_PATH * i_Node = (EFI_FILEPATH_DEVICE_PATH *)i_Buffer;
        const UINTN i_NodeLen = i_Node->Length;

        if (i_NodeLen < 4)
        {
            i_Err = TRUE;
            break;
        }
        i_TLen += i_NodeLen;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
        {
            i_Err = TRUE;
            break;
        }
        i_Buffer += i_Node->Length;

        if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;

        const CHAR16 *i_Path = (CHAR16 *)i_Node->PathName;
        if ((i_Node->Type == EFI_MEDIA_DEVICE_PATH_TYPE) &&
            (i_Node->SubType == EFI_DEVICE_PATH_SUBTYPE_FILE_PATH) &&
            (i_NodeLen > (sizeof(EFI_FILEPATH_DEVICE_PATH) + sizeof(CHAR16))) &&
            (*i_Path))
        {
            const UINTN i_PathLen = (i_NodeLen - sizeof(EFI_FILEPATH_DEVICE_PATH)) / sizeof(CHAR16);
            const CHAR16 *i_PathEnd = i_Path + i_PathLen;

            if (i_Out > Out)
            {
                if ((i_Last != 0x5C) && (*i_Path != 0x5C))
                {
                    if (i_Out + 1 < i_OEnd)
                        *i_Out = 0x5C;
                    i_Out++;
                }
                else if ((i_Last == 0x5C) && (*i_Path == 0x5C))
                    i_Path++;
            }

            i_Last = 0;
            while ((i_Path < i_PathEnd) && (*i_Path))
            {
                if (*i_Path <= 0x80)
                {
                    if (i_Out + 1 < i_OEnd)
                        *i_Out = (CHAR8)*i_Path;
                    i_Out++;
                }
                else if (i_Out + 1 < i_OEnd)
                {
                    const UINTN i_Count = i_OEnd - (i_Out + 1);
                    i_Out += _F_CharW2U(i_Out, *i_Path, i_Count);
                }
                else
                    i_Out += _F_CharW2ULen(*i_Path);
                i_Last = *i_Path;
                i_Path++;
            }
        }
    }

    if (i_Out < i_OEnd)
        *i_Out = 0;
    else if (Out < i_OEnd)
        *(i_OEnd - 1) = 0;

    return (!i_Err) ? (i_Out - Out) : -1;
}

SINTN EFIAPI _F_FS_GetPathFromDevPathW(CHAR16 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    BOOLEAN        i_Err     = FALSE;
    CHAR16       * i_Out     = Out;
    CHAR16       * i_OEnd    = (i_Out + Count);
    const BYTE   * i_Buffer  = (BYTE *)DevicePath;
    CHAR16         i_Last    = 0;
    UINTN          i_TLen    = 0;

    for (;;)
    {
        EFI_FILEPATH_DEVICE_PATH * i_Node = (EFI_FILEPATH_DEVICE_PATH *)i_Buffer;
        const UINTN i_NodeLen = i_Node->Length;

        if (i_NodeLen < 4)
        {
            i_Err = TRUE;
            break;
        }
        i_TLen += i_NodeLen;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
        {
            i_Err = TRUE;
            break;
        }
        i_Buffer += i_Node->Length;

        if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;

        const CHAR16 *i_Path = (CHAR16 *)i_Node->PathName;
        if ((i_Node->Type == EFI_MEDIA_DEVICE_PATH_TYPE) &&
            (i_Node->SubType == EFI_DEVICE_PATH_SUBTYPE_FILE_PATH) &&
            (i_NodeLen > (sizeof(EFI_FILEPATH_DEVICE_PATH) + sizeof(CHAR16))) &&
            (*i_Path))
        {
            const UINTN i_PathLen = (i_NodeLen - sizeof(EFI_FILEPATH_DEVICE_PATH)) / sizeof(CHAR16);
            const CHAR16 *i_PathEnd = i_Path + i_PathLen;

            if (i_Out > Out)
            {
                if ((i_Last != 0x5C) && (*i_Path != 0x5C))
                {
                    if (i_Out + 1 < i_OEnd)
                        *i_Out = 0x5C;
                    i_Out++;
                }
                else if ((i_Last == 0x5C) && (*i_Path == 0x5C))
                    i_Path++;
            }

            i_Last = 0;
            while ((i_Path < i_PathEnd) && (*i_Path))
            {
                if (i_Out + 1 < i_OEnd)
                    *i_Out = *i_Path;
                i_Last = *i_Path;
                i_Path++;
                i_Out++;
            }
        }
    }

    if (i_Out < i_OEnd)
        *i_Out = 0;
    else if (Out < i_OEnd)
        *(i_OEnd - 1) = 0;

    return (!i_Err) ? (i_Out - Out) : -1;
}

CHAR8 * EFIAPI _F_FS_GetPathFromDevPathDU(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    const SINTN i_Sz = _F_FS_GetPathFromDevPathU(NULL, 0, DevicePath);
    if (i_Sz > 0)
    {
        CHAR8 * i_Out = _F_AllocatePool(i_Sz + 1);
        if (i_Out)
        {
            const SINTN i_Len = _F_FS_GetPathFromDevPathU(i_Out, i_Sz + 1, DevicePath);
            if (i_Len == i_Sz)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

CHAR16 * EFIAPI _F_FS_GetPathFromDevPathDW(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    const SINTN i_Sz = _F_FS_GetPathFromDevPathW(NULL, 0, DevicePath);
    if (i_Sz > 0)
    {
        CHAR16 * i_Out = _F_AllocatePool((i_Sz + 1) * sizeof(CHAR16));
        if (i_Out)
        {
            const SINTN i_Len = _F_FS_GetPathFromDevPathW(i_Out, i_Sz + 1, DevicePath);
            if (i_Len == i_Sz)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_FS_GetDirPathA(CHAR8 * Out, UINTN Count, const CHAR8 * Path)
{
    const CHAR8 * i_LastSep = _F_StrRChrA(Path, 0x5C);
    if ((i_LastSep == NULL) || (i_LastSep == Path))
    {
      if ((Out) && (Count > 0))
        *Out = 0;

      return 0;
    }

    const UINTN i_Len = i_LastSep - Path;
    if ((Out) && (Count > 0))
    {
      const UINTN i_CpyLen = (i_Len + 1 < Count) ? i_Len : Count - 1;

      if (i_CpyLen > 0)
          memcpy(Out, Path, i_CpyLen);

      *(Out + i_CpyLen) = 0;
    }

    return i_Len;
}

UINTN EFIAPI _F_FS_GetDirPathW(CHAR16 * Out, UINTN Count, const CHAR16 * Path)
{
    const CHAR16 * i_LastSep = _F_StrRChrW(Path, 0x5C);
    if ((i_LastSep == NULL) || (i_LastSep == Path))
    {
      if ((Out) && (Count > 0))
        *Out = 0;

      return 0;
    }

    const UINTN i_Len = i_LastSep - Path;
    if ((Out) && (Count > 0))
    {
      const UINTN i_CpyLen = (i_Len + 1 < Count) ? i_Len : Count - 1;

      if (i_CpyLen > 0)
          memcpy(Out, Path, i_CpyLen * sizeof(CHAR16));

      *(Out + i_CpyLen) = 0;
    }

    return i_Len;
}

CHAR8 * EFIAPI _F_FS_GetDirPathDA(const CHAR8 * Path)
{
    const UINTN i_Sz = _F_FS_GetDirPathA(NULL, 0, Path);

    if (i_Sz > 0)
    {
        CHAR8 * i_Out = _F_AllocatePool(i_Sz + 1);
        if (i_Out)
        {
            const UINTN i_Len = _F_FS_GetDirPathA(i_Out, i_Sz + 1, Path);
            if (i_Len == i_Sz)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

CHAR16 * EFIAPI _F_FS_GetDirPathDW(const CHAR16 * Path)
{
    const UINTN i_Sz = _F_FS_GetDirPathW(NULL, 0, Path);

    if (i_Sz > 0)
    {
        CHAR16 * i_Out = _F_AllocatePool((i_Sz + 1) * sizeof(CHAR16));
        if (i_Out)
        {
            const UINTN i_Len = _F_FS_GetDirPathW(i_Out, i_Sz + 1, Path);
            if (i_Len == i_Sz)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_FS_GetBaseNameA(CHAR8 * Out, UINTN Count, const CHAR8 * Path)
{
    const CHAR8 * i_LastSep = _F_StrRChrA(Path, 0x5C);
    const CHAR8 * i_BaseName = (i_LastSep) ? i_LastSep + 1 : Path;
    const UINTN i_Len = _F_StrLenA(i_BaseName);
    if ((Out) && (Count > 0))
    {
      const UINTN i_CpyLen = (i_Len + 1 < Count) ? i_Len : Count - 1;

      if (i_CpyLen > 0)
          memcpy(Out, i_BaseName, i_CpyLen);

      *(Out + i_CpyLen) = 0;
    }

    return i_Len;
}

UINTN EFIAPI _F_FS_GetBaseNameW(CHAR16 * Out, UINTN Count, const CHAR16 * Path)
{
    const CHAR16 * i_LastSep = _F_StrRChrW(Path, 0x5C);
    const CHAR16 * i_BaseName = (i_LastSep) ? i_LastSep + 1 : Path;
    const UINTN i_Len = _F_StrLenW(i_BaseName);
    if ((Out) && (Count > 0))
    {
      const UINTN i_CpyLen = (i_Len + 1 < Count) ? i_Len : Count - 1;

      if (i_CpyLen > 0)
          memcpy(Out, i_BaseName, i_CpyLen * sizeof(CHAR16));

      *(Out + i_CpyLen) = 0;
    }

    return i_Len;
}

CHAR8 * EFIAPI _F_FS_GetBaseNameDA(const CHAR8 * Path)
{
    const UINTN i_Sz = _F_FS_GetBaseNameA(NULL, 0, Path);

    if (i_Sz > 0)
    {
        CHAR8 * i_Out = _F_AllocatePool(i_Sz + 1);
        if (i_Out)
        {
            const UINTN i_Len = _F_FS_GetBaseNameA(i_Out, i_Sz + 1, Path);
            if (i_Len == i_Sz)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

CHAR16 * EFIAPI _F_FS_GetBaseNameDW(const CHAR16 * Path)
{
    const UINTN i_Sz = _F_FS_GetBaseNameW(NULL, 0, Path);

    if (i_Sz > 0)
    {
        CHAR16 * i_Out = _F_AllocatePool((i_Sz + 1) * sizeof(CHAR16));
        if (i_Out)
        {
            const UINTN i_Len = _F_FS_GetBaseNameW(i_Out, i_Sz + 1, Path);
            if (i_Len == i_Sz)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_FS_ConcatPathA(CHAR8 * Out, UINTN Count, const CHAR8 * Path1, const CHAR8 * Path2)
{
    UINTN i_Len1 = 0;
    UINTN i_Len2 = 0;

    if ((Path1) && (*Path1))
    {
        i_Len1 = _F_StrLenA(Path1);
        if (Path1[i_Len1 - 1] == 0x5C)
            i_Len1--;
    }

    if ((Path2) && (*Path2))
    {
        if (*Path2 == 0x5C)
            Path2++;
        i_Len2 = _F_StrLenA(Path2);
    }

    if ((i_Len1) && (i_Len2))
    {
        UINTN i_MaxLen = Count - 1;

        if ((Out == NULL) || (Count == 0))
            return i_Len1 + i_Len2 + 1;

        UINTN i_CpyLen = (i_Len1 < i_MaxLen) ? i_Len1 : i_MaxLen;
        if (i_CpyLen)
        {
            memcpy(Out, Path1, i_CpyLen);
            Out += i_CpyLen;
            i_MaxLen -= i_CpyLen;

            if (i_MaxLen)
            {
                *Out = 0x5C;
                Out++;
                i_MaxLen--;

                i_CpyLen = (i_Len2 < i_MaxLen) ? i_Len2 : i_MaxLen;
                if (i_MaxLen)
                {
                    memcpy(Out, Path2, i_CpyLen);
                    Out += i_CpyLen;
                }
            }
        }

        *Out = 0;
        return i_Len1 + i_Len2 + 1;
    }
    else if (i_Len1)
    {
        if ((Out == NULL) || (Count == 0))
            return i_Len1;

        return _F_StrNCpyA(Out, Count, Path1, i_Len1);
    }
    else if (i_Len2)
    {
        if ((Out == NULL) || (Count == 0))
            return i_Len2;

        return _F_StrNCpyA(Out, Count, Path2, i_Len2);
    }

    return 0;
}

UINTN EFIAPI _F_FS_ConcatPathW(CHAR16 * Out, UINTN Count, const CHAR16 * Path1, const CHAR16 * Path2)
{
    UINTN i_Len1 = 0;
    UINTN i_Len2 = 0;

    if ((Path1) && (*Path1))
    {
        i_Len1 = _F_StrLenW(Path1);
        if (Path1[i_Len1 - 1] == 0x5C)
            i_Len1--;
    }

    if ((Path2) && (*Path2))
    {
        if (*Path2 == 0x5C)
            Path2++;
        i_Len2 = _F_StrLenW(Path2);
    }

    if ((i_Len1) && (i_Len2))
    {
        UINTN i_MaxLen = Count - 1;

        if ((Out == NULL) || (Count == 0))
            return i_Len1 + i_Len2 + 1;

        UINTN i_CpyLen = (i_Len1 < i_MaxLen) ? i_Len1 : i_MaxLen;
        if (i_CpyLen)
        {
            memcpy(Out, Path1, i_CpyLen * sizeof(CHAR16));
            Out += i_CpyLen;
            i_MaxLen -= i_CpyLen;

            if (i_MaxLen)
            {
                *Out = 0x5C;
                Out++;
                i_MaxLen--;

                i_CpyLen = (i_Len2 < i_MaxLen) ? i_Len2 : i_MaxLen;
                if (i_MaxLen)
                {
                    memcpy(Out, Path2, i_CpyLen * sizeof(CHAR16));
                    Out += i_CpyLen;
                }
            }
        }

        *Out = 0;
        return i_Len1 + i_Len2 + 1;
    }
    else if (i_Len1)
    {
        if ((Out == NULL) || (Count == 0))
            return i_Len1;

        return _F_StrNCpyW(Out, Count, Path1, i_Len1);
    }
    else if (i_Len2)
    {
        if ((Out == NULL) || (Count == 0))
            return i_Len2;

        return _F_StrNCpyW(Out, Count, Path2, i_Len2);
    }

    return 0;
}

CHAR8 * EFIAPI _F_FS_ConcatPathDA(const CHAR8 * Path1, const CHAR8 * Path2)
{
    const UINTN i_Sz = _F_FS_ConcatPathA(NULL, 0, Path1, Path2);

    if (i_Sz > 0)
    {
        CHAR8 * i_Out = _F_AllocatePool(i_Sz + 1);
        if (i_Out)
        {
            const UINTN i_Len = _F_FS_ConcatPathA(i_Out, i_Sz + 1, Path1, Path2);
            if (i_Len == i_Sz)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

CHAR16 * EFIAPI _F_FS_ConcatPathDW(const CHAR16 * Path1, const CHAR16 * Path2)
{
    const UINTN i_Sz = _F_FS_ConcatPathW(NULL, 0, Path1, Path2);

    if (i_Sz > 0)
    {
        CHAR16 * i_Out = _F_AllocatePool((i_Sz + 1) * sizeof(CHAR16));
        if (i_Out)
        {
            const UINTN i_Len = _F_FS_ConcatPathW(i_Out, i_Sz + 1, Path1, Path2);
            if (i_Len == i_Sz)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

//------------------------------------------------------------------------------

BOOLEAN EFIAPI _F_FS_BaseNameHasExtA(CONST CHAR8 * Path)
{
    BOOLEAN i_Ret = FALSE;

    for (; *Path; Path++)
    {
        switch (*Path)
        {
            case 0x2E: // '.'
                i_Ret = TRUE;
                break;
            case 0x5C: // '\'
                i_Ret = FALSE;
                break;
        }
    }

    return i_Ret;
}

BOOLEAN EFIAPI _F_FS_BaseNameHasExtW(CONST CHAR16 * Path)
{
    BOOLEAN i_Ret = FALSE;

    for (; *Path; Path++)
    {
        switch (*Path)
        {
            case 0x2E: // '.'
                i_Ret = TRUE;
                break;
            case 0x5C: // '\'
                i_Ret = FALSE;
                break;
        }
    }

    return i_Ret;
}

//------------------------------------------------------------------------------
// Shared File/Directory operations
//------------------------------------------------------------------------------

static UINTN FS_CalcCopyBufferSize(UINT64 Size, UINTN BufferSize)
{
    if (BufferSize > 0)
        return ((BufferSize + 4095) / 4096) * 4096;

    if (Size > 16777216)
        return 131072;
    if ((Size > 1048576) || (Size == 0))
        return 32768;
    return 4096;
}

static EFI_STATUS EFIAPI FS_GetInfo(EFI_FILE_PROTOCOL * Handle, EFI_GUID * InformationType, VOID ** Info)
{
    EFI_STATUS     i_Ret;
    UINTN          i_InfoSize  = 0;
    VOID         * i_Info      = NULL;

    *Info = NULL;

    i_Ret = Handle->GetInfo(Handle, InformationType, &i_InfoSize, i_Info);
    if (i_Ret == EFI_BUFFER_TOO_SMALL)
    {
        i_Info = _F_AllocatePool(i_InfoSize);
        if (i_Info == NULL)
            return EFI_OUT_OF_RESOURCES;

        i_Ret = Handle->GetInfo(Handle, InformationType, &i_InfoSize, i_Info);
        if (i_Ret == EFI_SUCCESS)
        {
            *Info = i_Info;
            return EFI_SUCCESS;
        }

        _F_FreePool(i_Info);
    }

    return i_Ret;
}

//------------------------------------------------------------------------------

SINT64 EFIAPI _F_FS_GetAttr(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, EFI_STATUS * Status)
{
    SINT64              i_Attr    = -1;
    EFI_STATUS          i_Ret;
    EFI_FILE_PROTOCOL * i_Handle;
    EFI_FILE_INFO     * i_FI;

    i_Ret = Dir->Open(Dir, &i_Handle, (CHAR16 *)FileName, EFI_FILE_MODE_READ, 0);
    if (!EFI_ERROR(i_Ret))
    {
        i_Ret = FS_GetInfo(i_Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (VOID **)&i_FI);
        if (!EFI_ERROR(i_Ret))
        {
            i_Attr = i_FI->Attribute;
            _F_FreePool(i_FI);
        }
    }

    if (Status)
        *Status = i_Ret;

    return i_Attr;
}

//------------------------------------------------------------------------------

EFI_FILE_PROTOCOL * EFIAPI _F_FS_Open(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, UINT64 Mode, UINT64 Attr, EFI_STATUS * Status)
{
    EFI_STATUS          i_Ret;
    EFI_FILE_PROTOCOL * i_Handle;

    i_Ret = Dir->Open(Dir, &i_Handle, (CHAR16 *)FileName, Mode, Attr);
    if (Status)
        *Status = i_Ret;

    return (EFI_ERROR(i_Ret)) ? NULL : i_Handle;
}

EFI_STATUS EFIAPI _F_FS_Rename(EFI_FILE_PROTOCOL * Handle, const CHAR16 * FileName)
{
    EFI_STATUS          i_Ret;
    const UINTN         i_FNSz         = (_F_StrLenW(FileName) + 1) * sizeof(CHAR16);
    EFI_FILE_INFO     * i_FIOld;
    EFI_FILE_INFO     * i_FINew;

    i_Ret = FS_GetInfo(Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (VOID **)&i_FIOld);
    if (EFI_ERROR(i_Ret))
        return i_Ret;

    i_FINew = _F_AllocatePool(sizeof(EFI_FILE_INFO) + i_FNSz);
    if (i_FINew)
    {
        memcpy(i_FINew, i_FIOld, sizeof(EFI_FILE_INFO));
        i_FINew->Size = sizeof(EFI_FILE_INFO) + i_FNSz;
        memcpy(i_FINew->FileName, FileName, i_FNSz);

        i_Ret = Handle->SetInfo(Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (UINTN)i_FINew->Size, i_FINew);

        _F_FreePool(i_FINew);
    }
    else
        i_Ret = EFI_OUT_OF_RESOURCES;

    _F_FreePool(i_FIOld);
    return i_Ret;
}

EFI_FILE_INFO * EFIAPI _F_FS_GetFileInfo(EFI_FILE_PROTOCOL * Handle, EFI_STATUS * Status)
{
    EFI_STATUS          i_Ret;
    EFI_FILE_INFO     * i_FI;

    i_Ret = FS_GetInfo(Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (VOID **)&i_FI);
    if (Status)
        *Status = i_Ret;

    return (!EFI_ERROR(i_Ret)) ? i_FI : NULL;
}

EFI_FILE_SYSTEM_INFO * EFIAPI _F_FS_GetSystemInfo(EFI_FILE_PROTOCOL * Handle, EFI_STATUS * Status)
{
    EFI_STATUS               i_Ret;
    EFI_FILE_SYSTEM_INFO   * i_SI;

    i_Ret = FS_GetInfo(Handle, (EFI_GUID *)&gEfiFileSystemInfoIdGuid, (VOID **)&i_SI);
    if (Status)
        *Status = i_Ret;

    return (!EFI_ERROR(i_Ret)) ? i_SI : NULL;
}

CHAR16 * EFIAPI _F_FS_GetVolumeLabel(EFI_FILE_PROTOCOL * Handle, EFI_STATUS * Status)
{
    EFI_STATUS     i_Ret;
    CHAR16       * i_VL;

    i_Ret = FS_GetInfo(Handle, (EFI_GUID *)&gEfiFileSystemInfoIdGuid, (VOID **)&i_VL);
    if (Status)
        *Status = i_Ret;

    return (!EFI_ERROR(i_Ret)) ? i_VL : NULL;
}

EFI_STATUS EFIAPI _F_FS_SetVolumeLabel(EFI_FILE_PROTOCOL * Handle, CHAR16 * VolumeLabel)
{
    return Handle->SetInfo(Handle, (EFI_GUID *)&gEfiFileSystemVolumeLabelIdGuid, _F_StrLenW(VolumeLabel) + 1, VolumeLabel);
}

//------------------------------------------------------------------------------
// File specific operations
//------------------------------------------------------------------------------

SINTN EFIAPI _F_FS_FileRead(EFI_FILE_PROTOCOL * Handle, VOID * Buffer, UINTN Size, EFI_STATUS * Status)
{
    EFI_STATUS     i_Ret;
    UINTN          i_Size    = Size;

    i_Ret = Handle->Read(Handle, &i_Size, Buffer);
    if (Status)
        *Status = i_Ret;
    if (EFI_ERROR(i_Ret))
        return -1;

    return (SINTN)i_Size;
}

SINTN EFIAPI _F_FS_FileWrite(EFI_FILE_PROTOCOL * Handle, VOID * Buffer, UINTN Size, EFI_STATUS * Status)
{
    EFI_STATUS     i_Ret;
    UINTN          i_Size    = Size;

    i_Ret = Handle->Write(Handle, &i_Size, Buffer);
    if (Status)
        *Status = i_Ret;
    if (EFI_ERROR(i_Ret))
        return -1;

    return (SINTN)i_Size;
}

SINT64 EFIAPI _F_FS_FileCopy(EFI_FILE_PROTOCOL * SrcHandle, EFI_FILE_PROTOCOL * DstHandle, UINT64 Size, UINTN BufferSize, EFI_STATUS * Status)
{
    EFI_STATUS     i_Ret          = EFI_SUCCESS;
    const UINTN    i_BufferSize   = FS_CalcCopyBufferSize(Size, BufferSize);
    BYTE         * i_Buffer       = _F_AllocatePool(i_BufferSize);

    if (i_Buffer == NULL)
    {
        if (Status)
            *Status = EFI_OUT_OF_RESOURCES;
        return -1;
    }

    if (Size > 0)
    {
        UINT64 i_Remain = Size;

        while (i_Remain > 0)
        {
            UINTN i_RdSz = (i_Remain > i_BufferSize) ? i_BufferSize : (UINTN)i_Remain;
            i_Ret = SrcHandle->Read(SrcHandle, &i_RdSz, i_Buffer);
            if (EFI_ERROR(i_Ret))
                break;
            else if (i_RdSz == 0)
            {
                i_Ret = EFI_END_OF_FILE;
                break;
            }

            UINTN i_WrSz = i_RdSz;
            i_Ret = DstHandle->Write(DstHandle, &i_WrSz, i_Buffer);
            if (EFI_ERROR(i_Ret))
                break;
            else if (i_RdSz != i_WrSz)
            {
                i_Ret = EFI_DEVICE_ERROR;
                break;
            }

            i_Remain -= i_WrSz;
        }

        if (Status)
            *Status = i_Ret;
        return EFI_ERROR(i_Ret) ? -1 : (Size - i_Remain);
    }

    UINT64 i_Size = 0;

    for (;;)
    {
        UINTN i_RdSz = i_BufferSize;
        i_Ret = SrcHandle->Read(SrcHandle, &i_RdSz, i_Buffer);
        if (EFI_ERROR(i_Ret))
            break;
        else if (i_RdSz == 0)
            break;

        UINTN i_WrSz = i_RdSz;
        i_Ret = DstHandle->Write(DstHandle, &i_WrSz, i_Buffer);
        if (EFI_ERROR(i_Ret))
            break;
        else if (i_RdSz != i_WrSz)
        {
            i_Ret = EFI_DEVICE_ERROR;
            break;
        }

        i_Size += i_WrSz;
    }

    if (Status)
        *Status = i_Ret;
    return EFI_ERROR(i_Ret) ? -1 : (SINT64)i_Size;
}

EFI_STATUS EFIAPI _F_FS_FileResize(EFI_FILE_PROTOCOL * Handle, UINT64 Size)
{
    EFI_STATUS          i_Ret;
    EFI_FILE_INFO     * i_FI;

    i_Ret = FS_GetInfo(Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (VOID **)&i_FI);
    if (EFI_ERROR(i_Ret))
        return i_Ret;

    if (i_FI->FileSize != Size)
    {
        i_FI->FileSize = Size;
        i_Ret = Handle->SetInfo(Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (UINTN)i_FI->Size, i_FI);
    }

    _F_FreePool(i_FI);
    return i_Ret;
}

SINT64 EFIAPI _F_FS_FilePosition(EFI_FILE_PROTOCOL * Handle, EFI_STATUS * Status)
{
    EFI_STATUS     i_Ret;
    UINT64         i_Position;

    i_Ret = Handle->GetPosition(Handle, &i_Position);
    if (Status)
        *Status = i_Ret;
    if (EFI_ERROR(i_Ret))
        return-1;

    return (SINT64)i_Position;
}

//------------------------------------------------------------------------------
// Directory specific operations
//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_FS_DirListInit(_T_FS_DirList * List)
{
    memset(List, 0, sizeof(_T_FS_DirList));
    return EFI_SUCCESS;
}

VOID EFIAPI _F_FS_DirListCleanup(_T_FS_DirList * List)
{
    if (List->s_FileInfo)
        _F_FreePool(List->s_FileInfo);
    memset(List, 0, sizeof(_T_FS_DirList));
}

EFI_STATUS EFIAPI _F_FS_DirListGetFirst(EFI_FILE_PROTOCOL * Handle, _T_FS_DirList * List)
{
    EFI_STATUS i_Ret;

    i_Ret = Handle->SetPosition(Handle, 0);
    if (EFI_ERROR(i_Ret))
        return i_Ret;

    List->s_Handle = Handle;
    return _F_FS_DirListGetNext(List);
}

EFI_STATUS EFIAPI _F_FS_DirListGetNext(_T_FS_DirList * List)
{
    EFI_FILE_PROTOCOL * i_Handle = List->s_Handle;
    EFI_STATUS i_Ret;
    UINTN i_IFSz = List->s_Cap;

    i_Ret = i_Handle->Read(i_Handle, &i_IFSz, List->s_FileInfo);
    if (i_Ret == EFI_BUFFER_TOO_SMALL)
    {
        i_IFSz = ((i_IFSz + 255) / 256) * 256;
        EFI_FILE_INFO * i_IFNew = _F_AllocatePool(i_IFSz);
        if (!i_IFNew)
            return EFI_OUT_OF_RESOURCES;

        i_IFNew->Size = 0;

        if (List->s_FileInfo)
            _F_FreePool(List->s_FileInfo);
        List->s_Cap = i_IFSz;
        List->s_FileInfo = i_IFNew;

        i_Ret = i_Handle->Read(i_Handle, &i_IFSz, i_IFNew);
    }
    else if (i_IFSz == 0)
        return EFI_END_OF_FILE;

    return i_Ret;
}

EFI_STATUS EFIAPI _F_FS_DirListReset(_T_FS_DirList * List)
{
    EFI_FILE_PROTOCOL * i_Handle = List->s_Handle;

    if (!i_Handle)
        return EFI_NO_MEDIA;

    return i_Handle->SetPosition(i_Handle, 0);
}

//------------------------------------------------------------------------------
// Complex operations
//------------------------------------------------------------------------------

VOID * EFIAPI _F_FS_Load(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, UINTN * Size, EFI_STATUS * Status)
{
    EFI_STATUS          i_Ret;
    EFI_FILE_PROTOCOL * i_Handle;
    EFI_FILE_INFO     * i_FI;
    BYTE              * i_Buf     = NULL;

    *Size = 0;

    i_Ret = Dir->Open(Dir, &i_Handle, (CHAR16 *)FileName, EFI_FILE_MODE_READ, 0);
    if (EFI_ERROR(i_Ret))
    {
        if (Status)
            *Status = i_Ret;
        return NULL;
    }

    i_Ret = FS_GetInfo(i_Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (VOID **)&i_FI);
    if (!EFI_ERROR(i_Ret))
    {
        const UINT64 i_Size = i_FI->FileSize;

        i_Buf = _F_AllocatePool((UINTN)i_Size);
        if (i_Buf)
        {
            BYTE * i_BufCur = i_Buf;
            UINT64 i_Remain = i_Size;

            while (i_Remain > 0)
            {
                UINTN i_RdSz = (i_Remain > FS_RW_BlockSize) ? FS_RW_BlockSize : (UINTN)i_Remain;

                i_Ret = i_Handle->Read(i_Handle, &i_RdSz, i_BufCur);
                if (EFI_ERROR(i_Ret))
                {
                    _F_FreePool(i_Buf);
                    i_Buf = NULL;
                    break;
                }
                else if (i_RdSz == 0)
                {
                    _F_FreePool(i_Buf);
                    i_Buf = NULL;
                    i_Ret = EFI_DEVICE_ERROR;
                    break;
                }

                i_BufCur += i_RdSz;
                i_Remain -= i_RdSz;
            }

            if (!EFI_ERROR(i_Ret))
                *Size = (UINTN)i_Size;
        }
        else
            i_Ret = EFI_OUT_OF_RESOURCES;

        _F_FreePool(i_FI);
    }

    if (Status)
        *Status = i_Ret;

    i_Handle->Close(i_Handle);
    return i_Buf;
}

EFI_STATUS EFIAPI _F_FS_Save(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, UINT64 Attr, VOID * Buffer, UINTN Size)
{
    EFI_STATUS          i_Ret;
    EFI_FILE_PROTOCOL * i_Handle;
    EFI_FILE_INFO     * i_FI;

    i_Ret = Dir->Open(Dir, &i_Handle, (CHAR16 *)FileName, EFI_FILE_MODE_RWC, Attr);
    if (EFI_ERROR(i_Ret))
        return i_Ret;

    i_Ret = FS_GetInfo(i_Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (VOID **)&i_FI);
    if (!EFI_ERROR(i_Ret))
    {
        if (i_FI->FileSize > Size)
        {
            i_FI->FileSize = Size;
            i_Ret = i_Handle->SetInfo(i_Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (UINTN)i_FI->Size, i_FI);
        }

        _F_FreePool(i_FI);
    }

    if (!EFI_ERROR(i_Ret))
    {
        BYTE * i_BufCur = (BYTE *)Buffer;
        UINT64 i_Remain = Size;

        while (i_Remain > 0)
        {
            UINTN i_WrSz = (i_Remain > FS_RW_BlockSize) ? FS_RW_BlockSize : (UINTN)i_Remain;

            i_Ret = i_Handle->Write(i_Handle, &i_WrSz, i_BufCur);
            if (EFI_ERROR(i_Ret))
                break;
            else if (i_WrSz == 0)
            {
                i_Ret = EFI_DEVICE_ERROR;
                break;
            }

            i_BufCur += i_WrSz;
            i_Remain -= i_WrSz;
        }
    }

    i_Handle->Close(i_Handle);
    return i_Ret;
}

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_FS_CopyByName(EFI_FILE_PROTOCOL * SrcDir, const CHAR16 * SrcName, EFI_FILE_PROTOCOL * DstDir, const CHAR16 * DstName, UINT64 * Size, BOOLEAN Create, UINT64 Attr)
{
    EFI_STATUS          i_Ret;
    EFI_FILE_PROTOCOL * i_SrcHnd;
    EFI_FILE_PROTOCOL * i_DstHnd;

    i_Ret = SrcDir->Open(SrcDir, &i_SrcHnd, (CHAR16 *)SrcName, EFI_FILE_MODE_READ, 0);
    if (EFI_ERROR(i_Ret))
        return i_Ret;

    i_Ret = DstDir->Open(DstDir, &i_DstHnd, (CHAR16 *)DstName, EFI_FILE_MODE_RWC, Attr);
    if (EFI_ERROR(i_Ret))
    {
        i_SrcHnd->Close(i_SrcHnd);
        return i_Ret;
    }

    SINT64 i_Cpd = _F_FS_FileCopy(i_SrcHnd, i_DstHnd, ((Size) ? *Size : 0), 0, &i_Ret);
    if (Size)
        *Size = (i_Cpd >= 0) ? (UINT64)i_Cpd : 0;

    i_DstHnd->Close(i_DstHnd);
    i_SrcHnd->Close(i_SrcHnd);
    return i_Ret;
}

EFI_STATUS EFIAPI _F_FS_RenameByName(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, const CHAR16 * NewName)
{
    EFI_STATUS          i_Ret;
    EFI_FILE_PROTOCOL * i_Handle;

    i_Ret = Dir->Open(Dir, &i_Handle, (CHAR16 *)FileName, EFI_FILE_MODE_RW, 0);
    if (!EFI_ERROR(i_Ret))
    {
        i_Ret = _F_FS_Rename(i_Handle, NewName);
        i_Handle->Close(i_Handle);
    }

    return i_Ret;
}

EFI_STATUS EFIAPI _F_FS_DeleteByName(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName)
{
    EFI_STATUS          i_Ret;
    EFI_FILE_PROTOCOL * i_Handle;

    i_Ret = Dir->Open(Dir, &i_Handle, (CHAR16 *)FileName, EFI_FILE_MODE_RW, 0);
    if (!EFI_ERROR(i_Ret))
    {
       i_Ret = _F_FS_Delete(i_Handle);
       if (EFI_ERROR(i_Ret))
           i_Handle->Close(i_Handle);
    }

    return i_Ret;
}

//------------------------------------------------------------------------------
