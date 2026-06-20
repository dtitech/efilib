//------------------------------------------------------------------------------
// @file
// EDK2 PE/COFF Protocol
//
// Copyright (c) 2019, Linaro, Ltd. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_PECOFF_IMAGE_EMULATOR_PROTOCOL
#define _H_EDK2_PECOFF_IMAGE_EMULATOR_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_boot_services.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EDKII_PECOFF_IMAGE_EMULATOR_PROTOCOL_GUID { 0x96F46153, 0x97A7, 0x4793, { 0xAC, 0xC1, 0xFA, 0x19, 0xBF, 0x78, 0xEA, 0x97 } }

#define EDKII_PECOFF_IMAGE_EMULATOR_VERSION      0x1

//------------------------------------------------------------------------------

struct _EDKII_PECOFF_IMAGE_EMULATOR_PROTOCOL;
typedef struct _EDKII_PECOFF_IMAGE_EMULATOR_PROTOCOL EDKII_PECOFF_IMAGE_EMULATOR_PROTOCOL;

//------------------------------------------------------------------------------

typedef BOOLEAN (EFIAPI *EDKII_PECOFF_IMAGE_EMULATOR_IS_IMAGE_SUPPORTED)(IN EDKII_PECOFF_IMAGE_EMULATOR_PROTOCOL *This, IN UINT16 ImageType, IN EFI_DEVICE_PATH_PROTOCOL *DevicePath OPTIONAL);
typedef EFI_STATUS (EFIAPI *EDKII_PECOFF_IMAGE_EMULATOR_REGISTER_IMAGE)(IN EDKII_PECOFF_IMAGE_EMULATOR_PROTOCOL *This, IN EFI_PHYSICAL_ADDRESS ImageBase, IN UINT64 ImageSize, IN OUT EFI_IMAGE_ENTRY_POINT *EntryPoint);
typedef EFI_STATUS (EFIAPI *EDKII_PECOFF_IMAGE_EMULATOR_UNREGISTER_IMAGE)(IN EDKII_PECOFF_IMAGE_EMULATOR_PROTOCOL *This, IN EFI_PHYSICAL_ADDRESS ImageBase);

//------------------------------------------------------------------------------

struct _EDKII_PECOFF_IMAGE_EMULATOR_PROTOCOL {
    EDKII_PECOFF_IMAGE_EMULATOR_IS_IMAGE_SUPPORTED    IsImageSupported;
    EDKII_PECOFF_IMAGE_EMULATOR_REGISTER_IMAGE        RegisterImage;
    EDKII_PECOFF_IMAGE_EMULATOR_UNREGISTER_IMAGE      UnregisterImage;
    UINT32                                            Version;
    UINT16                                            MachineType;
};

//------------------------------------------------------------------------------
#endif // _H_EDK2_PECOFF_IMAGE_EMULATOR_PROTOCOL
//------------------------------------------------------------------------------
