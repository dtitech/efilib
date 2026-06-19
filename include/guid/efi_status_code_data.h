//------------------------------------------------------------------------------
// @file
// EFI Status Code Data
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_STATUS_CODE_DATA
#define _H_EFI_STATUS_CODE_DATA
//------------------------------------------------------------------------------
#include <protocol/efi_cpu_arch.h>
#include <protocol/efi_device_path.h>
#include <protocol/efi_hii_database.h>
//------------------------------------------------------------------------------

#define EFI_STATUS_CODE_DATA_TYPE_STRING_GUID { 0x92D11080, 0x496F, 0x4D95, { 0xBE, 0x7E, 0x03, 0x74, 0x88, 0x38, 0x2B, 0x0A } }
#define EFI_STATUS_CODE_SPECIFIC_DATA_GUID    { 0x335984BD, 0xE805, 0x409A, { 0xB8, 0xF8, 0xD2, 0x7E, 0xCE, 0x5F, 0xF7, 0xA6 } }

#define EFI_STATUS_CODE_TYPE_MASK                          0x000000FF
#define EFI_STATUS_CODE_SEVERITY_MASK                      0xFF000000
#define EFI_STATUS_CODE_RESERVED_MASK                      0x00FFFF00

#define EFI_PROGRESS_CODE                                  0x00000001
#define EFI_ERROR_CODE                                     0x00000002
#define EFI_DEBUG_CODE                                     0x00000003

#define EFI_ERROR_MINOR                                    0x40000000
#define EFI_ERROR_MAJOR                                    0x80000000
#define EFI_ERROR_UNRECOVERED                              0x90000000
#define EFI_ERROR_UNCONTAINED                              0xa0000000

#define EFI_STATUS_CODE_CLASS_MASK                         0xFF000000
#define EFI_STATUS_CODE_SUBCLASS_MASK                      0x00FF0000
#define EFI_STATUS_CODE_OPERATION_MASK                     0x0000FFFF

// General partitioning scheme for Progress and Error Codes
#define EFI_SUBCLASS_SPECIFIC                              0x1000
#define EFI_OEM_SPECIFIC                                   0x8000

// Debug Code definitions for all classes and subclass
#define EFI_DC_UNSPECIFIED                                 0x0

// Class definitions
#define EFI_COMPUTING_UNIT                                 0x00000000
#define EFI_PERIPHERAL                                     0x01000000
#define EFI_IO_BUS                                         0x02000000
#define EFI_SOFTWARE                                       0x03000000

// Computing Unit Subclass definitions
#define EFI_COMPUTING_UNIT_UNSPECIFIED                     (EFI_COMPUTING_UNIT | 0x00000000)
#define EFI_COMPUTING_UNIT_HOST_PROCESSOR                  (EFI_COMPUTING_UNIT | 0x00010000)
#define EFI_COMPUTING_UNIT_FIRMWARE_PROCESSOR              (EFI_COMPUTING_UNIT | 0x00020000)
#define EFI_COMPUTING_UNIT_IO_PROCESSOR                    (EFI_COMPUTING_UNIT | 0x00030000)
#define EFI_COMPUTING_UNIT_CACHE                           (EFI_COMPUTING_UNIT | 0x00040000)
#define EFI_COMPUTING_UNIT_MEMORY                          (EFI_COMPUTING_UNIT | 0x00050000)
#define EFI_COMPUTING_UNIT_CHIPSET                         (EFI_COMPUTING_UNIT | 0x00060000)

// Computing Unit Class Progress Code definitions
#define EFI_CU_PC_INIT_BEGIN                               0x00000000
#define EFI_CU_PC_INIT_END                                 0x00000001

// Computing Unit Host Processor Subclass Progress Code
#define EFI_CU_HP_PC_POWER_ON_INIT                         (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_CU_HP_PC_CACHE_INIT                            (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_CU_HP_PC_RAM_INIT                              (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_CU_HP_PC_MEMORY_CONTROLLER_INIT                (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_CU_HP_PC_IO_INIT                               (EFI_SUBCLASS_SPECIFIC | 0x00000004)
#define EFI_CU_HP_PC_BSP_SELECT                            (EFI_SUBCLASS_SPECIFIC | 0x00000005)
#define EFI_CU_HP_PC_BSP_RESELECT                          (EFI_SUBCLASS_SPECIFIC | 0x00000006)
#define EFI_CU_HP_PC_AP_INIT                               (EFI_SUBCLASS_SPECIFIC | 0x00000007)
#define EFI_CU_HP_PC_SMM_INIT                              (EFI_SUBCLASS_SPECIFIC | 0x00000008)

// Computing Unit Cache Subclass Progress Code definitions
#define EFI_CU_CACHE_PC_PRESENCE_DETECT                    (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_CU_CACHE_PC_CONFIGURATION                      (EFI_SUBCLASS_SPECIFIC | 0x00000001)

// Computing Unit Memory Subclass Progress Code definitions
#define EFI_CU_MEMORY_PC_SPD_READ                          (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_CU_MEMORY_PC_PRESENCE_DETECT                   (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_CU_MEMORY_PC_TIMING                            (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_CU_MEMORY_PC_CONFIGURING                       (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_CU_MEMORY_PC_OPTIMIZING                        (EFI_SUBCLASS_SPECIFIC | 0x00000004)
#define EFI_CU_MEMORY_PC_INIT                              (EFI_SUBCLASS_SPECIFIC | 0x00000005)
#define EFI_CU_MEMORY_PC_TEST                              (EFI_SUBCLASS_SPECIFIC | 0x00000006)

// Computing Unit Chipset Subclass Progress Code definitions
#define EFI_CHIPSET_PC_PEI_CAR_SB_INIT                     (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_CHIPSET_PC_PEI_CAR_NB_INIT                     (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_CHIPSET_PC_PEI_MEM_SB_INIT                     (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_CHIPSET_PC_PEI_MEM_NB_INIT                     (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_CHIPSET_PC_DXE_HB_INIT                         (EFI_SUBCLASS_SPECIFIC | 0x00000004)
#define EFI_CHIPSET_PC_DXE_NB_INIT                         (EFI_SUBCLASS_SPECIFIC | 0x00000005)
#define EFI_CHIPSET_PC_DXE_NB_SMM_INIT                     (EFI_SUBCLASS_SPECIFIC | 0x00000006)
#define EFI_CHIPSET_PC_DXE_SB_RT_INIT                      (EFI_SUBCLASS_SPECIFIC | 0x00000007)
#define EFI_CHIPSET_PC_DXE_SB_INIT                         (EFI_SUBCLASS_SPECIFIC | 0x00000008)
#define EFI_CHIPSET_PC_DXE_SB_SMM_INIT                     (EFI_SUBCLASS_SPECIFIC | 0x00000009)
#define EFI_CHIPSET_PC_DXE_SB_DEVICES_INIT                 (EFI_SUBCLASS_SPECIFIC | 0x0000000A)

