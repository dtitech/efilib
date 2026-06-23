//------------------------------------------------------------------------------
// @file
// EFI Global Variable GUID
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_GLOBAL_VARIABLE
#define _H_EFI_GLOBAL_VARIABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_GLOBAL_VARIABLE            { 0x8BE4DF61, 0x93CA, 0x11D2, { 0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C } }

#define EFI_OS_INDICATIONS_BOOT_TO_FW_UI                   0x0000000000000001
#define EFI_OS_INDICATIONS_TIMESTAMP_REVOCATION            0x0000000000000002
#define EFI_OS_INDICATIONS_FILE_CAPSULE_DELIVERY_SUPPORTED 0x0000000000000004
#define EFI_OS_INDICATIONS_FMP_CAPSULE_SUPPORTED           0x0000000000000008
#define EFI_OS_INDICATIONS_CAPSULE_RESULT_VAR_SUPPORTED    0x0000000000000010
#define EFI_OS_INDICATIONS_START_OS_RECOVERY               0x0000000000000020
#define EFI_OS_INDICATIONS_START_PLATFORM_RECOVERY         0x0000000000000040
#define EFI_OS_INDICATIONS_JSON_CONFIG_DATA_REFRESH        0x0000000000000080

//------------------------------------------------------------------------------

// "AuditMode" (BS,RT) UINT8
// Whether the system is operating in Audit Mode (1) or not (0). All other values are reserved.
// Should be treated as read-only except when DeployedMode is 0. Always becomes read-only after ExitBootServices() is called.
#define EFI_AUDIT_MODE_VARIABLE_NAME                  L"AuditMode"

// "Boot####" (NV,BS,RT) EFI_LOAD_OPTION
// A boot load option. #### is a printed hex value. No 0x or h is included in the hex value.
#define EFI_BOOT_VARIABLE_PREFIX                      L"Boot"

// "BootCurrent" (BS,RT) UINT16
// The boot option that was selected for the current boot.
#define EFI_BOOT_CURRENT_VARIABLE_NAME                L"BootCurrent"

// "BootNext" (NV,BS,RT) UINT16
// The boot option for the next boot only.
#define EFI_BOOT_NEXT_VARIABLE_NAME                   L"BootNext"

// "BootOrder" (NV,BS,RT) UINT16[]
// The ordered boot option load list.
#define EFI_BOOT_ORDER_VARIABLE_NAME                  L"BootOrder"

// "BootOptionSupport" (BS,RT) UINT32
// The types of boot options supported by the boot manager.
// Should be treated as read-only.
#define EFI_BOOT_OPTION_SUPPORT_VARIABLE_NAME         L"BootOptionSupport"

// "ConIn" (NV,BS,RT) EFI_DEVICE_PATH_PROTOCOL
// The device path of the default input console.
#define EFI_CON_IN_VARIABLE_NAME                      L"ConIn"

// "ConInDev" (BS,RT) EFI_DEVICE_PATH_PROTOCOL
// The device path of all possible console input devices.
#define EFI_CON_IN_DEV_VARIABLE_NAME                  L"ConInDev"

// "ConOut" (NV,BS,RT) EFI_DEVICE_PATH_PROTOCOL
// The device path of the default output console.
#define EFI_CON_OUT_VARIABLE_NAME                     L"ConOut"

// "ConOutDev" (BS,RT) EFI_DEVICE_PATH_PROTOCOL
// The device path of all possible console output devices.
#define EFI_CON_OUT_DEV_VARIABLE_NAME                 L"ConOutDev"

// "dbDefault" (BS,RT)
// The OEM’s default secure boot signature store.
// Should be treated as read-only.
#define EFI_DB_DEFAULT_VARIABLE_NAME                  L"dbDefault"

// "dbrDefault" (BS,RT)
// The OEM’s default OS Recovery signature store.
// Should be treated as read-only.
#define EFI_DBR_DEFAULT_VARIABLE_NAME                 L"dbrDefault"

// "dbtDefault" (BS,RT)
// The OEM’s default secure boot timestamp signature store.
// Should be treated as read-only.
#define EFI_DBT_DEFAULT_VARIABLE_NAME                 L"dbtDefault"

// "dbxDefault" (BS,RT)
// The OEM’s default secure boot blacklist signature store.
// Should be treated as read-only.
#define EFI_DBX_DEFAULT_VARIABLE_NAME                 L"dbxDefault"

// "DeployedMode" (BS,RT) UINT8
// Whether the system is operating in Deployed Mode (1) or not (0). All other values are reserved.
// Should be treated as read-only when its value is 1. Always becomes read-only after ExitBootServices() is called.
#define EFI_DEPLOYED_MODE_VARIABLE_NAME               L"DeployedMode"

// "devAuthBoot" (BS,RT) UINT8
// Whether the platform firmware is operating in device authentication boot mode (1) or not (0).
// All other values are reserved. Should be treated as read-only.
#define EFI_DEV_AUTH_BOOT_VARIABLE_NAME               L"devAuthBoot"

// "devdbDefault" (BS,RT)
// The OEM’s default device authentication signature store.
// Should be treated as read-only.
#define EFI_DEV_DB_DEFAULT_VARIABLE_NAME              L"devdbDefault"

// "Driver####" (NV,BS,RT) EFI_LOAD_OPTION
// A driver load option. #### is a printed hex value.
#define EFI_DRIVER_VARIABLE_PREFIX                    L"Driver"

// "DriverOrder" (NV,BS,RT) UINT16[]
// The ordered driver load option list.
#define EFI_DRIVER_ORDER_VARIABLE_NAME                L"DriverOrder"

