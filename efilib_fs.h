//------------------------------------------------------------------------------
// @file
// Filesystem functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_FS
#define _H_EFILIB_FS
//------------------------------------------------------------------------------
#include <efi.h>
#include <protocol/efi_file.h>
//------------------------------------------------------------------------------

extern const EFI_GUID gEfiFileInfoIdGuid;
extern const EFI_GUID gEfiFileSystemInfoIdGuid;
extern const EFI_GUID gEfiFileSystemVolumeLabelIdGuid;

//------------------------------------------------------------------------------

typedef struct _S_FS_DirList {
    EFI_FILE_PROTOCOL * s_Handle;
    UINTN               s_Cap;
    EFI_FILE_INFO     * s_FileInfo;
} _T_FS_DirList;

//------------------------------------------------------------------------------

// Opens Root of Volume pointed to by DeviceHandle
EFI_FILE_PROTOCOL * EFIAPI _F_FS_OpenVolumeRootByHandle(EFI_HANDLE DeviceHandle, EFI_STATUS * Status);

// Get Filesystem Path from Device Path
// Return value is number of elements that would be written excluding NUL, -1 on Error
SINTN EFIAPI _F_FS_GetPathFromDevPathU(CHAR8 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DevicePath);
SINTN EFIAPI _F_FS_GetPathFromDevPathW(CHAR16 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DevicePath);
CHAR8 * EFIAPI _F_FS_GetPathFromDevPathDU(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);
CHAR16 * EFIAPI _F_FS_GetPathFromDevPathDW(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);

// Get Directory, part before last \ from Path, if \ is not present Return is empty
// Return value is number of elements that would be written excluding NUL
UINTN EFIAPI _F_FS_GetDirPathA(CHAR8 * Out, UINTN Count, const CHAR8 * Path);
UINTN EFIAPI _F_FS_GetDirPathW(CHAR16 * Out, UINTN Count, const CHAR16 * Path);
CHAR8 * EFIAPI _F_FS_GetDirPathDA(const CHAR8 * Path);
CHAR16 * EFIAPI _F_FS_GetDirPathDW(const CHAR16 * Path);

// Get Basename, part after last \ from Path, if \ is not present Return is Path
// Return value is number of elements that would be written excluding NUL
UINTN EFIAPI _F_FS_GetBaseNameA(CHAR8 * Out, UINTN Count, const CHAR8 * Path);
UINTN EFIAPI _F_FS_GetBaseNameW(CHAR16 * Out, UINTN Count, const CHAR16 * Path);
CHAR8 * EFIAPI _F_FS_GetBaseNameDA(const CHAR8 * Path);
CHAR16 * EFIAPI _F_FS_GetBaseNameDW(const CHAR16 * Path);

// Concatenate two Paths to one, dividing \ is taken care of, Path1 and/or Path2 can be NULL
// Return value is number of elements that would be written excluding NUL
UINTN EFIAPI _F_FS_ConcatPathA(CHAR8 * Out, UINTN Count, const CHAR8 * Path1, const CHAR8 * Path2);
UINTN EFIAPI _F_FS_ConcatPathW(CHAR16 * Out, UINTN Count, const CHAR16 * Path1, const CHAR16 * Path2);
CHAR8 * EFIAPI _F_FS_ConcatPathDA(const CHAR8 * Path1, const CHAR8 * Path2);
CHAR16 * EFIAPI _F_FS_ConcatPathDW(const CHAR16 * Path1, const CHAR16 * Path2);

// Determines if Path is absolute
static BOOLEAN EFIAPI _F_FS_IsAbsA(const CHAR8 * Path)
{
    return *Path == 0x5C;
}

static BOOLEAN EFIAPI _F_FS_IsAbsW(const CHAR8 * Path)
{
    return *Path == 0x5C;
}

// Determines if BaseName part of Path has Extension '.efi' etc...
BOOLEAN EFIAPI _F_FS_BaseNameHasExtA(const CHAR8 * Path);
BOOLEAN EFIAPI _F_FS_BaseNameHasExtW(const CHAR16 * Path);