// Computing Unit Class Error Code definitions
#define EFI_CU_EC_NON_SPECIFIC                             0x00000000
#define EFI_CU_EC_DISABLED                                 0x00000001
#define EFI_CU_EC_NOT_SUPPORTED                            0x00000002
#define EFI_CU_EC_NOT_DETECTED                             0x00000003
#define EFI_CU_EC_NOT_CONFIGURED                           0x00000004

// Computing Unit Host Processor Subclass Error Code definitions
#define EFI_CU_HP_EC_INVALID_TYPE                          (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_CU_HP_EC_INVALID_SPEED                         (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_CU_HP_EC_MISMATCH                              (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_CU_HP_EC_TIMER_EXPIRED                         (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_CU_HP_EC_SELF_TEST                             (EFI_SUBCLASS_SPECIFIC | 0x00000004)
#define EFI_CU_HP_EC_INTERNAL                              (EFI_SUBCLASS_SPECIFIC | 0x00000005)
#define EFI_CU_HP_EC_THERMAL                               (EFI_SUBCLASS_SPECIFIC | 0x00000006)
#define EFI_CU_HP_EC_LOW_VOLTAGE                           (EFI_SUBCLASS_SPECIFIC | 0x00000007)
#define EFI_CU_HP_EC_HIGH_VOLTAGE                          (EFI_SUBCLASS_SPECIFIC | 0x00000008)
#define EFI_CU_HP_EC_CACHE                                 (EFI_SUBCLASS_SPECIFIC | 0x00000009)
#define EFI_CU_HP_EC_MICROCODE_UPDATE                      (EFI_SUBCLASS_SPECIFIC | 0x0000000A)
#define EFI_CU_HP_EC_CORRECTABLE                           (EFI_SUBCLASS_SPECIFIC | 0x0000000B)
#define EFI_CU_HP_EC_UNCORRECTABLE                         (EFI_SUBCLASS_SPECIFIC | 0x0000000C)
#define EFI_CU_HP_EC_NO_MICROCODE_UPDATE                   (EFI_SUBCLASS_SPECIFIC | 0x0000000D)

// Computing Unit Firmware Processor Subclass Error Code
#define EFI_CU_FP_EC_HARD_FAIL                             (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_CU_FP_EC_SOFT_FAIL                             (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_CU_FP_EC_COMM_ERROR                            (EFI_SUBCLASS_SPECIFIC | 0x00000002)

// Computing Unit Cache Subclass Error Code definitions
#define EFI_CU_CACHE_EC_INVALID_TYPE                       (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_CU_CACHE_EC_INVALID_SPEED                      (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_CU_CACHE_EC_INVALID_SIZE                       (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_CU_CACHE_EC_MISMATCH                           (EFI_SUBCLASS_SPECIFIC | 0x00000003)

// Computing Unit Memory Subclass Error Code definitions
#define EFI_CU_MEMORY_EC_INVALID_TYPE                      (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_CU_MEMORY_EC_INVALID_SPEED                     (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_CU_MEMORY_EC_CORRECTABLE                       (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_CU_MEMORY_EC_UNCORRECTABLE                     (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_CU_MEMORY_EC_SPD_FAIL                          (EFI_SUBCLASS_SPECIFIC | 0x00000004)
#define EFI_CU_MEMORY_EC_INVALID_SIZE                      (EFI_SUBCLASS_SPECIFIC | 0x00000005)
#define EFI_CU_MEMORY_EC_MISMATCH                          (EFI_SUBCLASS_SPECIFIC | 0x00000006)
#define EFI_CU_MEMORY_EC_S3_RESUME_FAIL                    (EFI_SUBCLASS_SPECIFIC | 0x00000007)
#define EFI_CU_MEMORY_EC_UPDATE_FAIL                       (EFI_SUBCLASS_SPECIFIC | 0x00000008)
#define EFI_CU_MEMORY_EC_NONE_DETECTED                     (EFI_SUBCLASS_SPECIFIC | 0x00000009)
#define EFI_CU_MEMORY_EC_NONE_USEFUL                       (EFI_SUBCLASS_SPECIFIC | 0x0000000A)

// Computing Unit Chipset Subclass Error Code definitions
#define EFI_CHIPSET_EC_BAD_BATTERY                         (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_CHIPSET_EC_DXE_NB_ERROR                        (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_CHIPSET_EC_DXE_SB_ERROR                        (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_CHIPSET_EC_INTRUDER_DETECT                     (EFI_SUBCLASS_SPECIFIC | 0x00000003)

// EFI_COMPUTING_UNIT_MISMATCH_ATTRIBUTES
#define EFI_COMPUTING_UNIT_MISMATCH_SPEED                  0x0001
#define EFI_COMPUTING_UNIT_MISMATCH_FSB_SPEED              0x0002
#define EFI_COMPUTING_UNIT_MISMATCH_FAMILY                 0x0004
#define EFI_COMPUTING_UNIT_MISMATCH_MODEL                  0x0008
#define EFI_COMPUTING_UNIT_MISMATCH_STEPPING               0x0010
#define EFI_COMPUTING_UNIT_MISMATCH_CACHE_SIZE             0x0020
#define EFI_COMPUTING_UNIT_MISMATCH_OEM1                   0x1000
#define EFI_COMPUTING_UNIT_MISMATCH_OEM2                   0x2000
#define EFI_COMPUTING_UNIT_MISMATCH_OEM3                   0x4000
#define EFI_COMPUTING_UNIT_MISMATCH_OEM4                   0x8000

// The reason a processor was disabled
#define EFI_CPU_CAUSE_INTERNAL_ERROR                       0x0001
#define EFI_CPU_CAUSE_THERMAL_ERROR                        0x0002
#define EFI_CPU_CAUSE_SELFTEST_FAILURE                     0x0004
#define EFI_CPU_CAUSE_PREBOOT_TIMEOUT                      0x0008
#define EFI_CPU_CAUSE_FAILED_TO_START                      0x0010
#define EFI_CPU_CAUSE_CONFIG_ERROR                         0x0020
#define EFI_CPU_CAUSE_USER_SELECTION                       0x0080
#define EFI_CPU_CAUSE_BY_ASSOCIATION                       0x0100
#define EFI_CPU_CAUSE_UNSPECIFIED                          0x8000

// Memory Error Granularities
#define EFI_MEMORY_ERROR_OTHER                             0x01
#define EFI_MEMORY_ERROR_UNKNOWN                           0x02
#define EFI_MEMORY_ERROR_DEVICE                            0x03
#define EFI_MEMORY_ERROR_PARTITION                         0x04

// Memory Error Operations
#define EFI_MEMORY_OPERATION_OTHER                         0x01
#define EFI_MEMORY_OPERATION_UNKNOWN                       0x02
#define EFI_MEMORY_OPERATION_READ                          0x03
#define EFI_MEMORY_OPERATION_WRITE                         0x04
#define EFI_MEMORY_OPERATION_PARTIAL_WRITE                 0x05

// Definitions to describe Group Operations
#define EFI_MULTIPLE_MEMORY_DEVICE_OPERATION               0xFFFE
#define EFI_ALL_MEMORY_DEVICE_OPERATION                    0xFFFF
#define EFI_MULTIPLE_MEMORY_ARRAY_OPERATION                0xFFFE
#define EFI_ALL_MEMORY_ARRAY_OPERATION                     0xFFFF

