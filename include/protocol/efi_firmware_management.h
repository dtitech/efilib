//------------------------------------------------------------------------------
// @file
// EFI Firmware Management Protocol
// ADDED: UEFI 2.3
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FIRMWARE_MANAGEMENT_PROTOCOL
#define _H_EFI_FIRMWARE_MANAGEMENT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <guid/efi_win_certificate.h>
//------------------------------------------------------------------------------

#define EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GUID    { 0x86C77A67, 0x0B97, 0x4633, { 0xA1, 0x87, 0x49, 0x10, 0x4D, 0x06, 0x85, 0xC7 } }

#define EFI_FIRMWARE_MANAGEMENT_CAPSULE_ID_GUID  { 0x6DCBD5ED, 0xE82D, 0x4C44, { 0xBD, 0xA1, 0x71, 0x94, 0x19, 0x9A, 0xD9, 0x2A } }

// Image Attribute Definitions
#define IMAGE_ATTRIBUTE_IMAGE_UPDATABLE              0x0000000000000001
#define IMAGE_ATTRIBUTE_RESET_REQUIRED               0x0000000000000002
#define IMAGE_ATTRIBUTE_AUTHENTICATION_REQUIRED      0x0000000000000004
#define IMAGE_ATTRIBUTE_IN_USE                       0x0000000000000008
#define IMAGE_ATTRIBUTE_UEFI_IMAGE                   0x0000000000000010
#define IMAGE_ATTRIBUTE_DEPENDENCY                   0x0000000000000020

// Image Compatibility Definitions
#define IMAGE_COMPATIBILITY_CHECK_SUPPORTED          0x0000000000000001

// Descriptor Version exposed by GetImageInfo() function
#define EFI_FIRMWARE_IMAGE_DESCRIPTOR_VERSION        3

// ImageUpdatable Definitions
#define IMAGE_UPDATABLE_VALID                        0x0000000000000001
#define IMAGE_UPDATABLE_INVALID                      0x0000000000000002
#define IMAGE_UPDATABLE_INVALID_TYPE                 0x0000000000000004
#define IMAGE_UPDATABLE_INVALID_OLD                  0x0000000000000008
#define IMAGE_UPDATABLE_VALID_WITH_VENDOR_CODE       0x0000000000000010

// Package Attribute Definitions
#define PACKAGE_ATTRIBUTE_VERSION_UPDATABLE          0x0000000000000001
#define PACKAGE_ATTRIBUTE_RESET_REQUIRED             0x0000000000000002
#define PACKAGE_ATTRIBUTE_AUTHENTICATION_REQUIRED    0x0000000000000004

//------------------------------------------------------------------------------

typedef UINT8 EFI_FIRMWARE_IMAGE_DEP;

typedef struct _EFI_FIRMWARE_IMAGE_AUTHENTICATION {
    UINT64                        MonotonicCount;
    WIN_CERTIFICATE_UEFI_GUID     AuthInfo;
} EFI_FIRMWARE_IMAGE_AUTHENTICATION;

typedef struct _EFI_FIRMWARE_IMAGE_DESCRIPTOR {
    UINT8                         ImageIndex;
    EFI_GUID                      ImageTypeId;
    UINT64                        ImageId;
    CHAR16                       *ImageIdName;
    UINT32                        Version;
    CHAR16                       *VersionName;
    UINTN                         Size;
    UINT64                        AttributesSupported;
    UINT64                        AttributesSetting;
    UINT64                        Compatibilities;
    //Introduced with DescriptorVersion 2+
    UINT32                        LowestSupportedImageVersion; \
    //Introduced with DescriptorVersion 3+
    UINT32                        LastAttemptVersion;
    UINT32                        LastAttemptStatus;
    UINT64                        HardwareInstance;
    //Introduced with DescriptorVersion 4+
    EFI_FIRMWARE_IMAGE_DEP       *Dependencies;
} EFI_FIRMWARE_IMAGE_DESCRIPTOR;

