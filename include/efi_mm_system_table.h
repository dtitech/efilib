//------------------------------------------------------------------------------
// @file
// EFI Management Mode System Table definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_SYSTEM_TABLE
#define _H_EFI_MM_SYSTEM_TABLE
//------------------------------------------------------------------------------
#include <pi/pi_def.h>
#include <efi_boot_services.h>
#include <guid/efi_configuration_table.h>
#include <protocol/efi_mp_services.h>
#include <protocol/efi_mm_cpu_io.h>
//------------------------------------------------------------------------------

#define MM_MMST_SIGNATURE                   0x54534D53lu
#define EFI_MM_SYSTEM_TABLE_REVISION        PI_1_90_SPECIFICATION_VERSION

//------------------------------------------------------------------------------

struct _EFI_MM_SYSTEM_TABLE;
typedef struct _EFI_MM_SYSTEM_TABLE EFI_MM_SYSTEM_TABLE;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_NOTIFY_FN)(IN CONST EFI_GUID *Protocol, IN VOID *Interface, IN EFI_HANDLE Handle);

typedef EFI_STATUS (EFIAPI *EFI_MM_HANDLER_ENTRY_POINT)(IN EFI_HANDLE DispatchHandle, IN CONST VOID *Context OPTIONAL, IN OUT VOID *CommBuffer OPTIONAL, IN OUT UINTN *CommBufferSize OPTIONAL);

typedef EFI_STATUS (EFIAPI *EFI_MM_INSTALL_CONFIGURATION_TABLE)(IN CONST EFI_MM_SYSTEM_TABLE *SystemTable, IN CONST EFI_GUID *Guid, IN VOID *Table, IN UINTN TableSize);

typedef EFI_STATUS (EFIAPI *EFI_MM_STARTUP_THIS_AP)(IN EFI_AP_PROCEDURE Procedure, IN UINTN CpuNumber, IN OUT VOID *ProcArguments OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_MM_REGISTER_PROTOCOL_NOTIFY)(IN CONST EFI_GUID *Protocol, IN EFI_MM_NOTIFY_FN Function, IN OUT VOID *Registration);
typedef EFI_STATUS (EFIAPI *EFI_MM_INTERRUPT_MANAGE)(IN CONST EFI_GUID *HandlerType, IN CONST VOID *Context OPTIONAL, IN OUT VOID *CommBuffer OPTIONAL, IN OUT UINTN *CommBufferSize OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_MM_INTERRUPT_REGISTER)(IN EFI_MM_HANDLER_ENTRY_POINT Handler, IN CONST EFI_GUID *HandlerType OPTIONAL, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_INTERRUPT_UNREGISTER)(IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

typedef struct _EFI_MM_ENTRY_CONTEXT {
    EFI_MM_STARTUP_THIS_AP                  MmStartupThisAp;
    UINTN                                   CurrentlyExecutingCpu;
    UINTN                                   NumberOfCpus;
    UINTN                                  *CpuSaveStateSize;
    VOID                                  **CpuSaveState;
} EFI_MM_ENTRY_CONTEXT;

typedef VOID (EFIAPI *EFI_MM_ENTRY_POINT)(IN CONST EFI_MM_ENTRY_CONTEXT *MmEntryContext);
typedef VOID (EFIAPI *MM_FOUNDATION_ENTRY_POINT)(IN CONST VOID *HobStart);

//------------------------------------------------------------------------------

struct _EFI_MM_SYSTEM_TABLE {
   EFI_TABLE_HEADER                         Hdr;
   CHAR16                                  *MmFirmwareVendor;
   UINT32                                   MmFirmwareRevision;
   EFI_MM_INSTALL_CONFIGURATION_TABLE       MmInstallConfigurationTable;
   EFI_MM_CPU_IO_PROTOCOL                   MmIo;

   // Runtime memory service
   EFI_ALLOCATE_POOL                        MmAllocatePool;
   EFI_FREE_POOL                            MmFreePool;
   EFI_ALLOCATE_PAGES                       MmAllocatePages;
   EFI_FREE_PAGES                           MmFreePages;

   // MP service
   EFI_MM_STARTUP_THIS_AP                   MmStartupThisAp;

   // CPU information records
   UINTN                                    CurrentlyExecutingCpu;
   UINTN                                    NumberOfCpus;
   UINTN                                   *CpuSaveStateSize;
   VOID                                   **CpuSaveState;

   // Extensibility table
   UINTN                                    NumberOfTableEntries;
   EFI_CONFIGURATION_TABLE                 *MmConfigurationTable;

   // Protocol services
   EFI_INSTALL_PROTOCOL_INTERFACE           MmInstallProtocolInterface;
   EFI_UNINSTALL_PROTOCOL_INTERFACE         MmUninstallProtocolInterface;
   EFI_HANDLE_PROTOCOL                      MmHandleProtocol;
   EFI_MM_REGISTER_PROTOCOL_NOTIFY          MmRegisterProtocolNotify;
   EFI_LOCATE_HANDLE                        MmLocateHandle;
   EFI_LOCATE_PROTOCOL                      MmLocateProtocol;

   // MMI management functions
   EFI_MM_INTERRUPT_MANAGE                  MmiManage;
   EFI_MM_INTERRUPT_REGISTER                MmiHandlerRegister;
   EFI_MM_INTERRUPT_UNREGISTER              MmiHandlerUnRegister;
};


//------------------------------------------------------------------------------
#endif // _H_EFI_MM_SYSTEM_TABLE
//------------------------------------------------------------------------------