// Peripheral Subclass definitions
#define EFI_PERIPHERAL_UNSPECIFIED                         (EFI_PERIPHERAL | 0x00000000)
#define EFI_PERIPHERAL_KEYBOARD                            (EFI_PERIPHERAL | 0x00010000)
#define EFI_PERIPHERAL_MOUSE                               (EFI_PERIPHERAL | 0x00020000)
#define EFI_PERIPHERAL_LOCAL_CONSOLE                       (EFI_PERIPHERAL | 0x00030000)
#define EFI_PERIPHERAL_REMOTE_CONSOLE                      (EFI_PERIPHERAL | 0x00040000)
#define EFI_PERIPHERAL_SERIAL_PORT                         (EFI_PERIPHERAL | 0x00050000)
#define EFI_PERIPHERAL_PARALLEL_PORT                       (EFI_PERIPHERAL | 0x00060000)
#define EFI_PERIPHERAL_FIXED_MEDIA                         (EFI_PERIPHERAL | 0x00070000)
#define EFI_PERIPHERAL_REMOVABLE_MEDI A                    (EFI_PERIPHERAL | 0x00080000)
#define EFI_PERIPHERAL_AUDIO_INPUT                         (EFI_PERIPHERAL | 0x00090000)
#define EFI_PERIPHERAL_AUDIO_OUTPUT                        (EFI_PERIPHERAL | 0x000A0000)
#define EFI_PERIPHERAL_LCD_DEVICE                          (EFI_PERIPHERAL | 0x000B0000)
#define EFI_PERIPHERAL_NETWORK                             (EFI_PERIPHERAL | 0x000C0000)
#define EFI_PERIPHERAL_DOCKING                             (EFI_PERIPHERAL | 0x000D0000)
#define EFI_PERIPHERAL_TPM                                 (EFI_PERIPHERAL | 0x000E0000)

// Peripheral Class Progress Code definitions
#define EFI_P_PC_INIT                                      0x00000000
#define EFI_P_PC_RESET                                     0x00000001
#define EFI_P_PC_DISABLE                                   0x00000002
#define EFI_P_PC_PRESENCE_DETECT                           0x00000003
#define EFI_P_PC_ENABLE                                    0x00000004
#define EFI_P_PC_RECONFIG                                  0x00000005
#define EFI_P_PC_DETECTED                                  0x00000006
#define EFI_P_PC_REMOVED                                   0x00000007

// Peripheral Class Keyboard Subclass Progress Code definitions
#define EFI_P_KEYBOARD_PC_CLEAR_BUFFER                     (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_P_KEYBOARD_PC_SELF_TEST                        (EFI_SUBCLASS_SPECIFIC | 0x00000001)

// Peripheral Class Mouse Subclass Progress Code definitions
#define EFI_P_MOUSE_PC_SELF_TEST                           (EFI_SUBCLASS_SPECIFIC | 0x00000000)

// Peripheral Class Serial Port Subclass Progress Code definitions
#define EFI_P_SERIAL_PORT_PC_CLEAR_BUFFER                  (EFI_SUBCLASS_SPECIFIC | 0x00000000)

// Peripheral Class Error Code definitions
#define EFI_P_EC_NON_SPECIFIC                              0x00000000
#define EFI_P_EC_DISABLED                                  0x00000001
#define EFI_P_EC_NOT_SUPPORTED                             0x00000002
#define EFI_P_EC_NOT_DETECTED                              0x00000003
#define EFI_P_EC_NOT_CONFIGURED                            0x00000004
#define EFI_P_EC_INTERFACE_ERROR                           0x00000005
#define EFI_P_EC_CONTROLLER_ERROR                          0x00000006
#define EFI_P_EC_INPUT_ERROR                               0x00000007
#define EFI_P_EC_OUTPUT_ERROR                              0x00000008
#define EFI_P_EC_RESOURCE_CONFLICT                         0x00000009

// Peripheral Class Keyboard Subclass Error Code definitions
#define EFI_P_KEYBOARD_EC_LOCKED                           (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_P_KEYBOARD_EC_STUCK_KEY                        (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_P_KEYBOARD_EC_BUFFER_FULL                      (EFI_SUBCLASS_SPECIFIC | 0x00000002)

// Peripheral Class Mouse Subclass Error Code definitions
#define EFI_P_MOUSE_EC_LOCKED                              (EFI_SUBCLASS_SPECIFIC | 0x00000000)

// IO Bus Subclass definitions
#define EFI_IO_BUS_UNSPECIFIED                             (EFI_IO_BUS | 0x00000000)
#define EFI_IO_BUS_PCI                                     (EFI_IO_BUS | 0x00010000)
#define EFI_IO_BUS_USB                                     (EFI_IO_BUS | 0x00020000)
#define EFI_IO_BUS_IBA                                     (EFI_IO_BUS | 0x00030000)
#define EFI_IO_BUS_AGP                                     (EFI_IO_BUS | 0x00040000)
#define EFI_IO_BUS_PC_CARD                                 (EFI_IO_BUS | 0x00050000)
#define EFI_IO_BUS_LPC                                     (EFI_IO_BUS | 0x00060000)
#define EFI_IO_BUS_SCSI                                    (EFI_IO_BUS | 0x00070000)
#define EFI_IO_BUS_ATA_ATAPI                               (EFI_IO_BUS | 0x00080000)
#define EFI_IO_BUS_FC                                      (EFI_IO_BUS | 0x00090000)
#define EFI_IO_BUS_IP_NETWORK                              (EFI_IO_BUS | 0x000A0000)
#define EFI_IO_BUS_SMBUS                                   (EFI_IO_BUS | 0x000B0000)
#define EFI_IO_BUS_I2C                                     (EFI_IO_BUS | 0x000C0000)

// IO Bus Class Progress Code definitions
#define EFI_IOB_PC_INIT                                    0x00000000
#define EFI_IOB_PC_RESET                                   0x00000001
#define EFI_IOB_PC_DISABLE                                 0x00000002
#define EFI_IOB_PC_DETECT                                  0x00000003
#define EFI_IOB_PC_ENABLE                                  0x00000004
#define EFI_IOB_PC_RECONFIG                                0x00000005
#define EFI_IOB_PC_HOTPLUG                                 0x00000006

// IO Bus Class PCI Subclass Progress Code definitions
#define EFI_IOB_PCI_BUS_ENUM                               (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_IOB_PCI_RES_ALLOC                              (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_IOB_PCI_HPC_INIT                               (EFI_SUBCLASS_SPECIFIC | 0x00000002)

// IO Bus Class ATA/ATAPI Subclass Progress Code definitions
#define EFI_IOB_ATA_BUS_SMART_ENABLE                       (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_IOB_ATA_BUS_SMART_DISABLE                      (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_IOB_ATA_BUS_SMART_OVERTHRESHOLD                (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_IOB_ATA_BUS_SMART_UNDERTHRESHOLD               (EFI_SUBCLASS_SPECIFIC | 0x00000003)