//------------------------------------------------------------------------------
// Shared File/Directory operations
//------------------------------------------------------------------------------

// Gets file/directory Attribute value
// On failure returns -1
// If Status is not NULL, then it will be set with apropriate status
SINT64 EFIAPI _F_FS_GetAttr(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, EFI_STATUS * Status);

//------------------------------------------------------------------------------

// Open file/directory, on success FileHandle will contain Handle to opened file/dir
// On succes, new file handle will be returned, NULL on error
// If Status is not NULL, then it will be set with apropriate status
EFI_FILE_PROTOCOL * EFIAPI _F_FS_Open(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, UINT64 Mode, UINT64 Attr, EFI_STATUS * Status);

// Close file, closes file, really that simple
static EFI_STATUS EFIAPI _F_FS_Close(EFI_FILE_PROTOCOL * Handle)
{
    return Handle->Close(Handle);
}

// Delete opened file
static EFI_STATUS EFIAPI _F_FS_Delete(EFI_FILE_PROTOCOL * Handle)
{
    return Handle->Delete(Handle);
}

// Rename opened file
EFI_STATUS EFIAPI _F_FS_Rename(EFI_FILE_PROTOCOL * Handle, const CHAR16 * FileName);

// Flush file unwritten data to disk
static EFI_STATUS EFIAPI _F_FS_Flush(EFI_FILE_PROTOCOL * Handle)
{
    return Handle->Flush(Handle);
}

// Get file/directory info
// On success, FileInfo will be newly allocated buffer filled with file/directory info
EFI_FILE_INFO * EFIAPI _F_FS_GetFileInfo(EFI_FILE_PROTOCOL * Handle, EFI_STATUS * Status);

// Set file/directory info
// NOTICE: Its great idea to first obtain file info with GetInfo, you do that
static EFI_STATUS EFIAPI _F_FS_SetFileInfo(EFI_FILE_PROTOCOL * Handle, EFI_FILE_INFO * FileInfo)
{
    return Handle->SetInfo(Handle, (EFI_GUID *)&gEfiFileInfoIdGuid, (UINTN)FileInfo->Size, FileInfo);
}

// Get file/directory system info
// On success, FileSystemInfo will be newly allocated buffer filled with file/directory
// system info
EFI_FILE_SYSTEM_INFO * EFIAPI _F_FS_GetSystemInfo(EFI_FILE_PROTOCOL * Handle, EFI_STATUS * Status);

// Set file/directory system info
// NOTICE: Not such a good idea i reckon, probably dont do that
static EFI_STATUS EFIAPI _F_FS_SetSystemInfo(EFI_FILE_PROTOCOL * Handle, EFI_FILE_SYSTEM_INFO * FileSystemInfo)
{
    return Handle->SetInfo(Handle, (EFI_GUID *)&gEfiFileSystemInfoIdGuid, (UINTN)FileSystemInfo->Size, FileSystemInfo);
}

// Get file/directory system volume label
// On success, VolumeLabel will be newly allocated null terminated string containing
// file/directory system volume label
CHAR16 * EFIAPI _F_FS_GetVolumeLabel(EFI_FILE_PROTOCOL * Handle, EFI_STATUS * Status);

// Set file/directory system volume label
// VolumeLabel should be null terminated string, not NULL string
// NOTICE: Probably also not much usefull thing, but why not
EFI_STATUS EFIAPI _F_FS_SetVolumeLabel(EFI_FILE_PROTOCOL * Handle, CHAR16 * VolumeLabel);

//------------------------------------------------------------------------------
// File specific operations
//------------------------------------------------------------------------------

// Read from file, read buffer of size to file
// On success, Size will contain number of bytes successfuly readed
SINTN EFIAPI _F_FS_FileRead(EFI_FILE_PROTOCOL * Handle, VOID * Buffer, UINTN Size, EFI_STATUS * Status);

