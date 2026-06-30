//------------------------------------------------------------------------------
// @file
// EFI HII Database Protocol
// ADDED: UEFI 2.1
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_DATABASE_PROTOCOL
#define _H_EFI_HII_DATABASE_PROTOCOL
//------------------------------------------------------------------------------
#include <defs/efi_hii_keyboard_package.h>
//------------------------------------------------------------------------------

#define EFI_HII_DATABASE_PROTOCOL_GUID           { 0xEF9FC172, 0xA1B2, 0x4693, { 0xB3, 0x27, 0x6D, 0x32, 0xFC, 0x41, 0x60, 0x42 } }
#define EFI_HII_SET_KEYBOARD_LAYOUT_EVENT_GUID   { 0x14982A4F, 0xB0ED, 0x45B8, { 0xA8, 0x11, 0x5A, 0x7A, 0x9B, 0xC2, 0x32, 0xDF } }

#define EFI_AFFECTED_BY_STANDARD_SHIFT      0x0001
#define EFI_AFFECTED_BY_CAPS_LOCK           0x0002
#define EFI_AFFECTED_BY_NUM_LOCK            0x0004

#define EFI_HII_DATABASE_NOTIFY_NEW_PACK    0x00000001
#define EFI_HII_DATABASE_NOTIFY_REMOVE_PACK 0x00000002
#define EFI_HII_DATABASE_NOTIFY_EXPORT_PACK 0x00000004
#define EFI_HII_DATABASE_NOTIFY_ADD_PACK    0x00000008

//------------------------------------------------------------------------------

typedef UINTN EFI_HII_DATABASE_NOTIFY_TYPE;

struct _EFI_HII_DATABASE_PROTOCOL;
typedef struct _EFI_HII_DATABASE_PROTOCOL EFI_HII_DATABASE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HII_DATABASE_NOTIFY)(IN UINT8 PackageType, IN CONST EFI_GUID *PackageGuid, IN CONST EFI_HII_PACKAGE_HEADER *Package, IN EFI_HII_HANDLE Handle, IN EFI_HII_DATABASE_NOTIFY_TYPE NotifyType);

typedef EFI_STATUS (EFIAPI *EFI_HII_DATABASE_NEW_PACK)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN CONST EFI_HII_PACKAGE_LIST_HEADER *PackageList, IN CONST EFI_HANDLE DriverHandle, OPTIONAL OUT EFI_HII_HANDLE *Handle);
typedef EFI_STATUS (EFIAPI *EFI_HII_DATABASE_REMOVE_PACK)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN EFI_HII_HANDLE Handle);
typedef EFI_STATUS (EFIAPI *EFI_HII_DATABASE_UPDATE_PACK)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN EFI_HII_HANDLE Handle, IN CONST EFI_HII_PACKAGE_LIST_HEADER *PackageList);
typedef EFI_STATUS (EFIAPI *EFI_HII_DATABASE_LIST_PACKS)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN UINT8 PackageType, IN CONST EFI_GUID *PackageGuid, IN OUT UINTN *HandleBufferLength, OUT EFI_HII_HANDLE *Handle);
typedef EFI_STATUS (EFIAPI *EFI_HII_DATABASE_EXPORT_PACKS)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN EFI_HII_HANDLE Handle, IN OUT UINTN *BufferSize, OUT EFI_HII_PACKAGE_LIST_HEADER *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_HII_DATABASE_REGISTER_NOTIFY)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN UINT8 PackageType, IN CONST EFI_GUID *PackageGuid, IN CONST EFI_HII_DATABASE_NOTIFY PackageNotifyFn, IN EFI_HII_DATABASE_NOTIFY_TYPE NotifyType, OUT EFI_HANDLE *NotifyHandle);
typedef EFI_STATUS (EFIAPI *EFI_HII_DATABASE_UNREGISTER_NOTIFY)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN EFI_HANDLE NotificationHandle);
typedef EFI_STATUS (EFIAPI *EFI_HII_FIND_KEYBOARD_LAYOUTS)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN OUT UINT16 *KeyGuidBufferLength, OUT EFI_GUID *KeyGuidBuffer);
typedef EFI_STATUS (EFIAPI *EFI_HII_GET_KEYBOARD_LAYOUT)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN EFI_GUID *KeyGuid, IN OUT UINT16 *KeyboardLayoutLength, OUT EFI_HII_KEYBOARD_LAYOUT *KeyboardLayout);
typedef EFI_STATUS (EFIAPI *EFI_HII_SET_KEYBOARD_LAYOUT)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN EFI_GUID *KeyGuid);
typedef EFI_STATUS (EFIAPI *EFI_HII_DATABASE_GET_PACK_HANDLE)(IN CONST EFI_HII_DATABASE_PROTOCOL *This, IN EFI_HII_HANDLE PackageListHandle, OUT EFI_HANDLE *DriverHandle);

//------------------------------------------------------------------------------

struct _EFI_HII_DATABASE_PROTOCOL {
    EFI_HII_DATABASE_NEW_PACK               NewPackageList;
    EFI_HII_DATABASE_REMOVE_PACK            RemovePackageList;
    EFI_HII_DATABASE_UPDATE_PACK            UpdatePackageList;
    EFI_HII_DATABASE_LIST_PACKS             ListPackageLists;
    EFI_HII_DATABASE_EXPORT_PACKS           ExportPackageLists;
    EFI_HII_DATABASE_REGISTER_NOTIFY        RegisterPackageNotify;
    EFI_HII_DATABASE_UNREGISTER_NOTIFY      UnregisterPackageNotify;
    EFI_HII_FIND_KEYBOARD_LAYOUTS           FindKeyboardLayouts;
    EFI_HII_GET_KEYBOARD_LAYOUT             GetKeyboardLayout;
    EFI_HII_SET_KEYBOARD_LAYOUT             SetKeyboardLayout;
    EFI_HII_DATABASE_GET_PACK_HANDLE        GetPackageListHandle;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_DATABASE_PROTOCOL
//------------------------------------------------------------------------------