// IO Bus Class Error Code definitions
#define EFI_IOB_EC_NON_SPECIFIC                            0x00000000
#define EFI_IOB_EC_DISABLED                                0x00000001
#define EFI_IOB_EC_NOT_SUPPORTED                           0x00000002
#define EFI_IOB_EC_NOT_DETECTED                            0x00000003
#define EFI_IOB_EC_NOT_CONFIGURED                          0x00000004
#define EFI_IOB_EC_INTERFACE_ERROR                         0x00000005
#define EFI_IOB_EC_CONTROLLER_ERROR                        0x00000006
#define EFI_IOB_EC_READ_ERROR                              0x00000007
#define EFI_IOB_EC_WRITE_ERROR                             0x00000008
#define EFI_IOB_EC_RESOURCE_CONFLICT                       0x00000009

// IO Bus Class PCI Subclass Error Code definitions
#define EFI_IOB_PCI_EC_PERR                                (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_IOB_PCI_EC_SERR                                (EFI_SUBCLASS_SPECIFIC | 0x00000001)

// IO Bus Class ATA/ATAPI Subclass Error Code definitions
#define EFI_IOB_ATA_BUS_SMART_NOTSUPPORTED                 (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_IOB_ATA_BUS_SMART_DISABLED                     (EFI_SUBCLASS_SPECIFIC | 0x00000001)

// Software Subclass definitions
#define EFI_SOFTWARE_UNSPECIFIED                           (EFI_SOFTWARE | 0x00000000)
#define EFI_SOFTWARE_SEC                                   (EFI_SOFTWARE | 0x00010000)
#define EFI_SOFTWARE_PEI_CORE                              (EFI_SOFTWARE | 0x00020000)
#define EFI_SOFTWARE_PEI_MODULE                            (EFI_SOFTWARE | 0x00030000)
#define EFI_SOFTWARE_DXE_CORE                              (EFI_SOFTWARE | 0x00040000)
#define EFI_SOFTWARE_DXE_BS_DRIVER                         (EFI_SOFTWARE | 0x00050000)
#define EFI_SOFTWARE_DXE_RT_DRIVER                         (EFI_SOFTWARE | 0x00060000)
#define EFI_SOFTWARE_SMM_DRIVER                            (EFI_SOFTWARE | 0x00070000)
#define EFI_SOFTWARE_EFI_APPLICATION                       (EFI_SOFTWARE | 0x00080000)
#define EFI_SOFTWARE_EFI_OS_LOADER                         (EFI_SOFTWARE | 0x00090000)
#define EFI_SOFTWARE_RT                                    (EFI_SOFTWARE | 0x000A0000)
#define EFI_SOFTWARE_AL                                    (EFI_SOFTWARE | 0x000B0000)
#define EFI_SOFTWARE_EBC_EXCEPTION                         (EFI_SOFTWARE | 0x000C0000)
#define EFI_SOFTWARE_IA32_EXCEPTION                        (EFI_SOFTWARE | 0x000D0000)
#define EFI_SOFTWARE_IPF_EXCEPTION                         (EFI_SOFTWARE | 0x000E0000)
#define EFI_SOFTWARE_PEI_SERVICE                           (EFI_SOFTWARE | 0x000F0000
#define EFI_SOFTWARE_EFI_BOOT_SERVICE                      (EFI_SOFTWARE | 0x00100000)
#define EFI_SOFTWARE_EFI_RUNTIME_SERVICE                   (EFI_SOFTWARE | 0x00110000)
#define EFI_SOFTWARE_EFI_DXE_SERVICE                       (EFI_SOFTWARE | 0x00120000)
#define EFI_SOFTWARE_X64_EXCEPTION                         (EFI_SOFTWARE | 0x00130000)
#define EFI_SOFTWARE_ARM_EXCEPTION                         (EFI_SOFTWARE | 0x00140000)
#define EFI_SOFTWARE_AARCH64_EXCEPTION                     (EFI_SOFTWARE | 0x00150000)

// Software Class Progress Code definitions
#define EFI_SW_PC_INIT                                     0x00000000
#define EFI_SW_PC_LOAD                                     0x00000001
#define EFI_SW_PC_INIT_BEGIN                               0x00000002
#define EFI_SW_PC_INIT_END                                 0x00000003
#define EFI_SW_PC_AUTHENTICATE_BEGIN                       0x00000004
#define EFI_SW_PC_AUTHENTICATE_END                         0x00000005
#define EFI_SW_PC_INPUT_WAIT                               0x00000006
#define EFI_SW_PC_USER_SETUP                               0x00000007

// Software Class SEC Subclass Progress Code definitions
#define EFI_SW_SEC_PC_ENTRY_POINT                          (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_SEC_PC_HANDOFF_TO_NEXT                      (EFI_SUBCLASS_SPECIFIC | 0x00000001)

// Software Class PEI Foundation Subclass Progress Code
#define EFI_SW_PEI_CORE_PC_ENTRY_POINT                     (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_PEI_CORE_PC_HANDOFF_TO_NEXT                 (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_SW_PEI_CORE_PC_RETURN_TO_LAST                  (EFI_SUBCLASS_SPECIFIC | 0x00000002)

// Software Class PEI Module Subclass Progress Code definitions
#define EFI_SW_PEI_PC_RECOVERY_BEGIN                       (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_PEI_PC_CAPSULE_LOAD                         (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_SW_PEI_PC_CAPSULE_START                        (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_SW_PEI_PC_RECOVERY_USER                        (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_SW_PEI_PC_RECOVERY_AUTO                        (EFI_SUBCLASS_SPECIFIC | 0x00000004)
#define EFI_SW_PEI_PC_S3_BOOT_SCRIPT                       (EFI_SUBCLASS_SPECIFIC | 0x00000005)
#define EFI_SW_PEI_PC_OS_WAKE                              (EFI_SUBCLASS_SPECIFIC | 0x00000006
#define EFI_SW_PEI_PC_S3_STARTED                           (EFI_SUBCLASS_SPECIFIC | 0x00000007)

// Software Class DXE Foundation Subclass Progress Code definitions
#define EFI_SW_DXE_CORE_PC_ENTRY_POINT                     (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_DXE_CORE_PC_HANDOFF_TO_NEXT                 (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_SW_DXE_CORE_PC_RETURN_TO_LAST                  (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_SW_DXE_CORE_PC_START_DRIVER                    (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_SW_DXE_CORE_PC_ARCH_READY                      (EFI_SUBCLASS_SPECIFIC | 0x00000004)

// Software Class DXE BS Driver Subclass Progress Code definitions
#define EFI_SW_DXE_BS_PC_LEGACY_OPROM_INIT                 (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_DXE_BS_PC_READY_TO_BOOT_EVENT               (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_SW_DXE_BS_PC_LEGACY_BOOT_EVENT                 (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_SW_DXE_BS_PC_EXIT_BOOT_SERVICES_EVENT          (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_SW_DXE_BS_PC_VIRTUAL_ADDRESS_CHANGE_EVENT      (EFI_SUBCLASS_SPECIFIC | 0x00000004)
#define EFI_SW_DXE_BS_PC_VARIABLE_SERVICES_INIT            (EFI_SUBCLASS_SPECIFIC | 0x00000005)
#define EFI_SW_DXE_BS_PC_VARIABLE_RECLAIM                  (EFI_SUBCLASS_SPECIFIC | 0x00000006)

