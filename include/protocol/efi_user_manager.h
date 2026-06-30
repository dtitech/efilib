//------------------------------------------------------------------------------
// @file
// EFI User Manager Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_USER_MANAGER_PROTOCOL
#define _H_EFI_USER_MANAGER_PROTOCOL
//------------------------------------------------------------------------------
#include <guid/efi_user_info.h>
//------------------------------------------------------------------------------

#define EFI_USER_MANAGER_PROTOCOL_GUID      { 0x6FD5B00C, 0xD426, 0x4283, { 0x98, 0x87, 0x6C, 0xF5, 0xCF, 0x1C, 0xB1, 0xFE } }

// User Info Attributes
#define EFI_USER_INFO_STORAGE               0x000F
#define EFI_USER_INFO_STORAGE_VOLATILE      0x0000
#define EFI_USER_INFO_STORAGE_CREDENTIAL_NV 0x0001
#define EFI_USER_INFO_STORAGE_PLATFORM_NV   0x0002

#define EFI_USER_INFO_ACCESS                0x0070
#define EFI_USER_INFO_PUBLIC                0x0010
#define EFI_USER_INFO_PRIVATE               0x0020
#define EFI_USER_INFO_PROTECTED             0x0030
#define EFI_USER_INFO_EXCLUSIVE             0x0080

//------------------------------------------------------------------------------

typedef VOID  *EFI_USER_PROFILE_HANDLE;

struct _EFI_USER_MANAGER_PROTOCOL;
typedef struct _EFI_USER_MANAGER_PROTOCOL EFI_USER_MANAGER_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_CREATE)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, OUT EFI_USER_PROFILE_HANDLE *User);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_DELETE)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, IN EFI_USER_PROFILE_HANDLE User);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_GET_NEXT)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, IN OUT EFI_USER_PROFILE_HANDLE *User);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_CURRENT)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, OUT EFI_USER_PROFILE_HANDLE *CurrentUser);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_IDENTIFY)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, OUT EFI_USER_PROFILE_HANDLE *User);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_FIND)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, IN OUT EFI_USER_PROFILE_HANDLE *User, IN OUT EFI_USER_INFO_HANDLE *UserInfo OPTIONAL, IN CONST EFI_USER_INFO *Info, IN UINTN InfoSize);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_NOTIFY)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, IN EFI_HANDLE Changed);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_GET_INFO)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, IN EFI_USER_PROFILE_HANDLE User, IN EFI_USER_INFO_HANDLE UserInfo, OUT EFI_USER_INFO *Info, IN OUT UINTN *InfoSize);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_SET_INFO)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, IN EFI_USER_PROFILE_HANDLE User, IN OUT EFI_USER_INFO_HANDLE *UserInfo, IN CONST EFI_USER_INFO *Info, IN UINTN InfoSize);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_DELETE_INFO)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, IN EFI_USER_PROFILE_HANDLE User, IN EFI_USER_INFO_HANDLE UserInfo);
typedef EFI_STATUS (EFIAPI *EFI_USER_PROFILE_GET_NEXT_INFO)(IN CONST EFI_USER_MANAGER_PROTOCOL *This, IN EFI_USER_PROFILE_HANDLE User, IN OUT EFI_USER_INFO_HANDLE *UserInfo);

//------------------------------------------------------------------------------

struct _EFI_USER_MANAGER_PROTOCOL {
    EFI_USER_PROFILE_CREATE            Create;
    EFI_USER_PROFILE_DELETE            Delete;
    EFI_USER_PROFILE_GET_NEXT          GetNext;
    EFI_USER_PROFILE_CURRENT           Current;
    EFI_USER_PROFILE_IDENTIFY          Identify;
    EFI_USER_PROFILE_FIND              Find;
    EFI_USER_PROFILE_NOTIFY            Notify;
    EFI_USER_PROFILE_GET_INFO          GetInfo;
    EFI_USER_PROFILE_SET_INFO          SetInfo;
    EFI_USER_PROFILE_DELETE_INFO       DeleteInfo;
    EFI_USER_PROFILE_GET_NEXT_INFO     GetNextInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_USER_MANAGER_PROTOCOL
//------------------------------------------------------------------------------
