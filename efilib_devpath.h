//------------------------------------------------------------------------------
// @file
// EFILIB - Device Path Utilities
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_DEVPATH
#define _H_EFILIB_DEVPATH
//------------------------------------------------------------------------------
#include <efi.h>
#include <protocol/efi_device_path_from_text.h>
//------------------------------------------------------------------------------

#define _D_DEVPATH_LEN_MAX   0x10000

//------------------------------------------------------------------------------

extern const EFI_GUID gEFI_DEVICE_PATH_PROTOCOL_GUID;
extern const EFI_GUID gEFI_LOADED_IMAGE_DEVICE_PATH_PROTOCOL_GUID;

extern EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL *gDPFTP;

//------------------------------------------------------------------------------
// NOTICE: All functions with MI suffix work with all instances of DevicePath,
//         functions without MI suffix work only with first instance and all
//         subsequent instances are thoroughly and utterly ignored
//------------------------------------------------------------------------------

// Initialize Device Path protocols
EFI_STATUS EFIAPI _F_DEVPATH_Init();

// Checks if DevicePath is 
BOOLEAN EFIAPI _F_DEVPATH_IsValid(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, UINTN MaxSize);

// Calculates size of DevicePath, if DevicePath is NULL or invalid, return will be 0
UINTN EFIAPI _F_DEVPATH_Size(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);
UINTN EFIAPI _F_DEVPATH_SizeMI(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);

// Compare DevicePath1 and DevicePath2 and return TRUE if equal
BOOLEAN EFIAPI _F_DEVPATH_PathIsEqual(const EFI_DEVICE_PATH_PROTOCOL * DevicePath1, const EFI_DEVICE_PATH_PROTOCOL * DevicePath2);

// Compare DeviceNode1 and DeviceNode2 and return TRUE if equal
BOOLEAN EFIAPI _F_DEVPATH_NodeIsEqual(const EFI_DEVICE_PATH_PROTOCOL * DeviceNode1, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode2);

// Create duplicate or DevicePath, will create new DevicePath containing copy or DevicePath
// If DevicePath is NULL or invalid, return will be NULL
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_Dup(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_DupMI(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);

// Concat DevicePaths, will create new DevicePath containing Src1 with Src2
// If Src1 or Src2 is NULL or invalid, copy of second one will be returned
// If both are NULL or invalid, new DevicePath will contain only END node
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_Append(const EFI_DEVICE_PATH_PROTOCOL * Src1, const EFI_DEVICE_PATH_PROTOCOL * Src2);

// Append node to DevicePath, will create new DevicePath containing DevicePath with DeviceNode
// If DevicePath is NULL or invalid, new DevicePath will contain only DeviceNode
// If DeviceNode is NULL or invalid, new DevicePath will be copy of original DevicePath
// If both are NULL or invalid, new DevicePath will contain only END node
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_AppendNode(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode);

// Append DevicePathInstance to DevicePath as instance, will create new MultiInstance DevicePath containing both
// If DevicePath is NULL or invalid, new DevicePath will contain only DevicePathInstance
// If DevicePathInstance is NULL or invalid, copy of DevicePath will be returned
// If both are NULL or invalid, return will be NULL
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_AppendInstance(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, const EFI_DEVICE_PATH_PROTOCOL * DevicePathInstance);

// Copy first instance in DevicePathInstance, and set DevicePathInstance to next instance
// If this is last instance, DevicePathInstance will be se to NULL
// If return is not NULL and DevicePathInstanceSize is not NULL, it will be set to returned DevicePath size
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_GetNextInstance(EFI_DEVICE_PATH_PROTOCOL **DevicePathInstance, UINTN *DevicePathInstanceSize);

// Get copy of DevicePath without last node
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_GetParentPath(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);

// Create DeviceNode as specified
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_CreateDeviceNode(UINT8 NodeType, UINT8 NodeSubType, UINT16 NodeLength);

// Return DeviceNode in DevicePath, search is stopped on end of instance
// If return is not NULL, returned value is pointer to DeviceNode inside given DevicePath
const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_FirstNodeByType(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, UINT8 NodeType, UINT8 NodeSubType);

// Return next DeviceNode in DevicePath, first node is ignored and search is stopped on end of instance
// It return is not NULL, returned value is pointer to DeviceNode inside given DevicePath
const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_NextNode(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);
const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_NextNodeByType(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, UINT8 NodeType, UINT8 NodeSubType);

// Return last DeviceNode in DevicePath, search is stopped on end of instance
// If return is not NULL, returned value is pointer to DeviceNode inside given DevicePath
const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_LastNode(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);
const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_LastNodeByType(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, UINT8 NodeType, UINT8 NodeSubType);

// If given DevicePath contains multiple Instances, return will be TRUE
BOOLEAN EFIAPI _F_DEVPATH_IsMultiInstance(const EFI_DEVICE_PATH_PROTOCOL * DevicePath);

// Will convert binary DeviceNode to textual representation
SINTN EFIAPI _F_DEVPATH_NodeToTextU(CHAR8 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);
SINTN EFIAPI _F_DEVPATH_NodeToTextW(CHAR16 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);
CHAR8 * EFIAPI _F_DEVPATH_NodeToTextDU(const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);
CHAR16 * EFIAPI _F_DEVPATH_NodeToTextDW(const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);

// Will convert binary DevicePath to textual representation
SINTN EFIAPI _F_DEVPATH_ToTextU(CHAR8 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DevicePath, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);
SINTN EFIAPI _F_DEVPATH_ToTextW(CHAR16 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DevicePath, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);
CHAR8 * EFIAPI _F_DEVPATH_ToTextDU(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);
CHAR16 * EFIAPI _F_DEVPATH_ToTextDW(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);

// Will convert textual representation to DeviceNode
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_NodeFromText(const CHAR16 * TextDeviceNode);

// Will convert textual representation to DevicePath
EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_FromText(const CHAR16 * TextDevicePath);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_DEVPATH
//------------------------------------------------------------------------------