// Software Class Error Code definitions
#define EFI_SW_EC_NON_SPECIFIC                             0x00000000
#define EFI_SW_EC_LOAD_ERROR                               0x00000001
#define EFI_SW_EC_INVALID_PARAMETER                        0x00000002
#define EFI_SW_EC_UNSUPPORTED                              0x00000003
#define EFI_SW_EC_INVALID_BUFFER                           0x00000004
#define EFI_SW_EC_OUT_OF_RESOURCES                         0x00000005
#define EFI_SW_EC_ABORTED                                  0x00000006
#define EFI_SW_EC_ILLEGAL_SOFTWARE_STATE                   0x00000007
#define EFI_SW_EC_ILLEGAL_HARDWARE_STATE                   0x00000008
#define EFI_SW_EC_START_ERROR                              0x00000009
#define EFI_SW_EC_BAD_DATE_TIME                            0x0000000A
#define EFI_SW_EC_CFG_INVALID                              0x0000000B
#define EFI_SW_EC_CFG_CLR_REQUEST                          0x0000000C
#define EFI_SW_EC_CFG_DEFAULT                              0x0000000D
#define EFI_SW_EC_PWD_INVALID                              0x0000000E
#define EFI_SW_EC_PWD_CLR_REQUEST                          0x0000000F
#define EFI_SW_EC_PWD_CLEARED                              0x00000010
#define EFI_SW_EC_EVENT_LOG_FULL                           0x00000011
#define EFI_SW_EC_WRITE_PROTECTED                          0x00000012
#define EFI_SW_EC_FV_CORRUPTED                             0x00000013
#define EFI_SW_EC_INCONSISTENT_MEMORY_MAP                  0x00000014

// Software Class PEI Foundation Subclass Error Code definitions
#define EFI_SW_PEI_CORE_EC_DXE_CORRUPT                     (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_PEI_CORE_EC_DXEIPL_NOT_FOUND                (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_SW_PEI_CORE_EC_MEMORY_NOT_INSTALLED            (EFI_SUBCLASS_SPECIFIC | 0x00000002)

// Software Class PEI Module Subclass Error Code definitions
#define EFI_SW_PEI_EC_NO_RECOVERY_CAPSULE                  (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_PEI_EC_INVALID_CAPSULE_DESCRIPTOR           (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_SW_PEI_EC_S3_RESUME_PPI_NOT_FOUND              (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_SW_PEI_EC_S3_BOOT_SCRIPT_ERROR                 (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_SW_PEI_EC_S3_OS_WAKE_ERROR                     (EFI_SUBCLASS_SPECIFIC | 0x00000004)
#define EFI_SW_PEI_EC_S3_RESUME_FAILED                     (EFI_SUBCLASS_SPECIFIC | 0x00000005)
#define EFI_SW_PEI_EC_RECOVERY_PPI_NOT_FOUND               (EFI_SUBCLASS_SPECIFIC | 0x00000006)
#define EFI_SW_PEI_EC_RECOVERY_FAILED                      (EFI_SUBCLASS_SPECIFIC | 0x00000007)
#define EFI_SW_PEI_EC_S3_RESUME_ERROR                      (EFI_SUBCLASS_SPECIFIC | 0x00000008)
#define EFI_SW_PEI_EC_INVALID_CAPSULE                      (EFI_SUBCLASS_SPECIFIC | 0x00000009)

// Software Class DXE Foundation Subclass Error Code definitions
#define EFI_SW_DXE_CORE_EC_NO_ARCH                         (EFI_SUBCLASS_SPECIFIC | 0x00000000)

// Software Class DXE Boot Service Driver Subclass Error Code definitions
#define EFI_SW_DXE_BS_EC_LEGACY_OPROM_NO_SPACE             (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_DXE_BS_EC_INVALID_PASSWORD                  (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_SW_DXE_BS_EC_BOOT_OPTION_LOAD_ERROR            (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_SW_DXE_BS_EC_BOOT_OPTION_FAILED                (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_SW_DXE_BS_EC_INVALID_IDE_PASSWORD              (EFI_SUBCLASS_SPECIFIC | 0x00000004)

// Software Class EBC Exception Subclass Error Code definitions
#define EFI_SW_EC_EBC_UNDEFINED                            0x00000000
#define EFI_SW_EC_EBC_DIVIDE_ERROR                         EXCEPT_EBC_DIVIDE_ERROR
#define EFI_SW_EC_EBC_DEBUG                                EXCEPT_EBC_DEBUG
#define EFI_SW_EC_EBC_DEBUG                                EXCEPT_EBC_DEBUG
#define EFI_SW_EC_EBC_BREAKPOINT                           EXCEPT_EBC_BREAKPOINT
#define EFI_SW_EC_EBC_OVERFLOW                             EXCEPT_EBC_OVERFLOW
#define EFI_SW_EC_EBC_INVALID_OPCODE                       EXCEPT_EBC_INVALID_OPCODE
#define EFI_SW_EC_EBC_STACK_FAULT                          EXCEPT_EBC_STACK_FAULT
#define EFI_SW_EC_EBC_ALIGNMENT_CHECK                      EXCEPT_EBC_ALIGNMENT_CHECK
#define EFI_SW_EC_EBC_INSTRUCTION_ENCODING                 EXCEPT_EBC_INSTRUCTION_ENCODING
#define EFI_SW_EC_EBC_BAD_BREAK                            EXCEPT_EBC_BAD_BREAK
#define EFI_SW_EC_EBC_STEP                                 EXCEPT_EBC_STEP

// Software Class IA32 Exception Subclass Error Code
#define EFI_SW_EC_IA32_DIVIDE_ERROR                        EXCEPT_IA32_DIVIDE_ERROR
#define EFI_SW_EC_IA32_DEBUG                               EXCEPT_IA32_DEBUG
#define EFI_SW_EC_IA32_NMI                                 EXCEPT_IA32_NMI
#define EFI_SW_EC_IA32_BREAKPOINT                          EXCEPT_IA32_BREAKPOINT
#define EFI_SW_EC_IA32_OVERFLOW                            EXCEPT_IA32_OVERFLOW
#define EFI_SW_EC_IA32_BOUND                               EXCEPT_IA32_BOUND
#define EFI_SW_EC_IA32_INVALID_OPCODE                      EXCEPT_IA32_INVALID_OPCODE
#define EFI_SW_EC_IA32_DOUBLE_FAULT                        EXCEPT_IA32_DOUBLE_FAULT
#define EFI_SW_EC_IA32_INVALID_TSS                         EXCEPT_IA32_INVALID_TSS
#define EFI_SW_EC_IA32_SEG_NOT_PRESENT                     EXCEPT_IA32_SEG_NOT_PRESENT
#define EFI_SW_EC_IA32_STACK_FAULT                         EXCEPT_IA32_STACK_FAULT
#define EFI_SW_EC_IA32_GP_FAULT                            EXCEPT_IA32_GP_FAULT
#define EFI_SW_EC_IA32_PAGE_FAULT                          EXCEPT_IA32_PAGE_FAULT
#define EFI_SW_EC_IA32_FP_ERROR                            EXCEPT_IA32_FP_ERROR
#define EFI_SW_EC_IA32_ALIGNMENT_CHECK                     EXCEPT_IA32_ALIGNMENT_CHECK
#define EFI_SW_EC_IA32_MACHINE_CHECK                       EXCEPT_IA32_MACHINE_CHECK
#define EFI_SW_EC_IA32_SIMD                                EXCEPT_IA32_SIMD