// Write to File, write Buffer of Size to File
// On success, Size will contain number of bytes successfuly written
SINTN EFIAPI _F_FS_FileWrite(EFI_FILE_PROTOCOL * Handle, VOID * Buffer, UINTN Size, EFI_STATUS * Status);

// Copy from File to File
// If Size is > 0, then Size data will be copied, if it is 0, all data will be copied
// BufferSize is hint to Size of buffer that will be used, automatic if set to 0
// Return value is number of bytes copied, or -1 on error
// If Status is not NULL, return code will be saved there
// [NOTICE] Source file Position is respected
SINT64 EFIAPI _F_FS_FileCopy(EFI_FILE_PROTOCOL * SrcHandle, EFI_FILE_PROTOCOL * DstHandle, UINT64 Size, UINTN BufferSize, EFI_STATUS * Status);

// Resize file
EFI_STATUS EFIAPI _F_FS_FileResize(EFI_FILE_PROTOCOL * Handle, UINT64 Size);

// Get current read/write pointer position in file
SINT64 EFIAPI _F_FS_FilePosition(EFI_FILE_PROTOCOL * Handle, EFI_STATUS * Status);

// Set current read/write pointer position in file
static EFI_STATUS EFIAPI _F_FS_FileSeek(EFI_FILE_PROTOCOL * Handle, UINT64 Position)
{
    return Handle->SetPosition(Handle, Position);
}

// Set current read/write pointer position in file to end of file
static EFI_STATUS EFIAPI _F_FS_FileSeekToEnd(EFI_FILE_PROTOCOL * Handle)
{
    return Handle->SetPosition(Handle, UINT64_MAX);
}

//------------------------------------------------------------------------------
// Directory specific operations
//------------------------------------------------------------------------------

// Intialize dir listing handle
// Currently is equivalent to memset
EFI_STATUS EFIAPI _F_FS_DirListInit(_T_FS_DirList * List);

// Cleanup dir listing handle
VOID EFIAPI _F_FS_DirListCleanup(_T_FS_DirList * List);

// Initiate dir listing, and get first item
EFI_STATUS EFIAPI _F_FS_DirListGetFirst(EFI_FILE_PROTOCOL * Handle, _T_FS_DirList * List);

// Get next item from existing dir listing
EFI_STATUS EFIAPI _F_FS_DirListGetNext(_T_FS_DirList * List);

// Reset directory listing to begining
// After succesfull reset, you can use DirListGetNext without DirListGetFirst
EFI_STATUS EFIAPI _F_FS_DirListReset(_T_FS_DirList * List);

//------------------------------------------------------------------------------

// Load contents of file to newly allocated buffer
VOID * EFIAPI _F_FS_Load(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, UINTN * Size, EFI_STATUS * Status);

// Save contents of buffer to file
EFI_STATUS EFIAPI _F_FS_Save(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, UINT64 Attr, VOID * Buffer, UINTN Size);

//------------------------------------------------------------------------------

// Copy file/directory by name
// If Size is not NULL, then Size bytes will be copied, if Size is 0 then entire file will be copied,
// in both cases on exit Size will be set with bytes copied
// If Create is set to TRUE, destination file will be created if does not exist
// Attr should be set if Create is TRUE, to define Attributes for new file
// Return value is number of bytes copied, or -1 on error
EFI_STATUS EFIAPI _F_FS_CopyByName(EFI_FILE_PROTOCOL * SrcDir, const CHAR16 * SrcName, EFI_FILE_PROTOCOL * DstDir, const CHAR16 * DstName, UINT64 * Size, BOOLEAN Create, UINT64 Attr);

// Rename file/directory by name
EFI_STATUS EFIAPI _F_FS_RenameByName(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName, const CHAR16 * NewName);

// Delete file/directory by name
EFI_STATUS EFIAPI _F_FS_DeleteByName(EFI_FILE_PROTOCOL * Dir, const CHAR16 * FileName);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_FS
//------------------------------------------------------------------------------
