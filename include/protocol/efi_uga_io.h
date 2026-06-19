//------------------------------------------------------------------------------
// @file
// EFI UGA IO Protocol
// (deprecated)
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_UGA_IO_PROTOCOL
#define _H_EFI_UGA_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_UGA_IO_PROTOCOL_GUID       { 0x61A4D49E, 0x6F68, 0x4F1B, { 0xB9, 0x22, 0xA8, 0x6E, 0xED, 0x0B, 0x07, 0xA2 } }

//------------------------------------------------------------------------------

typedef UINT32 UGA_STATUS;
typedef UINT32 UGA_DEVICE_ID;

struct _UGA_DEVICE;
typedef struct _UGA_DEVICE UGA_DEVICE;

typedef enum _UGA_DEVICE_TYPE {
    UgaDtParentBus = 1,
    UgaDtGraphicsController,
    UgaDtOutputController,
    UgaDtOutputPort,
    UgaDtOther
} UGA_DEVICE_TYPE, *PUGA_DEVICE_TYPE;

typedef struct _UGA_DEVICE_DATA {
    UGA_DEVICE_TYPE          deviceType;
    UGA_DEVICE_ID            deviceId;
    UINT32                   ui32DeviceContextSize;
    UINT32                   ui32SharedContextSize;
} UGA_DEVICE_DATA;

struct _UGA_DEVICE {
    VOID                    *pvDeviceContext;
    VOID                    *pvSharedContext;
    VOID                    *pvRunTimeContext;
    UGA_DEVICE              *pParentDevice;
    VOID                    *pvBusIoServices;
    VOID                    *pvStdIoServices;
    UGA_DEVICE_DATA          deviceData;
};

typedef enum _UGA_IO_REQUEST_CODE {
    UgaIoGetVersion = 1,
    UgaIoGetChildDevice,
    UgaIoStartDevice,
    UgaIoStopDevice,
    UgaIoFlushDevice,
    UgaIoResetDevice,
    UgaIoGetDeviceState,
    UgaIoSetDeviceState,
    UgaIoSetPowerState,
    UgaIoGetMemoryConfiguration,
    UgaIoSetVideoMode,
    UgaIoCopyRectangle,
    UgaIoGetEdidSegment,
    UgaIoDeviceChannelOpen,
    UgaIoDeviceChannelClose,
    UgaIoDeviceChannelRead,
    UgaIoDeviceChannelWrite,
    UgaIoGetPersistentDataSize,
    UgaIoGetPersistentData,
    UgaIoSetPersistentData,
    UgaIoGetDevicePropertySize,
    UgaIoGetDeviceProperty,
    UgaIoBtPrivateInterface
} UGA_IO_REQUEST_CODE;

typedef struct _UGA_IO_REQUEST {
    IN UGA_IO_REQUEST_CODE   ioRequestCode;
    IN VOID                 *pvInBuffer;
    IN UINT64                ui64InBufferSize;
    OUT VOID                *pvOutBuffer;
    IN UINT64                ui64OutBufferSize;
    OUT UINT64               ui64BytesReturned;
} UGA_IO_REQUEST;

//------------------------------------------------------------------------------

struct _EFI_UGA_IO_PROTOCOL;
typedef struct _EFI_UGA_IO_PROTOCOL EFI_UGA_IO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_UGA_IO_CREATE_DEVICE)(IN EFI_UGA_IO_PROTOCOL *This, IN UGA_DEVICE *ParentDevice, IN UGA_DEVICE_DATA *DeviceData, IN VOID *RunTimeContext, OUT UGA_DEVICE **Device);
typedef EFI_STATUS (EFIAPI *EFI_UGA_IO_DELETE_DEVICE)(IN EFI_UGA_IO_PROTOCOL *This, IN UGA_DEVICE *Device);
typedef UGA_STATUS (EFIAPI *PUGA_FW_SERVICE_DISPATCH)(IN UGA_DEVICE *pDevice, IN OUT UGA_IO_REQUEST *pIoRequest);

//------------------------------------------------------------------------------

struct _EFI_UGA_IO_PROTOCOL {
    EFI_UGA_IO_CREATE_DEVICE CreateDevice;
    EFI_UGA_IO_DELETE_DEVICE DeleteDevice;
    PUGA_FW_SERVICE_DISPATCH DispatchService;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_UGA_IO_PROTOCOL
//------------------------------------------------------------------------------