// Software Class IPF Exception Subclass Error Code definitions
#define EFI_SW_EC_IPF_ALT_DTLB                             EXCEPT_IPF_ALT_DATA_TLB
#define EFI_SW_EC_IPF_DNESTED_TLB                          EXCEPT_IPF_DATA_NESTED_TLB
#define EFI_SW_EC_IPF_BREAKPOINT                           EXCEPT_IPF_BREAKPOINT
#define EFI_SW_EC_IPF_EXTERNAL_INTERRUPT                   EXCEPT_IPF_EXTERNAL_INTERRUPT
#define EFI_SW_EC_IPF_GEN_EXCEPT                           EXCEPT_IPF_GENERAL_EXCEPTION
#define EFI_SW_EC_IPF_NAT_CONSUMPTION                      EXCEPT_IPF_NAT_CONSUMPTION
#define EFI_SW_EC_IPF_DEBUG_EXCEPT                         EXCEPT_IPF_DEBUG
#define EFI_SW_EC_IPF_UNALIGNED_ACCESS                     EXCEPT_IPF_UNALIGNED_REFERENCE
#define EFI_SW_EC_IPF_FP_FAULT                             EXCEPT_IPF_FP_FAULT
#define EFI_SW_EC_IPF_FP_TRAP                              EXCEPT_IPF_FP_TRAP
#define EFI_SW_EC_IPF_TAKEN_BRANCH                         EXCEPT_IPF_TAKEN_BRANCH
#define EFI_SW_EC_IPF_SINGLE_STEP                          EXCEPT_IPF_SINGLE_STEP

// Software Class PEI Service Subclass Error Code definitions
#define EFI_SW_PS_EC_RESET_NOT_AVAILABLE                   (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_PS_EC_MEMORY_INSTALLED_TWICE                (EFI_SUBCLASS_SPECIFIC | 0x00000001)

// Software Class EFI DXE Service Subclass Error Code definitions
#define EFI_SW_DXE_BS_PC_BEGIN_CONNECTING_DRIVERS          (EFI_SUBCLASS_SPECIFIC | 0x00000005)
#define EFI_SW_DXE_BS_PC_VERIFYING_PASSWORD                (EFI_SUBCLASS_SPECIFIC | 0x00000006)

// Software Class DXE RT Driver Subclass Progress Code definitions
#define EFI_SW_DXE_RT_PC_S0                                (EFI_SUBCLASS_SPECIFIC | 0x00000000)
#define EFI_SW_DXE_RT_PC_S1                                (EFI_SUBCLASS_SPECIFIC | 0x00000001)
#define EFI_SW_DXE_RT_PC_S2                                (EFI_SUBCLASS_SPECIFIC | 0x00000002)
#define EFI_SW_DXE_RT_PC_S3                                (EFI_SUBCLASS_SPECIFIC | 0x00000003)
#define EFI_SW_DXE_RT_PC_S4                                (EFI_SUBCLASS_SPECIFIC | 0x00000004)
#define EFI_SW_DXE_RT_PC_S5                                (EFI_SUBCLASS_SPECIFIC | 0x00000005)

// Software Class X64 Exception Subclass Error Code definitions
#define EFI_SW_EC_X64_DIVIDE_ERROR                         EXCEPT_X64_DIVIDE_ERROR
#define EFI_SW_EC_X64_DEBUG                                EXCEPT_X64_DEBUG
#define EFI_SW_EC_X64_NMI                                  EXCEPT_X64_NMI
#define EFI_SW_EC_X64_BREAKPOINT                           EXCEPT_X64_BREAKPOINT
#define EFI_SW_EC_X64_OVERFLOW                             EXCEPT_X64_OVERFLOW
#define EFI_SW_EC_X64_BOUND                                EXCEPT_X64_BOUND
#define EFI_SW_EC_X64_INVALID_OPCODE                       EXCEPT_X64_INVALID_OPCODE
#define EFI_SW_EC_X64_DOUBLE_FAULT                         EXCEPT_X64_DOUBLE_FAULT
#define EFI_SW_EC_X64_INVALID_TSS                          EXCEPT_X64_INVALID_TSS
#define EFI_SW_EC_X64_SEG_NOT_PRESENT                      EXCEPT_X64_SEG_NOT_PRESENT
#define EFI_SW_EC_X64_STACK_FAULT                          EXCEPT_X64_STACK_FAULT
#define EFI_SW_EC_X64_GP_FAULT                             EXCEPT_X64_GP_FAULT
#define EFI_SW_EC_X64_PAGE_FAULT                           EXCEPT_X64_PAGE_FAULT
#define EFI_SW_EC_X64_FP_ERROR                             EXCEPT_X64_FP_ERROR
#define EFI_SW_EC_X64_ALIGNMENT_CHECK                      EXCEPT_X64_ALIGNMENT_CHECK
#define EFI_SW_EC_X64_MACHINE_CHECK                        EXCEPT_X64_MACHINE_CHECK
#define EFI_SW_EC_X64_SIMD                                 EXCEPT_X64_SIMD

// Software Class ARM Exception Subclass Error Code definitions
#define EFI_SW_EC_ARM_RESET                                EXCEPT_ARM_RESET
#define EFI_SW_EC_ARM_UNDEFINED_INSTRUCTION                EXCEPT_ARM_UNDEFINED_INSTRUCTION
#define EFI_SW_EC_ARM_SOFTWARE_INTERRUPT                   EXCEPT_ARM_SOFTWARE_INTERRUPT
#define EFI_SW_EC_ARM_PREFETCH_ABORT                       EXCEPT_ARM_PREFETCH_ABORT
#define EFI_SW_EC_ARM_DATA_ABORT                           EXCEPT_ARM_DATA_ABORT
#define EFI_SW_EC_ARM_RESERVED                             EXCEPT_ARM_RESERVED
#define EFI_SW_EC_ARM_IRQ                                  EXCEPT_ARM_IRQ
#define EFI_SW_EC_ARM_FIQ                                  EXCEPT_ARM_FIQ
#define EFI_SW_EC_AARCH64_SYNCHRONOUS_EXCEPTIONS           EXCEPT_AARCH64_SYNCHRONOUS_EXCEPTIONS
#define EFI_SW_EC_AARCH64_IRQ                              EXCEPT_AARCH64_IRQ
#define EFI_SW_EC_AARCH64_FIQ                              EXCEPT_AARCH64_FIQ
#define EFI_SW_EC_AARCH64_SERROR                           EXCEPT_AARCH64_SERROR