#pragma pack(push,1)
typedef struct {
    UINT32                        Version;
    UINT16                        EmbeddedDriverCount;
    UINT16                        PayloadItemCount;
    //UINT64                        ItemOffsetList[];
} EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER;

typedef struct {
    UINT32                        Version;
    EFI_GUID                      UpdateImageTypeId;
    UINT8                         UpdateImageIndex;
    UINT8                         reserved_bytes[3];
    UINT32                        UpdateImageSize;
    UINT32                        UpdateVendorCodeSize;
    UINT64                        UpdateHardwareInstance; //Introduced in v2
    UINT64                        ImageCapsuleSupport; //Introduced in v3
}  EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER;
#pragma pack(pop)

struct _EFI_FIRMWARE_MANAGEMENT_PROTOCOL;
typedef struct _EFI_FIRMWARE_MANAGEMENT_PROTOCOL EFI_FIRMWARE_MANAGEMENT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS)(IN UINTN Completion);

typedef EFI_STATUS (EFIAPI *EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GET_IMAGE_INFO)(IN EFI_FIRMWARE_MANAGEMENT_PROTOCOL *This, IN OUT UINTN *ImageInfoSize, IN OUT EFI_FIRMWARE_IMAGE_DESCRIPTOR *ImageInfo, OUT UINT32 *DescriptorVersion, OUT UINT8 *DescriptorCount, OUT UINTN *DescriptorSize, OUT UINT32 *PackageVersion, OUT CHAR16 **PackageVersionName);
typedef EFI_STATUS (EFIAPI *EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GET_IMAGE)(IN EFI_FIRMWARE_MANAGEMENT_PROTOCOL *This, IN UINT8 ImageIndex, OUT VOID *Image, IN OUT UINTN *ImageSize);
typedef EFI_STATUS (EFIAPI *EFI_FIRMWARE_MANAGEMENT_PROTOCOL_SET_IMAGE)(IN EFI_FIRMWARE_MANAGEMENT_PROTOCOL *This, IN UINT8 ImageIndex, IN CONST VOID *Image, IN UINTN ImageSize, IN CONST VOID *VendorCode, IN EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS Progress, OUT CHAR16 **AbortReason);
typedef EFI_STATUS (EFIAPI *EFI_FIRMWARE_MANAGEMENT_PROTOCOL_CHECK_IMAGE)(IN EFI_FIRMWARE_MANAGEMENT_PROTOCOL *This, IN UINT8 ImageIndex, IN CONST VOID *Image, IN UINTN ImageSize, OUT UINT32 *ImageUpdatable);
typedef EFI_STATUS (EFIAPI *EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GET_PACKAGE_INFO)(IN EFI_FIRMWARE_MANAGEMENT_PROTOCOL *This, OUT UINT32 *PackageVersion, OUT CHAR16 **PackageVersionName, OUT UINT32 *PackageVersionNameMaxLen, OUT UINT64 *AttributesSupported, OUT UINT64 *AttributesSetting);
typedef EFI_STATUS (EFIAPI *EFI_FIRMWARE_MANAGEMENT_PROTOCOL_SET_PACKAGE_INFO)(IN EFI_FIRMWARE_MANAGEMENT_PROTOCOL *This, IN CONST VOID *Image, IN UINTN ImageSize, IN CONST VOID *VendorCode, IN UINT32 PackageVersion, IN CONST CHAR16 *PackageVersionName);

//------------------------------------------------------------------------------

struct _EFI_FIRMWARE_MANAGEMENT_PROTOCOL {
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GET_IMAGE_INFO        GetImageInfo;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GET_IMAGE             GetImage;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL_SET_IMAGE             SetImage;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL_CHECK_IMAGE           CheckImage;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GET_PACKAGE_INFO      GetPackageInfo;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL_SET_PACKAGE_INFO      SetPackageInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_FIRMWARE_MANAGEMENT_PROTOCOL
//------------------------------------------------------------------------------