// "ErrOut" (NV,BS,RT) EFI_DEVICE_PATH_PROTOCOL
// The device path of the default error output device.
#define EFI_ERR_OUT_VARIABLE_NAME                     L"ErrOut"

// "ErrOutDev" (BS,RT) EFI_DEVICE_PATH_PROTOCOL
// The device path of all possible error output devices.
#define EFI_ERR_OUT_DEV_VARIABLE_NAME                 L"ErrOutDev"

// "HwErrRecSupport" (NV,BS,RT) UINT16
// Identifies the level of hardware error record persistence support implemented by the platform.
// This variable is only modified by firmware and is read-only to the OS.
#define EFI_HW_ERR_REC_SUPPORT_VARIABLE_NAME          L"HwErrRecSupport"

// "KEK" (NV,BS,RT,AT)
// The Key Exchange Key Signature Database.
#define EFI_KEK_VARIABLE_NAME                         L"KEK"

// "KEKDefault" (BS,RT)
// The OEM’s default Key Exchange Key Signature Database.
// Should be treated as read-only.
#define EFI_KEK_DEFAULT_VARIABLE_NAME                 L"KEKDefault"

// "Key####" (NV,BS,RT) EFI_KEY_OPTION
// Describes hot key relationship with a Boot#### load option.
#define EFI_KEY_VARIABLE_PREFIX                       L"Key"

// "OsIndications" (NV,BS,RT) UINT64
// Allows the OS to request the firmware to enable certain features and to take certain actions.
#define EFI_OS_INDICATIONS_VARIABLE_NAME              L"OsIndications"

// "OsIndicationsSupported" (BS,RT) UINT64
// Allows the firmware to indicate supported features and actions to the OS.
#define EFI_OS_INDICATIONS_SUPPORTED_VARIABLE_NAME    L"OsIndicationsSupported"

// "OsRecoveryOrder" (BS,RT,NV,AT) EFI_GUID[]
// OS-specified recovery options.
#define EFI_OS_RECOVERY_ORDER_VARIABLE_NAME           L"OsRecoveryOrder"

// "PK" (NV,BS,RT,AT)
// The public Platform Key.
#define EFI_PK_VARIABLE_NAME                          L"PK"

// "PKDefault" (BS,RT)
// The OEM’s default public Platform Key.
// Should be treated as read-only.
#define EFI_PK_DEFAULT_VARIABLE_NAME                  L"PKDefault"

// EFI [DEPRECATED]
// "LangCodes" (BS,RT) CHAR8[] NUL terminated ASCII array of 3 character ISO-639-2 language codes
// The language codes that the firmware supports.
#define EFI_LANG_CODES_VARIABLE_NAME                  L"LangCodes"

// UEFI
// "PlatformLangCodes" (BS,RT) CHAR8[] NUL terminated ASCII separated by ';'
// The language codes that the firmware supports.
#define EFI_PLATFORM_LANG_CODES_VARIABLE_NAME         L"PlatformLangCodes"

// EFI [DEPRECATED]
// "Lang" (NV,BS,RT) CHAR8[] NUL terminated 3 character ISO-639-2 language code
// The language code that the system is configured for.
#define EFI_LANG_VARIABLE_NAME                        L"Lang"

// UEFI
// "PlatformLang" (NV,BS,RT) CHAR8[] NUL terminated
// The language code that the system is configured for.
#define EFI_PLATFORM_LANG_VARIABLE_NAME               L"PlatformLang"

// "PlatformRecovery####" (BS,RT) EFI_LOAD_OPTION
// Platform-specified recovery options. These variables are only modified by firmware and are read-only to the OS.
#define EFI_PLATFORM_RECOVERY_VARIABLE_PREFIX         L"PlatformRecovery"

// "SignatureSupport" (BS,RT) EFI_GUID[]
// Array of GUIDs representing the type of signatures supported by the platform firmware.
// Should be treated as read-only.
#define EFI_SIGNATURE_SUPPORT_VARIABLE_NAME           L"SignatureSupport"

// "SecureBoot" (BS,RT) UINT8
// Whether the platform firmware is operating in Secure boot mode (1) or not (0). All other values are reserved.
// Should be treated as read-only.
#define EFI_SECURE_BOOT_VARIABLE_NAME                 L"SecureBoot"

// "SetupMode" (BS,RT) UINT8
// Whether the system should require authentication on SetVariable() requests to Secure Boot policy variables (0) or not (1).
// Should be treated as read-only. The system is in “Setup Mode” when SetupMode==1, AuditMode==0, and DeployedMode==0.
#define EFI_SETUP_MODE_VARIABLE_NAME                  L"SetupMode"

// "SysPrep####" (NV,BS,RT) EFI_LOAD_OPTION
// A System Prep application load option containing an EFI_LOAD_OPTION descriptor. #### is a printed hex value.
#define EFI_SYS_PREP_VARIABLE_PREFIX                  L"SysPrep"

// "SysPrepOrder" (NV,BS,RT) UINT16[]
// The ordered System Prep Application load option list.
#define EFI_SYS_PREP_ORDER_VARIABLE_NAME              L"SysPrepOrder"

// "Timeout" (NV,BS,RT) UINT16
// The firmware’s boot managers timeout, in seconds, before initiating the default boot selection.
#define EFI_TIMEOUT_VARIABLE_NAME                     L"Timeout"

// "VendorKeys" (BS,RT) UINT8
// Whether the system is configured to use only vendor-provided keys or not.
// Should be treated as read-only.
#define EFI_VENDOR_KEYS_VARIABLE_NAME                 L"VendorKeys"

//------------------------------------------------------------------------------
#endif // _H_EFI_GLOBAL_VARIABLE
//------------------------------------------------------------------------------