// Software Class RISC-V Exception Subclass Error Code
#define EFI_SW_EC_RISCV_INST_MISALIGNED                    EXCEPT_RISCV_INST_MISALIGNED
#define EFI_SW_EC_RISCV_INST_ACCESS_FAULT                  EXCEPT_RISCV_INST_ACCESS_FAULT
#define EFI_SW_EC_RISCV_ILLEGAL_INST                       EXCEPT_RISCV_ILLEGAL_INST
#define EFI_SW_EC_RISCV_BREAKPOINT                         EXCEPT_RISCV_BREAKPOINT
#define EFI_SW_EC_RISCV_LOAD_ADDRESS_MISALIGNED            EXCEPT_RISCV_LOAD_ADDRESS_MISALIGNED
#define EFI_SW_EC_RISCV_LOAD_ACCESS_FAULT                  EXCEPT_RISCV_LOAD_ACCESS_FAULT
#define EFI_SW_EC_RISCV_STORE_AMO_ADDRESS_MISALIGNED       EXCEPT_RISCV_STORE_AMO_ADDRESS_MISALIGNED
#define EFI_SW_EC_RISCV_STORE_AMO_ACCESS_FAULT             EXCEPT_RISCV_STORE_AMO_ACCESS_FAULT
#define EFI_SW_EC_RISCV_ENV_CALL_FROM_UMODE                EXCEPT_RISCV_ENV_CALL_FROM_UMODE
#define EFI_SW_EC_RISCV_ENV_CALL_FROM_SMODE                EXCEPT_RISCV_ENV_CALL_FROM_SMODE
#define EFI_SW_EC_RISCV_ENV_CALL_FROM_VS_MODE              EXCEPT_RISCV_ENV_CALL_FROM_VS_MODE
#define EFI_SW_EC_RISCV_ENV_CALL_FROM_MMODE                EXCEPT_RISCV_ENV_CALL_FROM_MMODE
#define EFI_SW_EC_RISCV_INST_ACCESS_PAGE_FAULT             EXCEPT_RISCV_INST_ACCESS_PAGE_FAULT
#define EFI_SW_EC_RISCV_LOAD_ACCESS_PAGE_FAULT             EXCEPT_RISCV_LOAD_ACCESS_PAGE_FAULT
#define EFI_SW_EC_RISCV_14                                 EXCEPT_RISCV_14
#define EFI_SW_EC_RISCV_STORE_ACCESS_PAGE_FAULT            EXCEPT_RISCV_STORE_ACCESS_PAGE_FAULT
#define EFI_SW_EC_RISCV_16                                 EXCEPT_RISCV_16
#define EFI_SW_EC_RISCV_17                                 EXCEPT_RISCV_17
#define EFI_SW_EC_RISCV_18                                 EXCEPT_RISCV_18
#define EFI_SW_EC_RISCV_19                                 EXCEPT_RISCV_19
#define EFI_SW_RISCV_INST_GUEST_PAGE_FAULT                 EXCEPT_RISCV_INST_GUEST_PAGE_FAULT
#define EFI_SW_RISCV_LOAD_GUEST_PAGE_FAULT                 EXCEPT_RISCV_LOAD_GUEST_PAGE_FAULT
#define EFI_SW_EC_RISCV_VIRTUAL_INSTRUCTION                EXCEPT_RISCV_VIRTUAL_INSTRUCTION
#define EFI_SW_EC_RISCV_STORE_GUEST_PAGE_FAULT             EXCEPT_RISCV_STORE_GUEST_PAGE_FAULT

// Software Class LoongArch Exception Subclass Error Cod
#define EFI_SW_EC_LOONGARCH_INT                            EXCEPT_LOONGARCH_INT
#define EFI_SW_EC_LOONGARCH_PIL                            EXCEPT_LOONGARCH_PIL
#define EFI_SW_EC_LOONGARCH_PIS                            EXCEPT_LOONGARCH_PIS
#define EFI_SW_EC_LOONGARCH_PIF                            EXCEPT_LOONGARCH_PIF
#define EFI_SW_EC_LOONGARCH_PME                            EXCEPT_LOONGARCH_PME
#define EFI_SW_EC_LOONGARCH_PNR                            EXCEPT_LOONGARCH_PNR
#define EFI_SW_EC_LOONGARCH_PNX                            EXCEPT_LOONGARCH_PNX
#define EFI_SW_EC_LOONGARCH_PPI                            EXCEPT_LOONGARCH_PPI
#define EFI_SW_EC_LOONGARCH_ADE                            EXCEPT_LOONGARCH_ADE
#define EFI_SW_EC_LOONGARCH_ALE                            EXCEPT_LOONGARCH_ALE
#define EFI_SW_EC_LOONGARCH_BCE                            EXCEPT_LOONGARCH_BCE
#define EFI_SW_EC_LOONGARCH_SYS                            EXCEPT_LOONGARCH_SYS
#define EFI_SW_EC_LOONGARCH_BRK                            EXCEPT_LOONGARCH_BRK
#define EFI_SW_EC_LOONGARCH_INE                            EXCEPT_LOONGARCH_INE
#define EFI_SW_EC_LOONGARCH_IPE                            EXCEPT_LOONGARCH_IPE
#define EFI_SW_EC_LOONGARCH_FPD                            EXCEPT_LOONGARCH_FPD
#define EFI_SW_EC_LOONGARCH_SXD                            EXCEPT_LOONGARCH_SXD
#define EFI_SW_EC_LOONGARCH_ASXD                           EXCEPT_LOONGARCH_ASXD
#define EFI_SW_EC_LOONGARCH_FPE                            EXCEPT_LOONGARCH_FPE
#define EFI_SW_EC_LOONGARCH_WPE                            EXCEPT_LOONGARCH_WPE
#define EFI_SW_EC_LOONGARCH_BTD                            EXCEPT_LOONGARCH_BTD
#define EFI_SW_EC_LOONGARCH_BTE                            EXCEPT_LOONGARCH_BTE
#define EFI_SW_EC_LOONGARCH_GSPR                           EXCEPT_LOONGARCH_GSPR
#define EFI_SW_EC_LOONGARCH_HVC                            EXCEPT_LOONGARCH_HVC
#define EFI_SW_EC_LOONGARCH_GCXC                           EXCEPT_LOONGARCH_GCXC

//------------------------------------------------------------------------------

typedef UINT32 EFI_STATUS_CODE_TYPE;
typedef UINT32 EFI_STATUS_CODE_VALUE;
typedef UINT32 EFI_CPU_STATE_CHANGE_CAUSE;
typedef UINT8  EFI_MEMORY_ERROR_GRANULARITY;
typedef UINT8  EFI_MEMORY_ERROR_OPERATION;

typedef enum _EFI_STRING_TYPE {
    EfiStringAscii,
    EfiStringUnicode,
    EfiStringToken
} EFI_STRING_TYPE;

typedef enum _EFI_INIT_CACHE_TYPE {
    EfiInitCacheDataOnly,
    EfiInitCacheInstrOnly,
    EfiInitCacheBoth,
    EfiInitCacheUnspecified
} EFI_INIT_CACHE_TYPE;

typedef struct _EFI_STATUS_CODE_DATA {
    UINT16                                  HeaderSize;
    UINT16                                  Size;
    EFI_GUID                                Type;
} EFI_STATUS_CODE_DATA;

typedef struct _EFI_STATUS_CODE_STRING_TOKEN {
    EFI_HII_HANDLE                          Handle;
    EFI_STRING_ID                           Token;
} EFI_STATUS_CODE_STRING_TOKEN;

typedef union _EFI_STATUS_CODE_STRING {
    CHAR8                                  *Ascii;
    CHAR16                                 *Unicode;
    EFI_STATUS_CODE_STRING_TOKEN            Hii;
} EFI_STATUS_CODE_STRING;

typedef struct _EFI_STATUS_CODE_STRING_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_STRING_TYPE                         StringType;
    EFI_STATUS_CODE_STRING                  String;
} EFI_STATUS_CODE_STRING_DATA;

typedef struct _EFI_DEVICE_PATH_EXTENDED_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_DEVICE_PATH_PROTOCOL                DevicePath;
} EFI_DEVICE_PATH_EXTENDED_DATA;

typedef struct _EFI_DEVICE_HANDLE_EXTENDED_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_HANDLE                              Handle;
} EFI_DEVICE_HANDLE_EXTENDED_DATA;

// The following structure contains variable-length fields and
// cannot be defined as a C-style structure
typedef struct _EFI_RESOURCE_ALLOC_FAILURE_ERROR_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    UINT32                                  Bar;
    UINT16                                  DevicePathSize;
    UINT16                                  ReqResSize;
    UINT16                                  AllocResSize;
    EFI_DEVICE_PATH_PROTOCOL                DevicePath;
    // UINT8                                  ReqRes[...];
    // UINT8                                  AllocRes[...];
} EFI_RESOURCE_ALLOC_FAILURE_ERROR_DATA;

typedef struct _EFI_COMPUTING_UNIT_VOLTAGE_ERROR_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_EXP_BASE10_DATA                     Voltage;
    EFI_EXP_BASE10_DATA                     Threshold;
} EFI_COMPUTING_UNIT_VOLTAGE_ERROR_DATA;

typedef struct _EFI_COMPUTING_UNIT_MICROCODE_UPDATE_ERROR_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    UINT32                                  Version;
} EFI_COMPUTING_UNIT_MICROCODE_UPDATE_ERROR_DATA;

typedef struct _EFI_COMPUTING_UNIT_TIMER_EXPIRED_ERROR_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_EXP_BASE10_DATA                     TimerLimit;
} EFI_COMPUTING_UNIT_TIMER_EXPIRED_ERROR_DATA;

typedef struct _EFI_HOST_PROCESSOR_MISMATCH_ERROR_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    UINT32                                  Instance;
    UINT16                                  Attributes;
} EFI_HOST_PROCESSOR_MISMATCH_ERROR_DATA;

typedef struct _EFI_COMPUTING_UNIT_THERMAL_ERROR_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_EXP_BASE10_DATA                     Temperature;
    EFI_EXP_BASE10_DATA                     Threshold;
} EFI_COMPUTING_UNIT_THERMAL_ERROR_DATA;

typedef struct _EFI_CACHE_INIT_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    UINT32                                  Level;
    EFI_INIT_CACHE_TYPE                     Type;
} EFI_CACHE_INIT_DATA;

typedef struct _EFI_COMPUTING_UNIT_CPU_DISABLED_ERROR_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    UINT32                                  Cause;
    BOOLEAN                                 SoftwareDisabled;
} EFI_COMPUTING_UNIT_CPU_DISABLED_ERROR_DATA;

typedef struct _EFI_MEMORY_EXTENDED_ERROR_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_MEMORY_ERROR_GRANULARITY            Granularity;
    EFI_MEMORY_ERROR_OPERATION              Operation;
    UINT32                                  Syndrome;
    EFI_PHYSICAL_ADDRESS                    Address;
    UINTN                                   Resolution;
} EFI_MEMORY_EXTENDED_ERROR_DATA;

typedef struct _EFI_STATUS_CODE_DIMM_NUMBER {
    EFI_STATUS_CODE_DATA                    DataHeader;
    UINT16                                  Array;
    UINT16                                  Device;
} EFI_STATUS_CODE_DIMM_NUMBER;

typedef struct _EFI_MEMORY_MODULE_MISMATCH_ERROR_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_STATUS_CODE_DIMM_NUMBER             Instance;
} EFI_MEMORY_MODULE_MISMATCH_ERROR_DATA;

typedef struct _EFI_MEMORY_RANGE_EXTENDED_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_PHYSICAL_ADDRESS                    Start;
    EFI_PHYSICAL_ADDRESS                    Length;
} EFI_MEMORY_RANGE_EXTENDED_DATA;

typedef struct _EFI_DEBUG_ASSERT_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    UINT32                                  LineNumber;
    UINT32                                  FileNameSize;
    EFI_STATUS_CODE_STRING_DATA            *FileName;
} EFI_DEBUG_ASSERT_DATA;

typedef union _EFI_STATUS_CODE_EXCEP_SYSTEM_CONTEXT {
    EFI_SYSTEM_CONTEXT_EBC                  SystemContextEbc;
    EFI_SYSTEM_CONTEXT_IA32                 SystemContextIa32;
    EFI_SYSTEM_CONTEXT_IPF                  SystemContextIpf;
    EFI_SYSTEM_CONTEXT_X64                  SystemContextX64;
    EFI_SYSTEM_CONTEXT_ARM                  SystemContextArm;
    EFI_SYSTEM_CONTEXT_RISCV32              SystemContextRiscV32;
    EFI_SYSTEM_CONTEXT_RISCV64              SystemContextRiscV64;
    EFI_SYSTEM_CONTEXT_LOONGARCH64          SystemContextLoongArch64;
} EFI_STATUS_CODE_EXCEP_SYSTEM_CONTEXT;

typedef struct _EFI_STATUS_CODE_EXCEP_EXTENDED_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_STATUS_CODE_EXCEP_SYSTEM_CONTEXT    Context;
} EFI_STATUS_CODE_EXCEP_EXTENDED_DATA;

typedef struct _EFI_STATUS_CODE_START_EXTENDED_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_HANDLE                              ControllerHandle;
    EFI_HANDLE                              DriverBindingHandle;
    UINT16                                  DevicePathSize;
    EFI_DEVICE_PATH_PROTOCOL                RemainingDevicePath;
} EFI_STATUS_CODE_START_EXTENDED_DATA;

typedef struct _EFI_LEGACY_OPROM_EXTENDED_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_HANDLE                              DeviceHandle;
    EFI_PHYSICAL_ADDRESS                    RomImageBase;
} EFI_LEGACY_OPROM_EXTENDED_DATA;

typedef struct _EFI_RETURN_STATUS_EXTENDED_DATA {
    EFI_STATUS_CODE_DATA                    DataHeader;
    EFI_STATUS                              ReturnStatus;
} EFI_RETURN_STATUS_EXTENDED_DATA;

//------------------------------------------------------------------------------
#endif // _H_EFI_STATUS_CODE_DATA
//------------------------------------------------------------------------------
