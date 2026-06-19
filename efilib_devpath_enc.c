//------------------------------------------------------------------------------
// @file
// EFILIB - Device Path to Text
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_devpath_enc.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
#include <efilib_mem.h>
#include <efilib_str.h>
#include <efilib_hex.h>
#include <efilib_dec.h>
// FOR TESTING ONLY
#include <efilib_console.h>
//------------------------------------------------------------------------------

typedef SINTN (EFIAPI *_T_DEVPATH_NodeToTextA)(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);
typedef SINTN (EFIAPI *_T_DEVPATH_NodeToTextW)(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);

typedef struct _S_DEVPATH_NTTMapA {
    UINT16                   s_TST;
    _T_DEVPATH_NodeToTextA   s_Fn;
} _T_DEVPATH_NTTMapA;

typedef struct _S_DEVPATH_NTTMapW {
    UINT16                   s_TST;
    _T_DEVPATH_NodeToTextW   s_Fn;
} _T_DEVPATH_NTTMapW;

#define EFI_VIRTUAL_DISK_GUID               { 0x77AB535A, 0x45FC, 0x624B, {0x55, 0x60, 0xF7, 0xB2, 0x81, 0xD1, 0xF9, 0x6E } }
#define EFI_VIRTUAL_CD_GUID                 { 0x3D5ABD30, 0x4175, 0x87CE, {0x6D, 0x64, 0xD2, 0xAD, 0xE5, 0x23, 0xC4, 0xBB } }
#define EFI_PERSISTENT_VIRTUAL_DISK_GUID    { 0x5CEA02C9, 0x4D07, 0x69D3, {0x26, 0x9F ,0x44, 0x96, 0xFB, 0xE0, 0x96, 0xF9 } }
#define EFI_PERSISTENT_VIRTUAL_CD_GUID      { 0x08018188, 0x42CD, 0xBB48, {0x10, 0x0F, 0x53, 0x87, 0xD5, 0x3D, 0xED, 0x3D } }

const EFI_GUID gEfiVirtualDiskGuid               = EFI_VIRTUAL_DISK_GUID;
const EFI_GUID gEfiVirtualCdGuid                 = EFI_VIRTUAL_CD_GUID;
const EFI_GUID gEfiPersistentVirtualDiskGuid     = EFI_PERSISTENT_VIRTUAL_DISK_GUID;
const EFI_GUID gEfiPersistentVirtualCdGuid       = EFI_PERSISTENT_VIRTUAL_CD_GUID;

const EFI_GUID gEfiPcAnsiGuid                    = EFI_PC_ANSI_GUID;
const EFI_GUID gEfiVT100Guid                     = EFI_VT_100_GUID;
const EFI_GUID gEfiVT100PlusGuid                 = EFI_VT_100_PLUS_GUID;
const EFI_GUID gEfiVTUTF8Guid                    = EFI_VT_UTF8_GUID;
const EFI_GUID gEfiUartDevicePathGuid            = EFI_UART_FLOW_CONTROL_GUID;
const EFI_GUID gEfiSasDevicePathGuid             = EFI_SAS_DEVICE_PATH_GUID;
const EFI_GUID gEfiDebugPortProtocolGuid         = EFI_DEBUGPORT_PROTOCOL_GUID;

const CHAR8 * DEVPATH_STR_ZeroLen                = "";
const CHAR8 * DEVPATH_STR_Acpi                   = "Acpi";
const CHAR8 * DEVPATH_STR_AcpiEx                 = "AcpiEx";
const CHAR8 * DEVPATH_STR_AcpiExp                = "AcpiExp";
const CHAR8 * DEVPATH_STR_AcpiAdr                = "AcpiAdr";
const CHAR8 * DEVPATH_STR_Pci                    = "Pci";
const CHAR8 * DEVPATH_STR_PciRoot                = "PciRoot";
const CHAR8 * DEVPATH_STR_PcieRoot               = "PcieRoot";
const CHAR8 * DEVPATH_STR_PcCard                 = "PcCard";
const CHAR8 * DEVPATH_STR_MemoryMapped           = "MemoryMapped";
const CHAR8 * DEVPATH_STR_Hw                     = "Hw";
const CHAR8 * DEVPATH_STR_Ctrl                   = "Ctrl";
const CHAR8 * DEVPATH_STR_PNP                    = "PNP";
const CHAR8 * DEVPATH_STR_BMC                    = "BMC";
const CHAR8 * DEVPATH_STR_Ven                    = "Ven";
const CHAR8 * DEVPATH_STR_VenPcAnsi              = "VenPcAnsi";
const CHAR8 * DEVPATH_STR_VenVt100               = "VenVt100";
const CHAR8 * DEVPATH_STR_VenVt100Plus           = "VenVt100Plus";
const CHAR8 * DEVPATH_STR_VenUtf8                = "VenUtf8";
const CHAR8 * DEVPATH_STR_DEFAULT                = "DEFAULT";
const CHAR8 * DEVPATH_STR_None                   = "None";
const CHAR8 * DEVPATH_STR_Secondary              = "Secondary";
const CHAR8 * DEVPATH_STR_Primary                = "Primary";
const CHAR8 * DEVPATH_STR_Slave                  = "Slave";
const CHAR8 * DEVPATH_STR_Master                 = "Master";
const CHAR8 * DEVPATH_STR_Static                 = "Static";
const CHAR8 * DEVPATH_STR_External               = "External";
const CHAR8 * DEVPATH_STR_Internal               = "Internal";
const CHAR8 * DEVPATH_STR_Expanded               = "Expanded";
const CHAR8 * DEVPATH_STR_Direct                 = "Direct";
const CHAR8 * DEVPATH_STR_NoTopology             = "NoTopology";
const CHAR8 * DEVPATH_STR_Hardware               = "Hardware";
const CHAR8 * DEVPATH_STR_XonXoff                = "XonXoff";
const CHAR8 * DEVPATH_STR_StatelessAutoConfigure = "StatelessAutoConfigure";
const CHAR8 * DEVPATH_STR_StatefulAutoConfigure  = "StatefulAutoConfigure";
const CHAR8 * DEVPATH_STR_reserved               = "reserved";
const CHAR8 * DEVPATH_STR_CHAP_UNI               = "CHAP_UNI";
const CHAR8 * DEVPATH_STR_CHAP_BI                = "CHAP_BI";
const CHAR8 * DEVPATH_STR_Network                = "Network";
const CHAR8 * DEVPATH_STR_MAC                    = "MAC";
const CHAR8 * DEVPATH_STR_IPv4                   = "IPv4";
const CHAR8 * DEVPATH_STR_IPv6                   = "IPv6";
const CHAR8 * DEVPATH_STR_TCP                    = "TCP";
const CHAR8 * DEVPATH_STR_UDP                    = "UDP";
const CHAR8 * DEVPATH_STR_DHCP                   = "DHCP";
const CHAR8 * DEVPATH_STR_Dns                    = "Dns";
const CHAR8 * DEVPATH_STR_Keyboard               = "Keyboard";
const CHAR8 * DEVPATH_STR_ParallelPort           = "ParallelPort";
const CHAR8 * DEVPATH_STR_Serial                 = "Serial";
const CHAR8 * DEVPATH_STR_Floppy                 = "Floppy";
const CHAR8 * DEVPATH_STR_I2O                    = "I2O";
const CHAR8 * DEVPATH_STR_Ata                    = "Ata";
const CHAR8 * DEVPATH_STR_Scsi                   = "Scsi";
const CHAR8 * DEVPATH_STR_iSCSI                  = "iSCSI";
const CHAR8 * DEVPATH_STR_Fibre                  = "Fibre";
const CHAR8 * DEVPATH_STR_Infiniband             = "Infiniband";
const CHAR8 * DEVPATH_STR_I1394                  = "I1394";
const CHAR8 * DEVPATH_STR_Uart                   = "Uart";
const CHAR8 * DEVPATH_STR_UartFlowCtrl           = "UartFlowCtrl";
const CHAR8 * DEVPATH_STR_USB                    = "USB";
const CHAR8 * DEVPATH_STR_UsbAudio               = "UsbAudio";
const CHAR8 * DEVPATH_STR_UsbCDCControl          = "UsbCDCControl";
const CHAR8 * DEVPATH_STR_UsbHID                 = "UsbHID";
const CHAR8 * DEVPATH_STR_UsbImage               = "UsbImage";
const CHAR8 * DEVPATH_STR_UsbPrinter             = "UsbPrinter";
const CHAR8 * DEVPATH_STR_UsbMassStorage         = "UsbMassStorage";
const CHAR8 * DEVPATH_STR_UsbHub                 = "UsbHub";
const CHAR8 * DEVPATH_STR_UsbCDCData             = "UsbCDCData";
const CHAR8 * DEVPATH_STR_UsbSmartCard           = "UsbSmartCard";
const CHAR8 * DEVPATH_STR_UsbVideo               = "UsbVideo";
const CHAR8 * DEVPATH_STR_UsbDiagnostic          = "UsbDiagnostic";
const CHAR8 * DEVPATH_STR_UsbWireless            = "UsbWireless";
const CHAR8 * DEVPATH_STR_UsbDeviceFirmwareUpdate= "UsbDeviceFirmwareUpdate";
const CHAR8 * DEVPATH_STR_UsbIrdaBridge          = "UsbIrdaBridge";
const CHAR8 * DEVPATH_STR_UsbTestAndMeasurement  = "UsbTestAndMeasurement";
const CHAR8 * DEVPATH_STR_UsbClass               = "UsbClass";
const CHAR8 * DEVPATH_STR_UsbWwid                = "UsbWwid";
const CHAR8 * DEVPATH_STR_Msg                    = "Msg";
const CHAR8 * DEVPATH_STR_Unit                   = "Unit";
const CHAR8 * DEVPATH_STR_CRC32C                 = "CRC32C";
const CHAR8 * DEVPATH_STR_Vlan                   = "Vlan";
const CHAR8 * DEVPATH_STR_FibreEx                = "FibreEx";
const CHAR8 * DEVPATH_STR_SasEx                  = "SasEx";
const CHAR8 * DEVPATH_STR_SATA                   = "SATA";
const CHAR8 * DEVPATH_STR_SAS                    = "SAS";
const CHAR8 * DEVPATH_STR_NVMe                   = "NVMe";
const CHAR8 * DEVPATH_STR_Uri                    = "Uri";
const CHAR8 * DEVPATH_STR_UFS                    = "UFS";
const CHAR8 * DEVPATH_STR_SD                     = "SD";
const CHAR8 * DEVPATH_STR_Bluetooth              = "Bluetooth";
const CHAR8 * DEVPATH_STR_WiFi                   = "Wi-Fi";
const CHAR8 * DEVPATH_STR_eMMC                   = "eMMC";
const CHAR8 * DEVPATH_STR_BluetoothLE            = "BluetoothLE";
const CHAR8 * DEVPATH_STR_HD                     = "HD";
const CHAR8 * DEVPATH_STR_CDROM                  = "CDROM";
const CHAR8 * DEVPATH_STR_PCMCIA                 = "PCMCIA";
const CHAR8 * DEVPATH_STR_VirtualDisk            = "VirtualDisk";
const CHAR8 * DEVPATH_STR_VirtualCD              = "VirtualCD";
const CHAR8 * DEVPATH_STR_PersistentVirtualDisk  = "PersistentVirtualDisk";
const CHAR8 * DEVPATH_STR_PersistentVirtualCD    = "PersistentVirtualCD";
const CHAR8 * DEVPATH_STR_RamDisk                = "RamDisk";
const CHAR8 * DEVPATH_STR_MBR                    = "MBR";
const CHAR8 * DEVPATH_STR_GPT                    = "GPT";
const CHAR8 * DEVPATH_STR_Media                  = "Media";
const CHAR8 * DEVPATH_STR_FvFile                 = "FvFile";
const CHAR8 * DEVPATH_STR_Fv                     = "Fv";
const CHAR8 * DEVPATH_STR_Offset                 = "Offset";
const CHAR8 * DEVPATH_STR_BBS                    = "BBS";
const CHAR8 * DEVPATH_STR_Path                   = "Path";
const CHAR8 * DEVPATH_STR_AcpiPath               = "AcpiPath";
const CHAR8 * DEVPATH_STR_MediaPath              = "MediaPath";
const CHAR8 * DEVPATH_STR_HardwarePath           = "HardwarePath";
const CHAR8 * DEVPATH_STR_BbsPath                = "BbsPath";
const CHAR8 * DEVPATH_STR_DebugPort              = "DebugPort";

//------------------------------------------------------------------------------

#define DEVPATH_CharCpy(mOut, mEnd, mChar) { if (mOut < mEnd) *mOut = (mChar); mOut++; }

//------------------------------------------------------------------------------

static _M_NOINLINE UINTN EFIAPI DEVPATH_StrCpyAA(CHAR8 * Out, CHAR8 * End, const CHAR8 * In)
{
    CHAR8 * i_Out = Out;

    for (; *In; In++)
    {
        if (i_Out < End)
            *i_Out = *In;
        i_Out++;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_StrCpyAW(CHAR16 * Out, CHAR16 * End, const CHAR8 * In)
{
    CHAR16 * i_Out = Out;

    for (; *In; In++)
    {
        if (i_Out < End)
            *i_Out = *In;
        i_Out++;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_StrCpyWU(CHAR8 * Out, CHAR8 * End, const CHAR16 * In)
{
    CHAR8 * i_Out = Out;

    for (; *In; In++)
    {
        if (*In < 0x80)
        {
            if (i_Out < End)
                *i_Out = (CHAR8)*In;
            i_Out++;
        }
        else if (i_Out < End)
            i_Out += _F_CharW2U(Out, *In, End - Out);
        else
            i_Out += _F_CharW2ULen(*In);;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_StrCpyWW(CHAR16 * Out, CHAR16 * End, const CHAR16 * In)
{
    CHAR16 * i_Out = Out;

    for (; *In; In++)
    {
        if (i_Out < End)
            *i_Out = *In;
        i_Out++;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_StrNCpyAA(CHAR8 * Out, CHAR8 * End, const CHAR8 * In, UINTN MaxLen)
{
    const CHAR8 * i_End = In + MaxLen;
    CHAR8 * i_Out = Out;

    for (; (*In) && (In < i_End); In++)
    {
        if (i_Out < End)
            *i_Out = *In;
        i_Out++;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_StrNCpyAW(CHAR16 * Out, CHAR16 * End, const CHAR8 * In, UINTN MaxLen)
{
    const CHAR8 * i_End = In + MaxLen;
    CHAR16 * i_Out = Out;

    for (; (*In) && (In < i_End); In++)
    {
        if (i_Out < End)
            *i_Out = *In;
        i_Out++;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_StrNCpyWU(CHAR8 * Out, CHAR8 * End, const CHAR16 * In, UINTN MaxLen)
{
    const CHAR16 * i_End = In + MaxLen;
    CHAR8 * i_Out = Out;

    for (; (*In) && (In < i_End); In++)
    {
        if (*In < 0x80)
        {
            if (i_Out < End)
                *i_Out = (CHAR8)*In;
            i_Out++;
        }
        else if (i_Out < End)
            i_Out += _F_CharW2U(Out, *In, End - Out);
        else
            i_Out += _F_CharW2ULen(*In);;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_StrNCpyWW(CHAR16 * Out, CHAR16 * End, const CHAR16 * In, UINTN MaxLen)
{
    const CHAR16 * i_End = In + MaxLen;
    CHAR16 * i_Out = Out;

    for (; (*In) && (In < i_End); In++)
    {
        if (i_Out < End)
            *i_Out = *In;
        i_Out++;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_U32_ToDecA(CHAR8 * Out, CHAR8 * End, UINT32 In)
{
    const UINTN    i_Digits  = _F_U32_DecDigits(In);

    if (Out >= End)
        return i_Digits;

    CHAR8 *i_Last = Out + i_Digits;
    CHAR8 *i_Out = i_Last - 1;

    while (Out <= i_Out)
      {
        if (i_Out < End)
            *i_Out = 0x30 + (CHAR8)(In % 10);
        i_Out--;
        In /= 10;
      }

    return i_Digits;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_U32_ToDecW(CHAR16 * Out, CHAR16 * End, UINT32 In)
{
    const UINTN    i_Digits  = _F_U32_DecDigits(In);

    if (Out >= End)
        return i_Digits;

    CHAR16 *i_Last = Out + i_Digits;
    CHAR16 *i_Out = i_Last - 1;

    while (Out <= i_Out)
      {
        if (i_Out < End)
            *i_Out = 0x30 + (CHAR8)(In % 10);
        i_Out--;
        In /= 10;
      }

    return i_Digits;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_U64_ToDecA(CHAR8 * Out, CHAR8 * End, UINT64 In)
{
    const UINTN    i_Digits  = _F_U64_DecDigits(In);

    if (Out >= End)
        return i_Digits;

    CHAR8 *i_Last = Out + i_Digits;
    CHAR8 *i_Out = i_Last - 1;

    while (Out <= i_Out)
      {
        if (i_Out < End)
            *i_Out = 0x30 + (CHAR8)(In % 10);
        i_Out--;
        In /= 10;
      }

    return i_Digits;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_U64_ToDecW(CHAR16 * Out, CHAR16 * End, UINT64 In)
{
    const UINTN    i_Digits  = _F_U64_DecDigits(In);

    if (Out >= End)
        return i_Digits;

    CHAR16 *i_Last = Out + i_Digits;
    CHAR16 *i_Out = i_Last - 1;

    while (Out <= i_Out)
      {
        if (i_Out < End)
            *i_Out = 0x30 + (CHAR8)(In % 10);
        i_Out--;
        In /= 10;
      }

    return i_Digits;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_U32_ToHexA(CHAR8 * Out, CHAR8 * End, UINT32 In, UINTN Digits, BOOLEAN Prefix, BOOLEAN Upper)
{
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const UINTN    i_Det     = _F_U32_HexDigits(In);
    const UINTN    i_Digits  = (Digits > i_Det) ? Digits : i_Det;
    const UINTN    i_Prefix  = (Prefix) ? 2 : 0;

    if (Out >= End)
        return i_Digits + i_Prefix;

    if (i_Prefix)
    {
        DEVPATH_CharCpy(Out, End, '0');
        DEVPATH_CharCpy(Out, End, 'x');
    }

    CHAR8 *i_Last = Out + i_Digits;
    CHAR8 *i_Out = i_Last - 1;

    while (Out <= i_Out)
      {
        if (i_Out < End)
            *i_Out = i_Enc[In & 0x0F];
        i_Out--;
        In >>= 4;
      }

    return i_Digits + i_Prefix;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_U32_ToHexW(CHAR16 * Out, CHAR16 * End, UINT32 In, UINTN Digits, BOOLEAN Prefix, BOOLEAN Upper)
{
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const UINTN    i_Det     = _F_U32_HexDigits(In);
    const UINTN    i_Digits  = (Digits > i_Det) ? Digits : i_Det;
    const UINTN    i_Prefix  = (Prefix) ? 2 : 0;

    if (Out >= End)
        return i_Digits + i_Prefix;

    if (i_Prefix)
    {
        DEVPATH_CharCpy(Out, End, '0');
        DEVPATH_CharCpy(Out, End, 'x');
    }

    CHAR16 *i_Last = Out + i_Digits;
    CHAR16 *i_Out = i_Last - 1;

    while (Out <= i_Out)
      {
        if (i_Out < End)
            *i_Out = i_Enc[In & 0x0F];
        i_Out--;
        In >>= 4;
      }

    return i_Digits + i_Prefix;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_U64_ToHexA(CHAR8 * Out, CHAR8 * End, UINT64 In, UINTN Digits, BOOLEAN Prefix, BOOLEAN Upper)
{
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const UINTN    i_Det     = _F_U64_HexDigits(In);
    const UINTN    i_Digits  = (Digits > i_Det) ? Digits : i_Det;
    const UINTN    i_Prefix  = (Prefix) ? 2 : 0;

    if (Out >= End)
        return i_Digits + i_Prefix;

    if (i_Prefix)
    {
        DEVPATH_CharCpy(Out, End, '0');
        DEVPATH_CharCpy(Out, End, 'x');
    }

    CHAR8 *i_Last = Out + i_Digits;
    CHAR8 *i_Out = i_Last - 1;

    while (Out <= i_Out)
      {
        if (i_Out < End)
            *i_Out = i_Enc[In & 0x0F];
        i_Out--;
        In >>= 4;
      }

    return i_Digits + i_Prefix;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_U64_ToHexW(CHAR16 * Out, CHAR16 * End, UINT64 In, UINTN Digits, BOOLEAN Prefix, BOOLEAN Upper)
{
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const UINTN    i_Det     = _F_U64_HexDigits(In);
    const UINTN    i_Digits  = (Digits > i_Det) ? Digits : i_Det;
    const UINTN    i_Prefix  = (Prefix) ? 2 : 0;

    if (Out >= End)
        return i_Digits + i_Prefix;

    if (i_Prefix)
    {
        DEVPATH_CharCpy(Out, End, '0');
        DEVPATH_CharCpy(Out, End, 'x');
    }

    CHAR16 *i_Last = Out + i_Digits;
    CHAR16 *i_Out = i_Last - 1;

    while (Out <= i_Out)
      {
        if (i_Out < End)
            *i_Out = i_Enc[In & 0x0F];
        i_Out--;
        In >>= 4;
      }

    return i_Digits + i_Prefix;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_BIN_ToHexA(CHAR8 * Out, CHAR8 * End, const VOID * Data, UINTN Size, BOOLEAN Prefix, BOOLEAN Upper)
{
    const UINTN    i_Prefix  = (Prefix) ? 2 : 0;

    if (Out >= End)
        return (Size * 2) + i_Prefix;

    const BYTE   * i_Data    = Data;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const BYTE   * i_DEnd    = i_Data + Size;

    if (i_Prefix)
    {
        DEVPATH_CharCpy(Out, End, '0');
        DEVPATH_CharCpy(Out, End, 'x');
    }

    while ((Out + 1 < End) && (i_Data < i_DEnd))
    {
        Out[0] = i_Enc[*i_Data >>  4];
        Out[1] = i_Enc[*i_Data & 0xF];
        Out += 2;
        i_Data++;
    }

    if ((Out < End) && (i_Data < i_DEnd))
    {
        *Out = i_Enc[*i_Data >>  4];
        Out++;
    }

    return Size * 2;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_BIN_ToHexW(CHAR16 * Out, CHAR16 * End, const VOID * Data, UINTN Size, BOOLEAN Prefix, BOOLEAN Upper)
{
    const UINTN    i_Prefix  = (Prefix) ? 2 : 0;

    if (Out >= End)
        return (Size * 2) + i_Prefix;

    const BYTE   * i_Data    = Data;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const BYTE   * i_DEnd    = i_Data + Size;

    if (i_Prefix)
    {
        DEVPATH_CharCpy(Out, End, '0');
        DEVPATH_CharCpy(Out, End, 'x');
    }

    while ((Out + 1 < End) && (i_Data < i_DEnd))
    {
        Out[0] = i_Enc[*i_Data >>  4];
        Out[1] = i_Enc[*i_Data & 0xF];
        Out += 2;
        i_Data++;
    }

    if ((Out < End) && (i_Data < i_DEnd))
    {
        *Out = i_Enc[*i_Data >>  4];
        Out++;
    }

    return (Size * 2) + i_Prefix;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_BIN_ToHexSepA(CHAR8 * Out, CHAR8 * End, const VOID * Data, UINTN Size, CHAR8 Sep, BOOLEAN Upper)
{
    UINTN i_Seps = (Size > 0) ? Size - 1 : Size;

    if (Out >= End)
        return (Size * 2) + i_Seps;

    const BYTE   * i_Data    = Data;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const BYTE   * i_DEnd    = i_Data + Size;

    while ((Out < End) && (i_Data < i_DEnd))
    {
        *Out = i_Enc[*i_Data >>  4];
        Out++;
        if (Out < End)
            *Out = i_Enc[*i_Data & 0xF];
        Out++;
        if (Out < End)
            *Out = Sep;
        Out++;
        i_Data++;
    }

    return (Size * 2) + i_Seps;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_BIN_ToHexSepW(CHAR16 * Out, CHAR16 * End, const VOID * Data, UINTN Size, CHAR8 Sep, BOOLEAN Upper)
{
    UINTN i_Seps = (Size > 0) ? Size - 1 : Size;

    if (Out >= End)
        return (Size * 2) + i_Seps;

    const BYTE   * i_Data    = Data;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const BYTE   * i_DEnd    = i_Data + Size;

    while ((Out < End) && (i_Data < i_DEnd))
    {
        *Out = i_Enc[*i_Data >>  4];
        Out++;
        if (Out < End)
            *Out = i_Enc[*i_Data & 0xF];
        Out++;
        if (Out < End)
            *Out = Sep;
        Out++;
        i_Data++;
    }

    return (Size * 2) + i_Seps;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_BIN_ToHexSepRA(CHAR8 * Out, CHAR8 * End, const VOID * Data, UINTN Size, CHAR8 Sep, BOOLEAN Upper)
{
    UINTN i_Seps = (Size > 0) ? Size - 1 : Size;

    if (Out >= End)
        return (Size * 2) + i_Seps;

    const BYTE   * i_Data    = Data;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const BYTE   * i_DEnd    = i_Data + Size;

    while ((Out < End) && (i_Data < i_DEnd))
    {
        i_DEnd--;
        *Out = i_Enc[*i_DEnd >>  4];
        Out++;
        if (Out < End)
            *Out = i_Enc[*i_DEnd & 0xF];
        Out++;
        if (Out < End)
            *Out = Sep;
        Out++;
    }

    return (Size * 2) + i_Seps;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_BIN_ToHexSepRW(CHAR16 * Out, CHAR16 * End, const VOID * Data, UINTN Size, CHAR8 Sep, BOOLEAN Upper)
{
    UINTN i_Seps = (Size > 0) ? Size - 1 : Size;

    if (Out >= End)
        return (Size * 2) + i_Seps;

    const BYTE   * i_Data    = Data;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    const BYTE   * i_DEnd    = i_Data + Size;

    while ((Out < End) && (i_Data < i_DEnd))
    {
        i_DEnd--;
        *Out = i_Enc[*i_DEnd >>  4];
        Out++;
        if (Out < End)
            *Out = i_Enc[*i_DEnd & 0xF];
        Out++;
        if (Out < End)
            *Out = Sep;
        Out++;
    }

    return (Size * 2) + i_Seps;
}

//------------------------------------------------------------------------------

static _M_NOINLINE UINTN EFIAPI DEVPATH_EmptyBlockA(CHAR8 * Out, CHAR8 * End, const CHAR8 * In)
{
    CHAR8 * i_Out = Out;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, In);
    DEVPATH_CharCpy(i_Out, End, '(');
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;

}

static _M_NOINLINE UINTN EFIAPI DEVPATH_EmptyBlockW(CHAR16 * Out, CHAR16 * End, const CHAR8 * In)
{
    CHAR16 * i_Out = Out;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, In);
    DEVPATH_CharCpy(i_Out, End, '(');
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;

}

static _M_NOINLINE UINTN EFIAPI DEVPATH_GuidA(CHAR8 * Out, CHAR8 * End, const EFI_GUID * In, BOOLEAN Upper)
{
    CHAR8        * i_Out     = Out;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;

    if (Out >= End)
        return 36;

    for (UINTN i_Pos = 0; i_Pos < 3; i_Pos++)
    {
        UINTN i_Num;
        UINTN i_Digits;

        switch (i_Pos)
        {
            case 0:
                i_Num = In->Data1;
                i_Digits = 8;
                break;
            case 1:
                i_Num = In->Data2;
                i_Digits = 4;
                break;
            case 2:
                i_Num = In->Data3;
                i_Digits = 4;
                break;
        }

        i_Out += i_Digits;
        CHAR8 * i_COut = i_Out;
        while (i_Digits > 0)
          {
            i_COut--;
            if (i_COut < End)
                *i_COut = i_Enc[i_Num & 0x0F];
            i_Num >>= 4;
            i_Digits--;
          }

        if (i_Out < End)
            *i_Out = 0x2D; // '-'
        else
            return 36;
        i_Out++;
    }

    for (UINTN i_Pos = 0; i_Pos < 8; i_Pos++)
    {
        UINTN i_Num = In->Data4[i_Pos];

        if (i_Out < End)
            *i_Out = i_Enc[(i_Num >> 4) & 0x0F];
        i_Out++;
        if (i_Out < End)
            *i_Out = i_Enc[i_Num & 0x0F];
        i_Out++;

        if (i_Pos == 1)
        {
            if (i_Out < End)
                *i_Out = 0x2D; // '-'
            i_Out++;
        }

        if (i_Out >= End)
            return 36;
    }

    return 36;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_GuidW(CHAR16 * Out, CHAR16 * End, const EFI_GUID * In, BOOLEAN Upper)
{
    CHAR16       * i_Out     = Out;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;

    if (Out >= End)
        return 36;

    for (UINTN i_Pos = 0; i_Pos < 3; i_Pos++)
    {
        UINTN i_Num;
        UINTN i_Digits;

        switch (i_Pos)
        {
            case 0:
                i_Num = In->Data1;
                i_Digits = 8;
                break;
            case 1:
                i_Num = In->Data2;
                i_Digits = 4;
                break;
            case 2:
                i_Num = In->Data3;
                i_Digits = 4;
                break;
        }

        i_Out += i_Digits;
        CHAR16 * i_COut = i_Out;
        while (i_Digits > 0)
          {
            i_COut--;
            if (i_COut < End)
                *i_COut = i_Enc[i_Num & 0x0F];
            i_Num >>= 4;
            i_Digits--;
          }

        if (i_Out < End)
            *i_Out = 0x2D; // '-'
        else
            return 36;
        i_Out++;
    }

    for (UINTN i_Pos = 0; i_Pos < 8; i_Pos++)
    {
        UINTN i_Num = In->Data4[i_Pos];

        if (i_Out < End)
            *i_Out = i_Enc[(i_Num >> 4) & 0x0F];
        i_Out++;
        if (i_Out < End)
            *i_Out = i_Enc[i_Num & 0x0F];
        i_Out++;

        if (i_Pos == 1)
        {
            if (i_Out < End)
                *i_Out = 0x2D; // '-'
            i_Out++;
        }

        if (i_Out >= End)
            return 36;
    }

    return 36;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_NetProtoA(CHAR8 * Out, CHAR8 * End, UINT16 Proto, BOOLEAN Upper)
{
    CHAR8 * i_Out = Out;

    switch (Proto)
    {
        case RFC_1700_TCP_PROTOCOL:
            i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_TCP);
            break;
        case RFC_1700_UDP_PROTOCOL:
            i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_UDP);
            break;
        default:
            i_Out += DEVPATH_U32_ToHexA(i_Out, End, Proto, 0, TRUE, Upper);
            break;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_NetProtoW(CHAR16 * Out, CHAR16 * End, UINT16 Proto, BOOLEAN Upper)
{
    CHAR16 * i_Out = Out;

    switch (Proto)
    {
        case RFC_1700_TCP_PROTOCOL:
            i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_TCP);
            break;
        case RFC_1700_UDP_PROTOCOL:
            i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_UDP);
            break;
        default:
            i_Out += DEVPATH_U32_ToHexW(i_Out, End, Proto, 0, TRUE, Upper);
            break;
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_IPv4A(CHAR8 * Out, CHAR8 * End, const EFI_IPv4_ADDRESS * In)
{
    const UINT8 * i_Addr = (const UINT8 *)In;
    CHAR8 * i_Out = Out;

    for (UINTN i_Pos = 0; i_Pos < 4; i_Pos++)
    {
        if (i_Pos)
            DEVPATH_CharCpy(i_Out, End, '.');
        i_Out += DEVPATH_U32_ToDecA(i_Out, End, i_Addr[i_Pos]);
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_IPv4W(CHAR16 * Out, CHAR16 * End, const EFI_IPv4_ADDRESS * In)
{
    const UINT8 * i_Addr = (const UINT8 *)In;
    CHAR16 * i_Out = Out;

    for (UINTN i_Pos = 0; i_Pos < 4; i_Pos++)
    {
        if (i_Pos)
            DEVPATH_CharCpy(i_Out, End, '.');
        i_Out += DEVPATH_U32_ToDecW(i_Out, End, i_Addr[i_Pos]);
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_IPv6A(CHAR8 * Out, CHAR8 * End, const EFI_IPv6_ADDRESS * In, BOOLEAN Upper)
{
    const UINT16 * i_Addr = (const UINT16 *)In;
    CHAR8 * i_Out = Out;

    for (UINTN i_Pos = 0; i_Pos < 8; i_Pos++)
    {
        if (i_Pos)
            DEVPATH_CharCpy(i_Out, End, ':');
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, _M_FromBE16(i_Addr[i_Pos]), 0, FALSE, Upper);
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_IPv6W(CHAR16 * Out, CHAR16 * End, const EFI_IPv6_ADDRESS * In, BOOLEAN Upper)
{
    const UINT16 * i_Addr = (const UINT16 *)In;
    CHAR16 * i_Out = Out;

    for (UINTN i_Pos = 0; i_Pos < 8; i_Pos++)
    {
        if (i_Pos)
            DEVPATH_CharCpy(i_Out, End, ':');
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, _M_FromBE16(i_Addr[i_Pos]), 0, FALSE, Upper);
    }

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_AcpiExId_A(CHAR8 * Out, CHAR8 * End, UINT32 Id)
{
    CHAR8 * i_Out = Out;

    if (Id)
    {
        DEVPATH_CharCpy(i_Out, End, ((Id >> 10) & 0x1F) + 'A' - 1);
        DEVPATH_CharCpy(i_Out, End, ((Id >>  5) & 0x1F) + 'A' - 1);
        DEVPATH_CharCpy(i_Out, End, ((Id >>  0) & 0x1F) + 'A' - 1);
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, (Id >> 16) & 0xFFFF, 4, FALSE, TRUE);
    }
    else
        DEVPATH_CharCpy(i_Out, End, '0');

    return i_Out - Out;
}

static _M_NOINLINE UINTN EFIAPI DEVPATH_AcpiExId_W(CHAR16 * Out, CHAR16 * End, UINT32 Id)
{
    CHAR16 * i_Out = Out;

    if (Id)
    {
        DEVPATH_CharCpy(i_Out, End, ((Id >> 10) & 0x1F) + 'A' - 1);
        DEVPATH_CharCpy(i_Out, End, ((Id >>  5) & 0x1F) + 'A' - 1);
        DEVPATH_CharCpy(i_Out, End, ((Id >>  0) & 0x1F) + 'A' - 1);
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, (Id >> 16) & 0xFFFF, 4, FALSE, TRUE);
    }
    else
        DEVPATH_CharCpy(i_Out, End, '0');

    return i_Out - Out;
}

//------------------------------------------------------------------------------
// SPECIAL
//------------------------------------------------------------------------------

static SINTN EFIAPI DEVPATH_NTT_ALL_VENDOR_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, const CHAR8 * Type, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_VENDOR_DEVICE_PATH * i_Node = (EFI_VENDOR_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
    const UINTN i_VDDLen = (i_Node->Length > sizeof(EFI_VENDOR_DEVICE_PATH)) ? (i_Node->Length - sizeof(EFI_VENDOR_DEVICE_PATH)) : 0;

    if (i_Node->Length < sizeof(EFI_VENDOR_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Ven);
    i_Out += DEVPATH_StrCpyAA(i_Out, End, Type);

    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_GuidA(i_Out, End, &(i_Node->VendorGUID), TRUE);
    if (i_VDDLen > 0)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_BIN_ToHexA(i_Out, End, &(i_Node->VendorDefinedData), i_VDDLen, FALSE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_ALL_VENDOR_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, const CHAR8 * Type, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_VENDOR_DEVICE_PATH * i_Node = (EFI_VENDOR_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
    const UINTN i_VDDLen = (i_Node->Length > sizeof(EFI_VENDOR_DEVICE_PATH)) ? (i_Node->Length - sizeof(EFI_VENDOR_DEVICE_PATH)) : 0;

    if (i_Node->Length < sizeof(EFI_VENDOR_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Ven);
    i_Out += DEVPATH_StrCpyAW(i_Out, End, Type);

    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_GuidW(i_Out, End, &(i_Node->VendorGUID), TRUE);
    if (i_VDDLen > 0)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_BIN_ToHexW(i_Out, End, &(i_Node->VendorDefinedData), i_VDDLen, FALSE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

//------------------------------------------------------------------------------
// 0x01 - EFI_HARDWARE_DEVICE_PATH_TYPE
//------------------------------------------------------------------------------

// 0x01 - EFI_DEVICE_PATH_SUBTYPE_PCI
static SINTN EFIAPI DEVPATH_NTT_HW_PCI_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_PCI_DEVICE_PATH * i_Node = (EFI_PCI_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_PCI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Pci);

    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->Device, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->Function, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_HW_PCI_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_PCI_DEVICE_PATH * i_Node = (EFI_PCI_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_PCI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Pci);

    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->Device, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->Function, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x02 - EFI_DEVICE_PATH_SUBTYPE_PCCARD
static SINTN EFIAPI DEVPATH_NTT_HW_PCCARD_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_PCCARD_DEVICE_PATH * i_Node = (EFI_PCCARD_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_PCCARD_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_PcCard);

    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->FunctionNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_HW_PCCARD_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_PCCARD_DEVICE_PATH * i_Node = (EFI_PCCARD_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_PCCARD_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_PcCard);

    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->FunctionNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x03 - EFI_DEVICE_PATH_SUBTYPE_MEMMAP
static SINTN EFIAPI DEVPATH_NTT_HW_MEMMAP_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_MEMORY_MAPPED_DEVICE_PATH * i_Node = (EFI_MEMORY_MAPPED_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_MEMORY_MAPPED_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_MemoryMapped);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->MemoryType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->StartAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->EndAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_HW_MEMMAP_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_MEMORY_MAPPED_DEVICE_PATH * i_Node = (EFI_MEMORY_MAPPED_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_MEMORY_MAPPED_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_MemoryMapped);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->MemoryType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->StartAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->EndAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x04 - EFI_DEVICE_PATH_SUBTYPE_VENDOR
static SINTN EFIAPI DEVPATH_NTT_HW_VENDOR_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    return DEVPATH_NTT_ALL_VENDOR_U(Out, End, DeviceNode, DEVPATH_STR_Hw, DisplayOnly, AllowShortcuts);
}

static SINTN EFIAPI DEVPATH_NTT_HW_VENDOR_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    return DEVPATH_NTT_ALL_VENDOR_W(Out, End, DeviceNode, DEVPATH_STR_Hw, DisplayOnly, AllowShortcuts);
}

// 0x05 - EFI_DEVICE_PATH_SUBTYPE_CONTROLLER
static SINTN EFIAPI DEVPATH_NTT_HW_CONTROLLER_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_CONTROLLER_DEVICE_PATH * i_Node = (EFI_CONTROLLER_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_CONTROLLER_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Ctrl);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->ControllerNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_HW_CONTROLLER_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_CONTROLLER_DEVICE_PATH * i_Node = (EFI_CONTROLLER_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_CONTROLLER_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Ctrl);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->ControllerNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x06 - EFI_DEVICE_PATH_SUBTYPE_BMC
static SINTN EFIAPI DEVPATH_NTT_HW_BMC_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_BMC_DEVICE_PATH * i_Node = (EFI_BMC_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_BMC_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_BMC);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->InterfaceType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->BaseAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_HW_BMC_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_BMC_DEVICE_PATH * i_Node = (EFI_BMC_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_BMC_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_BMC);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->InterfaceType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->BaseAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

//------------------------------------------------------------------------------
// 0x02 - EFI_ACPI_DEVICE_PATH_TYPE
//------------------------------------------------------------------------------

// 0x01 - EFI_DEVICE_PATH_SUBTYPE_ACPI
static SINTN EFIAPI DEVPATH_NTT_ACPI_ACPI_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ACPI_DEVICE_PATH * i_Node = (EFI_ACPI_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_Name = DEVPATH_STR_Acpi;
    UINTN i_Fmt = 0;
    UINT32 i_HID;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_ACPI_DEVICE_PATH))
        return -1;

    if ((i_Node->HID & PNP_EISA_ID_MASK) == PNP_EISA_ID_CONST)
    {
        i_HID = EISA_ID_TO_NUM(i_Node->HID);
        switch (i_HID)
        {
            case 0x301:
                i_Name = DEVPATH_STR_Keyboard;
                break;
            case 0x401:
                i_Name = DEVPATH_STR_ParallelPort;
                break;
            case 0x501:
                i_Name = DEVPATH_STR_Serial;
                break;
            case 0x604:
                i_Name = DEVPATH_STR_Floppy;
                break;
            case 0xA03:
                i_Name = DEVPATH_STR_PciRoot;
                break;
            case 0xA08:
                i_Name = DEVPATH_STR_PcieRoot;
                break;
            default:
                i_Fmt = 1;
                break;
        }
    }
    else
    {
        i_HID = i_Node->HID;
        i_Fmt = 2;
    }

    i_Out += DEVPATH_StrCpyAA(i_Out, End, i_Name);

    DEVPATH_CharCpy(i_Out, End, '(');
    switch (i_Fmt)
    {
        case 1:
            i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_PNP);
            i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_HID, 4, FALSE, TRUE);
            break;
        case 2:
            i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_HID, 8, TRUE, TRUE);
            break;
    }

    if ((i_Fmt == 0) || (i_Node->UID > 0) || (!DisplayOnly))
    {
        if (i_Fmt)
            DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->UID, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_ACPI_ACPI_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ACPI_DEVICE_PATH * i_Node = (EFI_ACPI_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_Name = DEVPATH_STR_Acpi;
    UINTN i_Fmt = 0;
    UINT32 i_HID;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_ACPI_DEVICE_PATH))
        return -1;

    if ((i_Node->HID & PNP_EISA_ID_MASK) == PNP_EISA_ID_CONST)
    {
        i_HID = EISA_ID_TO_NUM(i_Node->HID);
        switch (i_HID)
        {
            case 0x301:
                i_Name = DEVPATH_STR_Keyboard;
                break;
            case 0x401:
                i_Name = DEVPATH_STR_ParallelPort;
                break;
            case 0x501:
                i_Name = DEVPATH_STR_Serial;
                break;
            case 0x604:
                i_Name = DEVPATH_STR_Floppy;
                break;
            case 0xA03:
                i_Name = DEVPATH_STR_PciRoot;
                break;
            case 0xA08:
                i_Name = DEVPATH_STR_PcieRoot;
                break;
            default:
                i_Fmt = 1;
                break;
        }
    }
    else
    {
        i_HID = i_Node->HID;
        i_Fmt = 2;
    }

    i_Out += DEVPATH_StrCpyAW(i_Out, End, i_Name);

    DEVPATH_CharCpy(i_Out, End, '(');
    switch (i_Fmt)
    {
        case 1:
            i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_PNP);
            i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_HID, 4, FALSE, TRUE);
            break;
        case 2:
            i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_HID, 8, TRUE, TRUE);
            break;
    }

    if ((i_Fmt == 0) || (i_Node->UID > 0) || (!DisplayOnly))
    {
        if (i_Fmt)
            DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->UID, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x02 - EFI_DEVICE_PATH_SUBTYPE_ACPI_EX
static SINTN EFIAPI DEVPATH_NTT_ACPI_ACPI_EX_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ACPI_EX_DEVICE_PATH * i_Node = (EFI_ACPI_EX_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_DefName = DEVPATH_STR_AcpiEx;
    const CHAR8 * i_Name = NULL;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_ACPI_EX_DEVICE_PATH))
        return -1;

    const CHAR8 * i_HidStr = i_Node->Strings;
    const UINTN i_HidLen = _F_StrLenA(i_HidStr);
    BOOLEAN i_HidUse = (i_HidLen > 0);
    const CHAR8 * i_UidStr = i_HidStr + i_HidLen + 1;
    const UINTN i_UidLen = _F_StrLenA(i_UidStr);
    BOOLEAN i_UidUse = (i_UidLen > 0);
    const CHAR8 * i_CidStr = i_UidStr + i_UidLen + 1;
    const UINTN i_CidLen = _F_StrLenA(i_CidStr);
    BOOLEAN i_CidUse = (i_CidLen > 0);

    if (DisplayOnly)
    {
        if ((EISA_ID_TO_NUM(i_Node->HID) == 0x0A08) || (EISA_ID_TO_NUM(i_Node->CID) == 0x0A08))
            i_Name = DEVPATH_STR_PcieRoot;
        else if ((EISA_ID_TO_NUM(i_Node->HID) == 0x0A03) || (EISA_ID_TO_NUM(i_Node->CID) == 0x0A03))
            i_Name = DEVPATH_STR_PciRoot;
    }

    // Use AcpiEx because ... reasons
    if ((i_HidLen == 0) && (i_CidLen == 0) && (i_UidLen > 0))
        i_DefName = DEVPATH_STR_AcpiExp;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Name) ? i_Name : i_DefName);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (!i_Name)
    {
        if ((!DisplayOnly) && (i_DefName != DEVPATH_STR_AcpiExp))
        {
            i_HidUse = TRUE;
            i_UidUse = TRUE;
            i_CidUse = TRUE;

            i_Out += DEVPATH_AcpiExId_A(i_Out, End, i_Node->HID);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_AcpiExId_A(i_Out, End, i_Node->CID);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->UID, 0, TRUE, TRUE);
            DEVPATH_CharCpy(i_Out, End, ',');
        }

        if (i_HidUse)
            i_Out += DEVPATH_StrCpyAA(i_Out, End, i_HidStr);
        else
            i_Out += DEVPATH_AcpiExId_A(i_Out, End, i_Node->HID);
        DEVPATH_CharCpy(i_Out, End, ',');
        if (i_CidUse)
            i_Out += DEVPATH_StrCpyAA(i_Out, End, i_CidStr);
        else
            i_Out += DEVPATH_AcpiExId_A(i_Out, End, i_Node->CID);
        DEVPATH_CharCpy(i_Out, End, ',');
    }

    if (i_UidUse)
        i_Out += DEVPATH_StrCpyAA(i_Out, End, i_UidStr);
    else
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->UID, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_ACPI_ACPI_EX_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ACPI_EX_DEVICE_PATH * i_Node = (EFI_ACPI_EX_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_DefName = DEVPATH_STR_AcpiEx;
    const CHAR8 * i_Name = NULL;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_ACPI_EX_DEVICE_PATH))
        return -1;

    const CHAR8 * i_HidStr = i_Node->Strings;
    const UINTN i_HidLen = _F_StrLenA(i_HidStr);
    BOOLEAN i_HidUse = (i_HidLen > 0);
    const CHAR8 * i_UidStr = i_HidStr + i_HidLen + 1;
    const UINTN i_UidLen = _F_StrLenA(i_UidStr);
    BOOLEAN i_UidUse = (i_UidLen > 0);
    const CHAR8 * i_CidStr = i_UidStr + i_UidLen + 1;
    const UINTN i_CidLen = _F_StrLenA(i_CidStr);
    BOOLEAN i_CidUse = (i_CidLen > 0);

    if (DisplayOnly)
    {
        if ((EISA_ID_TO_NUM(i_Node->HID) == 0x0A08) || (EISA_ID_TO_NUM(i_Node->CID) == 0x0A08))
            i_Name = DEVPATH_STR_PcieRoot;
        else if ((EISA_ID_TO_NUM(i_Node->HID) == 0x0A03) || (EISA_ID_TO_NUM(i_Node->CID) == 0x0A03))
            i_Name = DEVPATH_STR_PciRoot;
    }

    // Use AcpiEx because ... reasons
    if ((i_HidLen == 0) && (i_CidLen == 0) && (i_UidLen > 0))
        i_DefName = DEVPATH_STR_AcpiExp;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Name) ? i_Name : i_DefName);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (!i_Name)
    {
        if ((!DisplayOnly) && (i_DefName != DEVPATH_STR_AcpiExp))
        {
            i_HidUse = TRUE;
            i_UidUse = TRUE;
            i_CidUse = TRUE;

            i_Out += DEVPATH_AcpiExId_W(i_Out, End, i_Node->HID);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_AcpiExId_W(i_Out, End, i_Node->CID);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->UID, 0, TRUE, TRUE);
            DEVPATH_CharCpy(i_Out, End, ',');
        }

        if (i_HidUse)
            i_Out += DEVPATH_StrCpyAW(i_Out, End, i_HidStr);
        else
            i_Out += DEVPATH_AcpiExId_W(i_Out, End, i_Node->HID);
        DEVPATH_CharCpy(i_Out, End, ',');
        if (i_CidUse)
            i_Out += DEVPATH_StrCpyAW(i_Out, End, i_CidStr);
        else
            i_Out += DEVPATH_AcpiExId_W(i_Out, End, i_Node->CID);
        DEVPATH_CharCpy(i_Out, End, ',');
    }

    if (i_UidUse)
        i_Out += DEVPATH_StrCpyAW(i_Out, End, i_UidStr);
    else
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->UID, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x03 - EFI_DEVICE_PATH_SUBTYPE_ADR
static SINTN EFIAPI DEVPATH_NTT_ACPI_ADR_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ADR_DEVICE_PATH * i_Node = (EFI_ADR_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
    const UINTN i_AddrCnt = (i_Node->Length > sizeof(EFI_ADR_DEVICE_PATH)) ? ((i_Node->Length - sizeof(EFI_ADR_DEVICE_PATH)) / sizeof(UINT32)) : 0;

    if (i_Node->Length < sizeof(EFI_ADR_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_AcpiAdr);
    DEVPATH_CharCpy(i_Out, End, '(');
    for (UINTN i_Pos = 0; i_Pos < i_AddrCnt ; i_Pos++)
    {
        if (i_Pos)
            DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->_ADR[i_Pos], 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_ACPI_ADR_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ADR_DEVICE_PATH * i_Node = (EFI_ADR_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
    const UINTN i_AddrCnt = (i_Node->Length > sizeof(EFI_ADR_DEVICE_PATH)) ? ((i_Node->Length - sizeof(EFI_ADR_DEVICE_PATH)) / sizeof(UINT32)) : 0;

    if (i_Node->Length < sizeof(EFI_ADR_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_AcpiAdr);
    DEVPATH_CharCpy(i_Out, End, '(');
    for (UINTN i_Pos = 0; i_Pos < i_AddrCnt ; i_Pos++)
    {
        if (i_Pos)
            DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->_ADR[i_Pos], 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

//------------------------------------------------------------------------------
// 0x03 - EFI_MESSAGING_DEVICE_PATH_TYPE
//------------------------------------------------------------------------------

// 0x01 - EFI_DEVICE_PATH_SUBTYPE_ATAPI
static SINTN EFIAPI DEVPATH_NTT_MSG_ATAPI_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ATAPI_DEVICE_PATH * i_Node = (EFI_ATAPI_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_ATAPI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Ata);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (!DisplayOnly)
    {
        i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->PrimarySecondary) ? DEVPATH_STR_Secondary : DEVPATH_STR_Primary);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->SlaveMaster) ? DEVPATH_STR_Slave : DEVPATH_STR_Master);
        DEVPATH_CharCpy(i_Out, End, ',');
    }
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_ATAPI_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ATAPI_DEVICE_PATH * i_Node = (EFI_ATAPI_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_ATAPI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Ata);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (!DisplayOnly)
    {
        i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->PrimarySecondary) ? DEVPATH_STR_Secondary : DEVPATH_STR_Primary);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->SlaveMaster) ? DEVPATH_STR_Slave : DEVPATH_STR_Master);
        DEVPATH_CharCpy(i_Out, End, ',');
    }
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x02 - EFI_DEVICE_PATH_SUBTYPE_SCSI
static SINTN EFIAPI DEVPATH_NTT_MSG_SCSI_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SCSI_DEVICE_PATH * i_Node = (EFI_SCSI_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_SCSI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Scsi);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->PUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_SCSI_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SCSI_DEVICE_PATH * i_Node = (EFI_SCSI_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_SCSI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Scsi);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->PUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x03 - EFI_DEVICE_PATH_SUBTYPE_FIBRECHANNEL
static SINTN EFIAPI DEVPATH_NTT_MSG_FIBRECHANNEL_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_FIBRECHANNEL_DEVICE_PATH * i_Node = (EFI_FIBRECHANNEL_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_FIBRECHANNEL_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Fibre);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->WWN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_FIBRECHANNEL_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_FIBRECHANNEL_DEVICE_PATH * i_Node = (EFI_FIBRECHANNEL_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_FIBRECHANNEL_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Fibre);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->WWN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x04 - EFI_DEVICE_PATH_SUBTYPE_1394
static SINTN EFIAPI DEVPATH_NTT_MSG_1394_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_1394_DEVICE_PATH * i_Node = (EFI_1394_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_1394_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_I1394);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->Guid, 16, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_1394_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_1394_DEVICE_PATH * i_Node = (EFI_1394_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_1394_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_I1394);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->Guid, 16, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x05 - EFI_DEVICE_PATH_SUBTYPE_USB
static SINTN EFIAPI DEVPATH_NTT_MSG_USB_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_USB_DEVICE_PATH * i_Node = (EFI_USB_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_USB_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_USB);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->ParentPortNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->InterfaceNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_USB_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_USB_DEVICE_PATH * i_Node = (EFI_USB_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_USB_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_USB);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->ParentPortNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->InterfaceNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x06 - EFI_DEVICE_PATH_SUBTYPE_I2O
static SINTN EFIAPI DEVPATH_NTT_MSG_I2O_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_I2O_DEVICE_PATH * i_Node = (EFI_I2O_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_I2O_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_I2O);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->TID, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_I2O_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_I2O_DEVICE_PATH * i_Node = (EFI_I2O_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_I2O_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_I2O);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->TID, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x09 - EFI_DEVICE_PATH_SUBTYPE_INFINIBAND
static SINTN EFIAPI DEVPATH_NTT_MSG_INFINIBAND_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_INFINIBAND_DEVICE_PATH * i_Node = (EFI_INFINIBAND_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_INFINIBAND_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Infiniband);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->ResourceFlags, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_GuidA(i_Out, End, &(i_Node->PortGID), TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->ServiceId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->TargetPortId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->DeviceId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_INFINIBAND_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_INFINIBAND_DEVICE_PATH * i_Node = (EFI_INFINIBAND_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_INFINIBAND_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Infiniband);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->ResourceFlags, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_GuidW(i_Out, End, &(i_Node->PortGID), TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->ServiceId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->TargetPortId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->DeviceId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x0A - EFI_DEVICE_PATH_SUBTYPE_UART_FLOW_CONTROL
static SINTN EFIAPI DEVPATH_NTT_MSG_UART_FLOW_CONTROL_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_UART_FLOW_CONTROL_DEVICE_PATH * i_Node = (EFI_UART_FLOW_CONTROL_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_CtlName;
    CHAR8 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_UART_FLOW_CONTROL_DEVICE_PATH))
        return -1;

    switch ((i_Node->FlowControlMap) & 0x3)
    {
        case 0:
            i_CtlName = DEVPATH_STR_None;
            break;
        case 1:
            i_CtlName = DEVPATH_STR_Hardware;
            break;
        case 2:
            i_CtlName = DEVPATH_STR_XonXoff;
            break;
        default:
            i_CtlName = NULL;
            break;
    }

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_UartFlowCtrl);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_CtlName)
        i_Out += DEVPATH_StrCpyAA(i_Out, End, i_CtlName);
    else
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->FlowControlMap, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_UART_FLOW_CONTROL_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_UART_FLOW_CONTROL_DEVICE_PATH * i_Node = (EFI_UART_FLOW_CONTROL_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_CtlName;
    CHAR16 * i_Out = Out;

    if (i_Node->Length < sizeof(EFI_UART_FLOW_CONTROL_DEVICE_PATH))
        return -1;

    switch ((i_Node->FlowControlMap) & 0x3)
    {
        case 0:
            i_CtlName = DEVPATH_STR_None;
            break;
        case 1:
            i_CtlName = DEVPATH_STR_Hardware;
            break;
        case 2:
            i_CtlName = DEVPATH_STR_XonXoff;
            break;
        default:
            i_CtlName = NULL;
            break;
    }

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_UartFlowCtrl);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_CtlName)
        i_Out += DEVPATH_StrCpyAW(i_Out, End, i_CtlName);
    else
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->FlowControlMap, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x0A - EFI_DEVICE_PATH_SUBTYPE_SAS
static SINTN EFIAPI DEVPATH_NTT_MSG_SAS_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SAS_DEVICE_PATH * i_Node = (EFI_SAS_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
    BOOLEAN i_Zeroes = TRUE;

    if (i_Node->Length < sizeof(EFI_SAS_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_SAS);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->SasAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->RelativeTargetPort, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');

    if ((i_Node->DeviceTopology & 0x80) == 0)
    {
        if ((i_Node->DeviceTopology & 0x0F) == 0)
        {
            i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_NoTopology);
        }
        else if ((i_Node->DeviceTopology & 0x0F) <= 2)
        {
            i_Zeroes = FALSE;
            i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->DeviceTopology & 0x10) ? DEVPATH_STR_SATA : DEVPATH_STR_SAS);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->DeviceTopology & 0x20) ? DEVPATH_STR_External : DEVPATH_STR_Internal);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->DeviceTopology & 0x40) ? DEVPATH_STR_Expanded : DEVPATH_STR_Direct);

            const UINT32 i_Val = ((i_Node->DeviceTopology & 0x0F) == 1) ? 0 : (((i_Node->DeviceTopology >> 8) & 0xFF) + 1);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Val, 0, TRUE, TRUE);
        }
    }
    else
    {
      i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->DeviceTopology, 0, TRUE, TRUE);
    }

    if (i_Zeroes)
    {
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
    }

    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_SAS_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SAS_DEVICE_PATH * i_Node = (EFI_SAS_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
    BOOLEAN i_Zeroes = TRUE;

    if (i_Node->Length < sizeof(EFI_SAS_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_SAS);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->SasAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->RelativeTargetPort, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');

    if ((i_Node->DeviceTopology & 0x80) == 0)
    {
        if ((i_Node->DeviceTopology & 0x0F) == 0)
        {
            i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_NoTopology);
        }
        else if ((i_Node->DeviceTopology & 0x0F) <= 2)
        {
            i_Zeroes = FALSE;
            i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->DeviceTopology & 0x10) ? DEVPATH_STR_SATA : DEVPATH_STR_SAS);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->DeviceTopology & 0x20) ? DEVPATH_STR_External : DEVPATH_STR_Internal);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->DeviceTopology & 0x40) ? DEVPATH_STR_Expanded : DEVPATH_STR_Direct);

            const UINT32 i_Val = ((i_Node->DeviceTopology & 0x0F) == 1) ? 0 : (((i_Node->DeviceTopology >> 8) & 0xFF) + 1);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Val, 0, TRUE, TRUE);
        }
    }
    else
    {
      i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->DeviceTopology, 0, TRUE, TRUE);
    }

    if (i_Zeroes)
    {
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
    }

    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x0A - EFI_DEVICE_PATH_SUBTYPE_VENDOR_DEFINED_MESSAGING
static SINTN EFIAPI DEVPATH_NTT_MSG_VENDOR_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    if (AllowShortcuts)
    {
        EFI_VENDOR_DEVICE_PATH * i_VNode = (EFI_VENDOR_DEVICE_PATH *)DeviceNode;

        if (DeviceNode->Length < sizeof(EFI_VENDOR_DEVICE_PATH))
            return -1;

        if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiPcAnsiGuid))
            return DEVPATH_EmptyBlockA(Out, End, DEVPATH_STR_VenPcAnsi);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiVT100Guid))
            return DEVPATH_EmptyBlockA(Out, End, DEVPATH_STR_VenVt100);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiVT100PlusGuid))
            return DEVPATH_EmptyBlockA(Out, End, DEVPATH_STR_VenVt100Plus);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiVTUTF8Guid))
            return DEVPATH_EmptyBlockA(Out, End, DEVPATH_STR_VenUtf8);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiUartDevicePathGuid))
            return DEVPATH_NTT_MSG_UART_FLOW_CONTROL_U(Out, End, DeviceNode, DisplayOnly, AllowShortcuts);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiSasDevicePathGuid))
            return DEVPATH_NTT_MSG_SAS_U(Out, End, DeviceNode, DisplayOnly, AllowShortcuts);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiDebugPortProtocolGuid))
            return DEVPATH_EmptyBlockA(Out, End, DEVPATH_STR_DebugPort);
    }

    return DEVPATH_NTT_ALL_VENDOR_U(Out, End, DeviceNode, DEVPATH_STR_Msg, DisplayOnly, AllowShortcuts);
}

static SINTN EFIAPI DEVPATH_NTT_MSG_VENDOR_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    if (AllowShortcuts)
    {
        EFI_VENDOR_DEVICE_PATH * i_VNode = (EFI_VENDOR_DEVICE_PATH *)DeviceNode;

        if (DeviceNode->Length < sizeof(EFI_VENDOR_DEVICE_PATH))
            return -1;

        if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiPcAnsiGuid))
            return DEVPATH_EmptyBlockW(Out, End, DEVPATH_STR_VenPcAnsi);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiVT100Guid))
            return DEVPATH_EmptyBlockW(Out, End, DEVPATH_STR_VenVt100);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiVT100PlusGuid))
            return DEVPATH_EmptyBlockW(Out, End, DEVPATH_STR_VenVt100Plus);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiVTUTF8Guid))
            return DEVPATH_EmptyBlockW(Out, End, DEVPATH_STR_VenUtf8);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiUartDevicePathGuid))
            return DEVPATH_NTT_MSG_UART_FLOW_CONTROL_W(Out, End, DeviceNode, DisplayOnly, AllowShortcuts);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiSasDevicePathGuid))
            return DEVPATH_NTT_MSG_SAS_W(Out, End, DeviceNode, DisplayOnly, AllowShortcuts);
        else if (_F_IsEqualGUID(&(i_VNode->VendorGUID), &gEfiDebugPortProtocolGuid))
            return DEVPATH_EmptyBlockW(Out, End, DEVPATH_STR_DebugPort);
    }

    return DEVPATH_NTT_ALL_VENDOR_W(Out, End, DeviceNode, DEVPATH_STR_Msg, DisplayOnly, AllowShortcuts);
}

// 0x0B - EFI_DEVICE_PATH_SUBTYPE_MAC_ADDRESS
static SINTN EFIAPI DEVPATH_NTT_MSG_MAC_ADDRESS_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_MAC_ADDRESS_DEVICE_PATH * i_Node = (EFI_MAC_ADDRESS_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
    UINTN i_AddrSize = sizeof(EFI_MAC_ADDRESS);

    if (DeviceNode->Length < sizeof(EFI_MAC_ADDRESS_DEVICE_PATH))
        return -1;

    if (i_Node->IfType < 0x02)
        i_AddrSize = 6;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_MAC);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexA(i_Out, End, i_Node->MACAddress, i_AddrSize, FALSE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->IfType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_MAC_ADDRESS_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_MAC_ADDRESS_DEVICE_PATH * i_Node = (EFI_MAC_ADDRESS_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
    UINTN i_AddrSize = sizeof(EFI_MAC_ADDRESS);

    if (DeviceNode->Length < sizeof(EFI_MAC_ADDRESS_DEVICE_PATH))
        return -1;

    if (i_Node->IfType < 0x02)
        i_AddrSize = 6;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_MAC);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexW(i_Out, End, i_Node->MACAddress, i_AddrSize, FALSE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->IfType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x0C - EFI_DEVICE_PATH_SUBTYPE_IPV4
static SINTN EFIAPI DEVPATH_NTT_MSG_IPV4_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_IPV4_DEVICE_PATH * i_Node = (EFI_IPV4_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < (sizeof(EFI_IPV4_DEVICE_PATH) - (2 * sizeof(EFI_IPv4_ADDRESS))))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_IPv4);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_IPv4A(i_Out, End, &(i_Node->RemoteIpAddress));
    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_NetProtoA(i_Out, End, i_Node->Protocol, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->StaticIpAddress) ? DEVPATH_STR_Static : DEVPATH_STR_DHCP);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_IPv4A(i_Out, End, &(i_Node->LocalIpAddress));
        if (i_Node->Length >= sizeof(EFI_IPV4_DEVICE_PATH))
        {
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv4A(i_Out, End, &(i_Node->GatewayIpAddress));
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv4A(i_Out, End, &(i_Node->SubnetMask));
        }
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_IPV4_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_IPV4_DEVICE_PATH * i_Node = (EFI_IPV4_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < (sizeof(EFI_IPV4_DEVICE_PATH) - (2 * sizeof(EFI_IPv4_ADDRESS))))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_IPv4);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_IPv4W(i_Out, End, &(i_Node->RemoteIpAddress));
    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_NetProtoW(i_Out, End, i_Node->Protocol, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->StaticIpAddress) ? DEVPATH_STR_Static : DEVPATH_STR_DHCP);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_IPv4W(i_Out, End, &(i_Node->LocalIpAddress));
        if (i_Node->Length >= sizeof(EFI_IPV4_DEVICE_PATH))
        {
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv4W(i_Out, End, &(i_Node->GatewayIpAddress));
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv4W(i_Out, End, &(i_Node->SubnetMask));
        }
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x0D - EFI_DEVICE_PATH_SUBTYPE_IPV6
static SINTN EFIAPI DEVPATH_NTT_MSG_IPV6_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_IPV6_DEVICE_PATH * i_Node = (EFI_IPV6_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_Origin;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < (sizeof(EFI_IPV6_DEVICE_PATH) - (sizeof(UINT8) + sizeof(EFI_IPv6_ADDRESS))))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_IPv6);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_IPv6A(i_Out, End, &(i_Node->RemoteIpAddress), TRUE);
    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_NetProtoA(i_Out, End, i_Node->Protocol, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        switch (i_Node->IPAddressOrigin)
        {
            case 0:
                i_Origin = DEVPATH_STR_Static;
                break;
            case 1:
                i_Origin = DEVPATH_STR_StatelessAutoConfigure;
                break;
            default:
                i_Origin = DEVPATH_STR_StatefulAutoConfigure;
                break;
        }
        i_Out += DEVPATH_StrCpyAA(i_Out, End, i_Origin);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_IPv6A(i_Out, End, &(i_Node->LocalIpAddress), TRUE);
        if (i_Node->Length >= sizeof(EFI_IPV6_DEVICE_PATH))
        {
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->PrefixLength, 0, TRUE, TRUE);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv6A(i_Out, End, &(i_Node->GatewayIpAddress), TRUE);
        }
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_IPV6_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_IPV6_DEVICE_PATH * i_Node = (EFI_IPV6_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_Origin;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < (sizeof(EFI_IPV6_DEVICE_PATH) - (sizeof(UINT8) + sizeof(EFI_IPv6_ADDRESS))))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_IPv6);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_IPv6W(i_Out, End, &(i_Node->RemoteIpAddress), TRUE);
    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_NetProtoW(i_Out, End, i_Node->Protocol, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        switch (i_Node->IPAddressOrigin)
        {
            case 0:
                i_Origin = DEVPATH_STR_Static;
                break;
            case 1:
                i_Origin = DEVPATH_STR_StatelessAutoConfigure;
                break;
            default:
                i_Origin = DEVPATH_STR_StatefulAutoConfigure;
                break;
        }
        i_Out += DEVPATH_StrCpyAW(i_Out, End, i_Origin);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_IPv6W(i_Out, End, &(i_Node->LocalIpAddress), TRUE);
        if (i_Node->Length >= sizeof(EFI_IPV6_DEVICE_PATH))
        {
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->PrefixLength, 0, TRUE, TRUE);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv6W(i_Out, End, &(i_Node->GatewayIpAddress), TRUE);
        }
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x0E - EFI_DEVICE_PATH_SUBTYPE_UART
static SINTN EFIAPI DEVPATH_NTT_MSG_UART_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_UART_DEVICE_PATH * i_Node = (EFI_UART_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
    CHAR8 i_Parity;

    if (DeviceNode->Length < sizeof(EFI_UART_DEVICE_PATH))
        return -1;

    switch (i_Node->Parity)
    {
        case 0:
            i_Parity = 'D';
            break;
        case 1:
            i_Parity = 'N';
            break;
        case 2:
            i_Parity = 'E';
            break;
        case 3:
            i_Parity = 'O';
            break;
        case 4:
            i_Parity = 'M';
            break;
        case 5:
            i_Parity = 'S';
            break;
        default:
            i_Parity = 'x';
            break;
    }

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Uart);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Node->BaudRate)
        i_Out += DEVPATH_U64_ToDecA(i_Out, End, i_Node->BaudRate);
    else
        i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_DEFAULT);
    DEVPATH_CharCpy(i_Out, End, ',');
    if (i_Node->DataBits)
        i_Out += DEVPATH_U32_ToDecA(i_Out, End, i_Node->DataBits);
    else
        i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_DEFAULT);
    DEVPATH_CharCpy(i_Out, End, ',');
    DEVPATH_CharCpy(i_Out, End, i_Parity);
    DEVPATH_CharCpy(i_Out, End, ',');
    switch (i_Node->StopBits)
    {
        case 0:
            DEVPATH_CharCpy(i_Out, End, 'D');
            break;
        case 1:
            DEVPATH_CharCpy(i_Out, End, '1');
            break;
        case 2:
            DEVPATH_CharCpy(i_Out, End, '1');
            DEVPATH_CharCpy(i_Out, End, '.');
            DEVPATH_CharCpy(i_Out, End, '5');
            break;
        case 3:
            DEVPATH_CharCpy(i_Out, End, '2');
            break;
        default:
            DEVPATH_CharCpy(i_Out, End, 'x');
            break;
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_UART_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_UART_DEVICE_PATH * i_Node = (EFI_UART_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
    CHAR8 i_Parity;

    if (DeviceNode->Length < sizeof(EFI_UART_DEVICE_PATH))
        return -1;

    switch (i_Node->Parity)
    {
        case 0:
            i_Parity = 'D';
            break;
        case 1:
            i_Parity = 'N';
            break;
        case 2:
            i_Parity = 'E';
            break;
        case 3:
            i_Parity = 'O';
            break;
        case 4:
            i_Parity = 'M';
            break;
        case 5:
            i_Parity = 'S';
            break;
        default:
            i_Parity = 'x';
            break;
    }

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Uart);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Node->BaudRate)
        i_Out += DEVPATH_U64_ToDecW(i_Out, End, i_Node->BaudRate);
    else
        i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_DEFAULT);
    DEVPATH_CharCpy(i_Out, End, ',');
    if (i_Node->DataBits)
        i_Out += DEVPATH_U32_ToDecW(i_Out, End, i_Node->DataBits);
    else
        i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_DEFAULT);
    DEVPATH_CharCpy(i_Out, End, ',');
    DEVPATH_CharCpy(i_Out, End, i_Parity);
    DEVPATH_CharCpy(i_Out, End, ',');
    switch (i_Node->StopBits)
    {
        case 0:
            DEVPATH_CharCpy(i_Out, End, 'D');
            break;
        case 1:
            DEVPATH_CharCpy(i_Out, End, '1');
            break;
        case 2:
            DEVPATH_CharCpy(i_Out, End, '1');
            DEVPATH_CharCpy(i_Out, End, '.');
            DEVPATH_CharCpy(i_Out, End, '5');
            break;
        case 3:
            DEVPATH_CharCpy(i_Out, End, '2');
            break;
        default:
            DEVPATH_CharCpy(i_Out, End, 'x');
            break;
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x0F - EFI_DEVICE_PATH_SUBTYPE_USB_CLASS
static SINTN EFIAPI DEVPATH_NTT_MSG_USB_CLASS_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_USB_CLASS_DEVICE_PATH * i_Node = (EFI_USB_CLASS_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
    const CHAR8 * i_Class = NULL;
    BOOLEAN i_SubClass = FALSE;

    if (DeviceNode->Length < sizeof(EFI_USB_CLASS_DEVICE_PATH))
        return -1;

    switch (i_Node->DeviceClass)
    {
        case USB_CLASS_AUDIO:
            i_Class = DEVPATH_STR_UsbAudio;
            break;
        case USB_CLASS_CDCCONTROL:
            i_Class = DEVPATH_STR_UsbCDCControl;
            break;
        case USB_CLASS_HID:
            i_Class = DEVPATH_STR_UsbHID;
            break;
        case USB_CLASS_IMAGE:
            i_Class = DEVPATH_STR_UsbImage;
            break;
        case USB_CLASS_PRINTER:
            i_Class = DEVPATH_STR_UsbPrinter;
            break;
        case USB_CLASS_MASS_STORAGE:
            i_Class = DEVPATH_STR_UsbMassStorage;
            break;
        case USB_CLASS_HUB:
            i_Class = DEVPATH_STR_UsbHub;
            break;
        case USB_CLASS_CDCDATA:
            i_Class = DEVPATH_STR_UsbCDCData;
            break;
        case USB_CLASS_SMART_CARD:
            i_Class = DEVPATH_STR_UsbSmartCard;
            break;
        case USB_CLASS_VIDEO:
            i_Class = DEVPATH_STR_UsbVideo;
            break;
        case USB_CLASS_DIAGNOSTIC:
            i_Class = DEVPATH_STR_UsbDiagnostic;
            break;
        case USB_CLASS_WIRELESS:
            i_Class = DEVPATH_STR_UsbWireless;
            break;
        case USB_CLASS_RESERVE:
            i_SubClass = TRUE;
            switch (i_Node->DeviceSubClass)
            {
                case USB_SUBCLASS_FW_UPDATE:
                    i_Class = DEVPATH_STR_UsbDeviceFirmwareUpdate;
                    break;
                case USB_SUBCLASS_IRDA_BRIDGE:
                    i_Class = DEVPATH_STR_UsbIrdaBridge;
                    break;
                case USB_SUBCLASS_TEST:
                    i_Class = DEVPATH_STR_UsbTestAndMeasurement;
                    break;
            }
            break;
    }

    i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Class) ? i_Class : DEVPATH_STR_UsbClass);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->VendorId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->ProductId, 0, TRUE, TRUE);
    if (!i_Class)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->DeviceClass, 0, TRUE, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->DeviceSubClass, 0, TRUE, TRUE);
    }
    else if (!i_SubClass)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->DeviceSubClass, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->DeviceProtocol, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_USB_CLASS_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_USB_CLASS_DEVICE_PATH * i_Node = (EFI_USB_CLASS_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
    const CHAR8 * i_Class = NULL;
    BOOLEAN i_SubClass = FALSE;

    if (DeviceNode->Length < sizeof(EFI_USB_CLASS_DEVICE_PATH))
        return -1;

    switch (i_Node->DeviceClass)
    {
        case USB_CLASS_AUDIO:
            i_Class = DEVPATH_STR_UsbAudio;
            break;
        case USB_CLASS_CDCCONTROL:
            i_Class = DEVPATH_STR_UsbCDCControl;
            break;
        case USB_CLASS_HID:
            i_Class = DEVPATH_STR_UsbHID;
            break;
        case USB_CLASS_IMAGE:
            i_Class = DEVPATH_STR_UsbImage;
            break;
        case USB_CLASS_PRINTER:
            i_Class = DEVPATH_STR_UsbPrinter;
            break;
        case USB_CLASS_MASS_STORAGE:
            i_Class = DEVPATH_STR_UsbMassStorage;
            break;
        case USB_CLASS_HUB:
            i_Class = DEVPATH_STR_UsbHub;
            break;
        case USB_CLASS_CDCDATA:
            i_Class = DEVPATH_STR_UsbCDCData;
            break;
        case USB_CLASS_SMART_CARD:
            i_Class = DEVPATH_STR_UsbSmartCard;
            break;
        case USB_CLASS_VIDEO:
            i_Class = DEVPATH_STR_UsbVideo;
            break;
        case USB_CLASS_DIAGNOSTIC:
            i_Class = DEVPATH_STR_UsbDiagnostic;
            break;
        case USB_CLASS_WIRELESS:
            i_Class = DEVPATH_STR_UsbWireless;
            break;
        case USB_CLASS_RESERVE:
            i_SubClass = TRUE;
            switch (i_Node->DeviceSubClass)
            {
                case USB_SUBCLASS_FW_UPDATE:
                    i_Class = DEVPATH_STR_UsbDeviceFirmwareUpdate;
                    break;
                case USB_SUBCLASS_IRDA_BRIDGE:
                    i_Class = DEVPATH_STR_UsbIrdaBridge;
                    break;
                case USB_SUBCLASS_TEST:
                    i_Class = DEVPATH_STR_UsbTestAndMeasurement;
                    break;
            }
            break;
    }

    i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Class) ? i_Class : DEVPATH_STR_UsbClass);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->VendorId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->ProductId, 0, TRUE, TRUE);
    if (!i_Class)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->DeviceClass, 0, TRUE, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->DeviceSubClass, 0, TRUE, TRUE);
    }
    else if (!i_SubClass)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->DeviceSubClass, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->DeviceProtocol, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x10 - EFI_DEVICE_PATH_SUBTYPE_USB_WWID
static SINTN EFIAPI DEVPATH_NTT_MSG_USB_WWID_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_USB_WWID_DEVICE_PATH * i_Node = (EFI_USB_WWID_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_USB_WWID_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_UsbWwid);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->VendorId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->ProductId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->InterfaceNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    if (i_Node->Length > sizeof(EFI_USB_WWID_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyWU(i_Out, End, i_Node->SerialNumber, (i_Node->Length - sizeof(EFI_USB_WWID_DEVICE_PATH)) / sizeof(CHAR16));
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_USB_WWID_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_USB_WWID_DEVICE_PATH * i_Node = (EFI_USB_WWID_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_USB_WWID_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_UsbWwid);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->VendorId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->ProductId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->InterfaceNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    if (i_Node->Length > sizeof(EFI_USB_WWID_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyWW(i_Out, End, i_Node->SerialNumber, (i_Node->Length - sizeof(EFI_USB_WWID_DEVICE_PATH)) / sizeof(CHAR16));
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x11 - EFI_DEVICE_PATH_SUBTYPE_DEVICE_LOGICAL_UNIT
static SINTN EFIAPI DEVPATH_NTT_MSG_LOGICAL_UNIT_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_DEVICE_LOGICAL_UNIT_DEVICE_PATH * i_Node = (EFI_DEVICE_LOGICAL_UNIT_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_DEVICE_LOGICAL_UNIT_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Unit);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_LOGICAL_UNIT_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_DEVICE_LOGICAL_UNIT_DEVICE_PATH * i_Node = (EFI_DEVICE_LOGICAL_UNIT_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_DEVICE_LOGICAL_UNIT_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Unit);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x12 - EFI_DEVICE_PATH_SUBTYPE_SATA
static SINTN EFIAPI DEVPATH_NTT_MSG_SATA_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SATA_DEVICE_PATH * i_Node = (EFI_SATA_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_SATA_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_SATA);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->HBAPortNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->PortMultiplierPortNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_SATA_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SATA_DEVICE_PATH * i_Node = (EFI_SATA_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_SATA_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_SATA);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->HBAPortNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->PortMultiplierPortNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x13 - EFI_DEVICE_PATH_SUBTYPE_ISCSI
static SINTN EFIAPI DEVPATH_NTT_MSG_ISCSI_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ISCSI_DEVICE_PATH * i_Node = (EFI_ISCSI_DEVICE_PATH *)DeviceNode;
    const UINT16 i_Opts = i_Node->Options;
    const CHAR8 * i_Text;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_ISCSI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_iSCSI);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Node->Length > sizeof(EFI_ISCSI_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyAA(i_Out, End, i_Node->TargetName, i_Node->Length - sizeof(EFI_ISCSI_DEVICE_PATH));
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->TargetPortalGroupTag, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_BIN_ToHexA(i_Out, End, i_Node->LUN, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Opts & 0x0002) ? DEVPATH_STR_CRC32C : DEVPATH_STR_None);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Opts & 0x0008) ? DEVPATH_STR_CRC32C : DEVPATH_STR_None);
    DEVPATH_CharCpy(i_Out, End, ',');
    if (i_Opts & 0x0800)
        i_Text = DEVPATH_STR_None;
    else if (i_Opts & 0x1000)
        i_Text = DEVPATH_STR_CHAP_UNI;
    else
        i_Text = DEVPATH_STR_CHAP_BI;
    i_Out += DEVPATH_StrCpyAA(i_Out, End, i_Text);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->Protocol == 0) ? DEVPATH_STR_TCP : DEVPATH_STR_reserved);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_ISCSI_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_ISCSI_DEVICE_PATH * i_Node = (EFI_ISCSI_DEVICE_PATH *)DeviceNode;
    const UINT16 i_Opts = i_Node->Options;
    const CHAR8 * i_Text;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_ISCSI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_iSCSI);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Node->Length > sizeof(EFI_ISCSI_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyAW(i_Out, End, i_Node->TargetName, i_Node->Length - sizeof(EFI_ISCSI_DEVICE_PATH));
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->TargetPortalGroupTag, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_BIN_ToHexW(i_Out, End, i_Node->LUN, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Opts & 0x0002) ? DEVPATH_STR_CRC32C : DEVPATH_STR_None);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Opts & 0x0008) ? DEVPATH_STR_CRC32C : DEVPATH_STR_None);
    DEVPATH_CharCpy(i_Out, End, ',');
    if (i_Opts & 0x0800)
        i_Text = DEVPATH_STR_None;
    else if (i_Opts & 0x1000)
        i_Text = DEVPATH_STR_CHAP_UNI;
    else
        i_Text = DEVPATH_STR_CHAP_BI;
    i_Out += DEVPATH_StrCpyAW(i_Out, End, i_Text);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->Protocol == 0) ? DEVPATH_STR_TCP : DEVPATH_STR_reserved);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x14 - EFI_DEVICE_PATH_SUBTYPE_VLAN
static SINTN EFIAPI DEVPATH_NTT_MSG_VLAN_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_VLAN_DEVICE_PATH * i_Node = (EFI_VLAN_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_VLAN_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Vlan);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToDecA(i_Out, End, i_Node->Vlanid);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_VLAN_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_VLAN_DEVICE_PATH * i_Node = (EFI_VLAN_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_VLAN_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Vlan);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToDecW(i_Out, End, i_Node->Vlanid);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x15 - EFI_DEVICE_PATH_SUBTYPE_FIBRECHANNEL_EX
static SINTN EFIAPI DEVPATH_NTT_MSG_FIBRECHANNEL_EX_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_FIBRECHANNEL_EX_DEVICE_PATH * i_Node = (EFI_FIBRECHANNEL_EX_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_FIBRECHANNEL_EX_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_FibreEx);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexA(i_Out, End, i_Node->WWN, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_BIN_ToHexA(i_Out, End, i_Node->LUN, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_FIBRECHANNEL_EX_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_FIBRECHANNEL_EX_DEVICE_PATH * i_Node = (EFI_FIBRECHANNEL_EX_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_FIBRECHANNEL_EX_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_FibreEx);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexW(i_Out, End, i_Node->WWN, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_BIN_ToHexW(i_Out, End, i_Node->LUN, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x16 - EFI_DEVICE_PATH_SUBTYPE_SAS_EX
static SINTN EFIAPI DEVPATH_NTT_MSG_SAS_EX_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SAS_EX_DEVICE_PATH * i_Node = (EFI_SAS_EX_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
    BOOLEAN i_Zeroes = TRUE;

    if (DeviceNode->Length < sizeof(EFI_SAS_EX_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_SasEx);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexA(i_Out, End, i_Node->SasAddress, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_BIN_ToHexA(i_Out, End, i_Node->LUN, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->RelativeTargetPort, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');

    if ((i_Node->DeviceTopology & 0x80) == 0)
    {
        if ((i_Node->DeviceTopology & 0x0F) == 0)
        {
            i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_NoTopology);
        }
        else if ((i_Node->DeviceTopology & 0x0F) <= 2)
        {
            i_Zeroes = FALSE;
            i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->DeviceTopology & 0x10) ? DEVPATH_STR_SATA : DEVPATH_STR_SAS);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->DeviceTopology & 0x20) ? DEVPATH_STR_External : DEVPATH_STR_Internal);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_StrCpyAA(i_Out, End, (i_Node->DeviceTopology & 0x40) ? DEVPATH_STR_Expanded : DEVPATH_STR_Direct);

            const UINT32 i_Val = ((i_Node->DeviceTopology & 0x0F) == 1) ? 0 : (((i_Node->DeviceTopology >> 8) & 0xFF) + 1);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Val, 0, TRUE, TRUE);
        }
    }
    else
    {
      i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->DeviceTopology, 0, TRUE, TRUE);
    }

    if (i_Zeroes)
    {
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
    }

    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_SAS_EX_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SAS_EX_DEVICE_PATH * i_Node = (EFI_SAS_EX_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
    BOOLEAN i_Zeroes = TRUE;

    if (DeviceNode->Length < sizeof(EFI_SAS_EX_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_SasEx);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexW(i_Out, End, i_Node->SasAddress, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_BIN_ToHexW(i_Out, End, i_Node->LUN, 8, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->RelativeTargetPort, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');

    if ((i_Node->DeviceTopology & 0x80) == 0)
    {
        if ((i_Node->DeviceTopology & 0x0F) == 0)
        {
            i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_NoTopology);
        }
        else if ((i_Node->DeviceTopology & 0x0F) <= 2)
        {
            i_Zeroes = FALSE;
            i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->DeviceTopology & 0x10) ? DEVPATH_STR_SATA : DEVPATH_STR_SAS);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->DeviceTopology & 0x20) ? DEVPATH_STR_External : DEVPATH_STR_Internal);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_StrCpyAW(i_Out, End, (i_Node->DeviceTopology & 0x40) ? DEVPATH_STR_Expanded : DEVPATH_STR_Direct);

            const UINT32 i_Val = ((i_Node->DeviceTopology & 0x0F) == 1) ? 0 : (((i_Node->DeviceTopology >> 8) & 0xFF) + 1);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Val, 0, TRUE, TRUE);
        }
    }
    else
    {
      i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->DeviceTopology, 0, TRUE, TRUE);
    }

    if (i_Zeroes)
    {
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
      DEVPATH_CharCpy(i_Out, End, ',');
      DEVPATH_CharCpy(i_Out, End, '0');
    }

    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x17 - EFI_DEVICE_PATH_SUBTYPE_NVM_EXPRESS_NAMESPACE
static SINTN EFIAPI DEVPATH_NTT_MSG_NVME_NAMESPACE_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_NVME_NAMESPACE_DEVICE_PATH * i_Node = (EFI_NVME_NAMESPACE_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_NVME_NAMESPACE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_NVMe);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->NamespaceId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_BIN_ToHexSepRA(i_Out, End, &(i_Node->NamespaceUuid), sizeof(i_Node->NamespaceUuid), '-', TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_NVME_NAMESPACE_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_NVME_NAMESPACE_DEVICE_PATH * i_Node = (EFI_NVME_NAMESPACE_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_NVME_NAMESPACE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_NVMe);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->NamespaceId, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_BIN_ToHexSepRW(i_Out, End, &(i_Node->NamespaceUuid), sizeof(i_Node->NamespaceUuid), '-', TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x18 - EFI_DEVICE_PATH_SUBTYPE_URI
static SINTN EFIAPI DEVPATH_NTT_MSG_URI_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_URI_DEVICE_PATH * i_Node = (EFI_URI_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_URI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Uri);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Node->Length > sizeof(EFI_URI_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyAA(i_Out, End, i_Node->Uri, i_Node->Length - sizeof(EFI_URI_DEVICE_PATH));
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_URI_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_URI_DEVICE_PATH * i_Node = (EFI_URI_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_URI_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Uri);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Node->Length > sizeof(EFI_URI_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyAW(i_Out, End, i_Node->Uri, i_Node->Length - sizeof(EFI_URI_DEVICE_PATH));
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x19 - EFI_DEVICE_PATH_SUBTYPE_UFS
static SINTN EFIAPI DEVPATH_NTT_MSG_UFS_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_UFS_DEVICE_PATH * i_Node = (EFI_UFS_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_UFS_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_UFS);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->PUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_UFS_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_UFS_DEVICE_PATH * i_Node = (EFI_UFS_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_UFS_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_UFS);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->PUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->LUN, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x1A - EFI_DEVICE_PATH_SUBTYPE_SD
static SINTN EFIAPI DEVPATH_NTT_MSG_SD_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SD_DEVICE_PATH * i_Node = (EFI_SD_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_SD_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_SD);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->SlotNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_SD_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_SD_DEVICE_PATH * i_Node = (EFI_SD_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_SD_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_SD);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->SlotNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x1B - EFI_DEVICE_PATH_SUBTYPE_BLUETOOTH
static SINTN EFIAPI DEVPATH_NTT_MSG_BLUETOOTH_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_BLUETOOTH_DEVICE_PATH * i_Node = (EFI_BLUETOOTH_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
   
    if (DeviceNode->Length < sizeof(EFI_BLUETOOTH_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Bluetooth);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexA(i_Out, End, i_Node->DeviceAddress, 6, FALSE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_BLUETOOTH_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_BLUETOOTH_DEVICE_PATH * i_Node = (EFI_BLUETOOTH_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
   
    if (DeviceNode->Length < sizeof(EFI_BLUETOOTH_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Bluetooth);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexW(i_Out, End, i_Node->DeviceAddress, 6, FALSE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x1C - EFI_DEVICE_PATH_SUBTYPE_WIRELESS
static SINTN EFIAPI DEVPATH_NTT_MSG_WIRELESS_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_WIRELESS_DEVICE_PATH * i_Node = (EFI_WIRELESS_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
   
    if (DeviceNode->Length < sizeof(EFI_WIRELESS_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_WiFi);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_StrNCpyAA(i_Out, End, i_Node->SSID, 32);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_WIRELESS_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_WIRELESS_DEVICE_PATH * i_Node = (EFI_WIRELESS_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
   
    if (DeviceNode->Length < sizeof(EFI_WIRELESS_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_WiFi);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_StrNCpyAW(i_Out, End, i_Node->SSID, 32);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x1D - EFI_DEVICE_PATH_SUBTYPE_EMMC
static SINTN EFIAPI DEVPATH_NTT_MSG_EMMC_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_EMMC_DEVICE_PATH * i_Node = (EFI_EMMC_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_EMMC_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_eMMC);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->SlotNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_EMMC_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_EMMC_DEVICE_PATH * i_Node = (EFI_EMMC_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_EMMC_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_eMMC);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->SlotNumber, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x1E - EFI_DEVICE_PATH_SUBTYPE_BLUETOOTH_LE
static SINTN EFIAPI DEVPATH_NTT_MSG_BLUETOOTH_LE_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_BLUETOOTH_LE_DEVICE_PATH * i_Node = (EFI_BLUETOOTH_LE_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
   
    if (DeviceNode->Length < sizeof(EFI_BLUETOOTH_LE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_BluetoothLE);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexA(i_Out, End, i_Node->DeviceAddress, 6, FALSE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->AddressType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_BLUETOOTH_LE_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_BLUETOOTH_LE_DEVICE_PATH * i_Node = (EFI_BLUETOOTH_LE_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
   
    if (DeviceNode->Length < sizeof(EFI_BLUETOOTH_LE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_BluetoothLE);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_BIN_ToHexW(i_Out, End, i_Node->DeviceAddress, 6, FALSE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->AddressType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x1F - EFI_DEVICE_PATH_SUBTYPE_DNS
static SINTN EFIAPI DEVPATH_NTT_MSG_DNS_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_DNS_DEVICE_PATH * i_Node = (EFI_DNS_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;
    const UINTN i_NSCount = (i_Node->Length > sizeof(EFI_DNS_DEVICE_PATH)) ? ((i_Node->Length - sizeof(EFI_DNS_DEVICE_PATH)) / sizeof(EFI_IP_ADDRESS)) : 0;

    if (DeviceNode->Length < sizeof(EFI_DNS_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Dns);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Node->IsIPv6)
    {
        for (UINTN i_Pos = 0; i_Pos < i_NSCount; i_Pos++)
        {
            if (i_Pos)
                DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv6A(i_Out, End, &(i_Node->DNSServerAddress[i_Pos].v6), TRUE);
        }
    }
    else
    {
        for (UINTN i_Pos = 0; i_Pos < i_NSCount; i_Pos++)
        {
            if (i_Pos)
                DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv4A(i_Out, End, &(i_Node->DNSServerAddress[i_Pos].v4));
        }
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MSG_DNS_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_DNS_DEVICE_PATH * i_Node = (EFI_DNS_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;
    const UINTN i_NSCount = (i_Node->Length > sizeof(EFI_DNS_DEVICE_PATH)) ? ((i_Node->Length - sizeof(EFI_DNS_DEVICE_PATH)) / sizeof(EFI_IP_ADDRESS)) : 0;

    if (DeviceNode->Length < sizeof(EFI_DNS_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Dns);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Node->IsIPv6)
    {
        for (UINTN i_Pos = 0; i_Pos < i_NSCount; i_Pos++)
        {
            if (i_Pos)
                DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv6W(i_Out, End, &(i_Node->DNSServerAddress[i_Pos].v6), TRUE);
        }
    }
    else
    {
        for (UINTN i_Pos = 0; i_Pos < i_NSCount; i_Pos++)
        {
            if (i_Pos)
                DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_IPv4W(i_Out, End, &(i_Node->DNSServerAddress[i_Pos].v4));
        }
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

//------------------------------------------------------------------------------
// 0x04 - EFI_MEDIA_DEVICE_PATH_TYPE
//------------------------------------------------------------------------------

// 0x01 - EFI_DEVICE_PATH_SUBTYPE_HARD_DRIVE
static SINTN EFIAPI DEVPATH_NTT_MEDIA_HARD_DRIVE_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_HARDDRIVE_DEVICE_PATH * i_Node = (EFI_HARDDRIVE_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_HARDDRIVE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_HD);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToDecA(i_Out, End, i_Node->PartitionNumber);
    DEVPATH_CharCpy(i_Out, End, ',');

    switch (i_Node->SignatureType)
    {
        case SIGNATURE_TYPE_MBR:
            i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_MBR);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexA(i_Out, End, *((UINT32 *)(i_Node->Signature)), 8, TRUE, TRUE);
            break;
        case SIGNATURE_TYPE_GUID:
            i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_GPT);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_GuidA(i_Out, End, (const EFI_GUID *)(i_Node->Signature), TRUE);
            break;
        default:
            i_Out += DEVPATH_U32_ToDecA(i_Out, End, i_Node->SignatureType);
            DEVPATH_CharCpy(i_Out, End, ',');
            DEVPATH_CharCpy(i_Out, End, '0');
            break;
    }

    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->PartitionStart, 0, TRUE, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->PartitionSize, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MEDIA_HARD_DRIVE_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_HARDDRIVE_DEVICE_PATH * i_Node = (EFI_HARDDRIVE_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_HARDDRIVE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_HD);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToDecW(i_Out, End, i_Node->PartitionNumber);
    DEVPATH_CharCpy(i_Out, End, ',');

    switch (i_Node->SignatureType)
    {
        case SIGNATURE_TYPE_MBR:
            i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_MBR);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_U32_ToHexW(i_Out, End, *((UINT32 *)(i_Node->Signature)), 8, TRUE, TRUE);
            break;
        case SIGNATURE_TYPE_GUID:
            i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_GPT);
            DEVPATH_CharCpy(i_Out, End, ',');
            i_Out += DEVPATH_GuidW(i_Out, End, (const EFI_GUID *)(i_Node->Signature), TRUE);
            break;
        default:
            i_Out += DEVPATH_U32_ToDecW(i_Out, End, i_Node->SignatureType);
            DEVPATH_CharCpy(i_Out, End, ',');
            DEVPATH_CharCpy(i_Out, End, '0');
            break;
    }

    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->PartitionStart, 0, TRUE, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->PartitionSize, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x02 - EFI_DEVICE_PATH_SUBTYPE_CDROM
static SINTN EFIAPI DEVPATH_NTT_MEDIA_CDROM_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_CDROM_DEVICE_PATH * i_Node = (EFI_CDROM_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_CDROM_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_CDROM);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->BootEntry, 0, TRUE, TRUE);
    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->PartitionStart, 0, TRUE, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->PartitionSize, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MEDIA_CDROM_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_CDROM_DEVICE_PATH * i_Node = (EFI_CDROM_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_CDROM_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_CDROM);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->BootEntry, 0, TRUE, TRUE);
    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->PartitionStart, 0, TRUE, TRUE);
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->PartitionSize, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x03 - EFI_DEVICE_PATH_SUBTYPE_VENDOR_DEFINED
static SINTN EFIAPI DEVPATH_NTT_MEDIA_VENDOR_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    return DEVPATH_NTT_ALL_VENDOR_U(Out, End, DeviceNode, DEVPATH_STR_Media, DisplayOnly, AllowShortcuts);
}

static SINTN EFIAPI DEVPATH_NTT_MEDIA_VENDOR_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    return DEVPATH_NTT_ALL_VENDOR_W(Out, End, DeviceNode, DEVPATH_STR_Media, DisplayOnly, AllowShortcuts);
}

// 0x04 - EFI_DEVICE_PATH_SUBTYPE_FILE_PATH
static SINTN EFIAPI DEVPATH_NTT_MEDIA_FILE_PATH_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_FILEPATH_DEVICE_PATH * i_Node = (EFI_FILEPATH_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_FILEPATH_DEVICE_PATH))
        return -1;

    if (i_Node->Length > sizeof(EFI_FILEPATH_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyWU(i_Out, End, i_Node->PathName, (i_Node->Length - sizeof(EFI_FILEPATH_DEVICE_PATH)) / sizeof(UINT16));

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MEDIA_FILE_PATH_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_FILEPATH_DEVICE_PATH * i_Node = (EFI_FILEPATH_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_FILEPATH_DEVICE_PATH))
        return -1;

    if (i_Node->Length > sizeof(EFI_FILEPATH_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyWW(i_Out, End, i_Node->PathName, (i_Node->Length - sizeof(EFI_FILEPATH_DEVICE_PATH)) / sizeof(UINT16));

    return i_Out - Out;
}

// 0x05 - EFI_DEVICE_PATH_SUBTYPE_MEDIA_PROTOCOL
static SINTN EFIAPI DEVPATH_NTT_MEDIA_MEDIA_PROTOCOL_FILE_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_MEDIA_PROTOCOL_DEVICE_PATH * i_Node = (EFI_MEDIA_PROTOCOL_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_MEDIA_PROTOCOL_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Media);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_GuidA(i_Out, End, &(i_Node->ProtocolGUID), TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MEDIA_MEDIA_PROTOCOL_FILE_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_MEDIA_PROTOCOL_DEVICE_PATH * i_Node = (EFI_MEDIA_PROTOCOL_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_MEDIA_PROTOCOL_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Media);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_GuidW(i_Out, End, &(i_Node->ProtocolGUID), TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x06 - EFI_DEVICE_PATH_SUBTYPE_PIWG_FW_FILE
static SINTN EFIAPI DEVPATH_NTT_MEDIA_PIWG_FW_FILE_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_PIWG_FW_FILE_DEVICE_PATH * i_Node = (EFI_PIWG_FW_FILE_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_PIWG_FW_FILE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_FvFile);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_GuidA(i_Out, End, &(i_Node->Name), TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MEDIA_PIWG_FW_FILE_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_PIWG_FW_FILE_DEVICE_PATH * i_Node = (EFI_PIWG_FW_FILE_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_PIWG_FW_FILE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_FvFile);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_GuidW(i_Out, End, &(i_Node->Name), TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x07 - EFI_DEVICE_PATH_SUBTYPE_PIWG_FW_VOLUME
static SINTN EFIAPI DEVPATH_NTT_MEDIA_PIWG_FW_VOLUME_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_PIWG_FW_VOLUME_DEVICE_PATH * i_Node = (EFI_PIWG_FW_VOLUME_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_PIWG_FW_VOLUME_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Fv);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_GuidA(i_Out, End, &(i_Node->Name), TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MEDIA_PIWG_FW_VOLUME_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_PIWG_FW_VOLUME_DEVICE_PATH * i_Node = (EFI_PIWG_FW_VOLUME_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_PIWG_FW_VOLUME_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Fv);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_GuidW(i_Out, End, &(i_Node->Name), TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x08 - EFI_DEVICE_PATH_SUBTYPE_RELATIVE_OFFSET_RANGE
static SINTN EFIAPI DEVPATH_NTT_MEDIA_RELATIVE_OFFSET_RANGE_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_RELATIVE_OFFSET_RANGE_DEVICE_PATH * i_Node = (EFI_RELATIVE_OFFSET_RANGE_DEVICE_PATH *)DeviceNode;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_RELATIVE_OFFSET_RANGE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_Offset);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->StartingOffset, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->EndingOffset, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MEDIA_RELATIVE_OFFSET_RANGE_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_RELATIVE_OFFSET_RANGE_DEVICE_PATH * i_Node = (EFI_RELATIVE_OFFSET_RANGE_DEVICE_PATH *)DeviceNode;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_RELATIVE_OFFSET_RANGE_DEVICE_PATH))
        return -1;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_Offset);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->StartingOffset, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->EndingOffset, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

// 0x09 - EFI_DEVICE_PATH_SUBTYPE_RAM_DISK
static SINTN EFIAPI DEVPATH_NTT_MEDIA_RAM_DISK_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_RAM_DISK_DEVICE_PATH * i_Node = (EFI_RAM_DISK_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_DiskType = DEVPATH_STR_RamDisk;
    BOOLEAN i_Known = TRUE;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_RAM_DISK_DEVICE_PATH))
        return -1;

    if (_F_IsEqualGUID(&(i_Node->DiskTypeGUID), &(gEfiVirtualDiskGuid)))
        i_DiskType = DEVPATH_STR_VirtualDisk;
    else if (_F_IsEqualGUID(&(i_Node->DiskTypeGUID), &(gEfiVirtualCdGuid)))
        i_DiskType = DEVPATH_STR_VirtualCD;
    else if (_F_IsEqualGUID(&(i_Node->DiskTypeGUID), &(gEfiPersistentVirtualDiskGuid)))
        i_DiskType = DEVPATH_STR_PersistentVirtualDisk;
    else if (_F_IsEqualGUID(&(i_Node->DiskTypeGUID), &(gEfiPersistentVirtualCdGuid)))
        i_DiskType = DEVPATH_STR_PersistentVirtualCD;
    else
        i_Known = FALSE;

    i_Out += DEVPATH_StrCpyAA(i_Out, End, i_DiskType);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->StartingAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexA(i_Out, End, i_Node->EndingAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToDecA(i_Out, End, i_Node->DiskInstance);
    if (!i_Known)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_GuidA(i_Out, End, &(i_Node->DiskTypeGUID), TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_MEDIA_RAM_DISK_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_RAM_DISK_DEVICE_PATH * i_Node = (EFI_RAM_DISK_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_DiskType = DEVPATH_STR_RamDisk;
    BOOLEAN i_Known = TRUE;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_RAM_DISK_DEVICE_PATH))
        return -1;

    if (_F_IsEqualGUID(&(i_Node->DiskTypeGUID), &(gEfiVirtualDiskGuid)))
        i_DiskType = DEVPATH_STR_VirtualDisk;
    else if (_F_IsEqualGUID(&(i_Node->DiskTypeGUID), &(gEfiVirtualCdGuid)))
        i_DiskType = DEVPATH_STR_VirtualCD;
    else if (_F_IsEqualGUID(&(i_Node->DiskTypeGUID), &(gEfiPersistentVirtualDiskGuid)))
        i_DiskType = DEVPATH_STR_PersistentVirtualDisk;
    else if (_F_IsEqualGUID(&(i_Node->DiskTypeGUID), &(gEfiPersistentVirtualCdGuid)))
        i_DiskType = DEVPATH_STR_PersistentVirtualCD;
    else
        i_Known = FALSE;

    i_Out += DEVPATH_StrCpyAW(i_Out, End, i_DiskType);
    DEVPATH_CharCpy(i_Out, End, '(');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->StartingAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U64_ToHexW(i_Out, End, i_Node->EndingAddress, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    i_Out += DEVPATH_U32_ToDecW(i_Out, End, i_Node->DiskInstance);
    if (!i_Known)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_GuidW(i_Out, End, &(i_Node->DiskTypeGUID), TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

//------------------------------------------------------------------------------
// 0x05 - EFI_BBS_DEVICE_PATH_TYPE
//------------------------------------------------------------------------------

// 0x01 - EFI_DEVICE_PATH_SUBTYPE_BBS
static SINTN EFIAPI DEVPATH_NTT_BBS_BBS_U(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_BBS_DEVICE_PATH * i_Node = (EFI_BBS_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_Type;
    CHAR8 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_BBS_DEVICE_PATH))
        return -1;

    switch (i_Node->DeviceType)
    {
        case BBS_TYPE_FLOPPY:
            i_Type = DEVPATH_STR_Floppy;
            break;
        case BBS_TYPE_HARDDRIVE:
            i_Type = DEVPATH_STR_HD;
            break;
        case BBS_TYPE_CDROM:
            i_Type = DEVPATH_STR_CDROM;
            break;
        case BBS_TYPE_PCMCIA:
            i_Type = DEVPATH_STR_PCMCIA;
            break;
        case BBS_TYPE_USB:
            i_Type = DEVPATH_STR_USB;
            break;
        case BBS_TYPE_EMBEDDED_NETWORK:
            i_Type = DEVPATH_STR_Network;
            break;
//        case BBS_TYPE_BEV_DEVICE:
        default:
            i_Type = NULL;
            break;
    }

    i_Out += DEVPATH_StrCpyAA(i_Out, End, DEVPATH_STR_BBS);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Type)
        i_Out += DEVPATH_StrCpyAA(i_Out, End, i_Type);
    else
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->DeviceType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    if (i_Node->Length > sizeof(EFI_BBS_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyAA(i_Out, End, i_Node->DescriptionString, i_Node->Length - sizeof(EFI_BBS_DEVICE_PATH));
    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexA(i_Out, End, i_Node->StatusFlag, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_BBS_BBS_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    EFI_BBS_DEVICE_PATH * i_Node = (EFI_BBS_DEVICE_PATH *)DeviceNode;
    const CHAR8 * i_Type;
    CHAR16 * i_Out = Out;

    if (DeviceNode->Length < sizeof(EFI_BBS_DEVICE_PATH))
        return -1;

    switch (i_Node->DeviceType)
    {
        case BBS_TYPE_FLOPPY:
            i_Type = DEVPATH_STR_Floppy;
            break;
        case BBS_TYPE_HARDDRIVE:
            i_Type = DEVPATH_STR_HD;
            break;
        case BBS_TYPE_CDROM:
            i_Type = DEVPATH_STR_CDROM;
            break;
        case BBS_TYPE_PCMCIA:
            i_Type = DEVPATH_STR_PCMCIA;
            break;
        case BBS_TYPE_USB:
            i_Type = DEVPATH_STR_USB;
            break;
        case BBS_TYPE_EMBEDDED_NETWORK:
            i_Type = DEVPATH_STR_Network;
            break;
//        case BBS_TYPE_BEV_DEVICE:
        default:
            i_Type = NULL;
            break;
    }

    i_Out += DEVPATH_StrCpyAW(i_Out, End, DEVPATH_STR_BBS);
    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Type)
        i_Out += DEVPATH_StrCpyAW(i_Out, End, i_Type);
    else
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->DeviceType, 0, TRUE, TRUE);
    DEVPATH_CharCpy(i_Out, End, ',');
    if (i_Node->Length > sizeof(EFI_BBS_DEVICE_PATH))
        i_Out += DEVPATH_StrNCpyAW(i_Out, End, i_Node->DescriptionString, i_Node->Length - sizeof(EFI_BBS_DEVICE_PATH));
    if (!DisplayOnly)
    {
        DEVPATH_CharCpy(i_Out, End, ',');
        i_Out += DEVPATH_U32_ToHexW(i_Out, End, i_Node->StatusFlag, 0, TRUE, TRUE);
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

//------------------------------------------------------------------------------
// Unknown
//------------------------------------------------------------------------------

static SINTN EFIAPI DEVPATH_NTT_Unknown_A(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    BOOLEAN i_Type = FALSE;
    const CHAR8 * i_Name;
    CHAR8 * i_Out = Out;

    switch (DeviceNode->Type)
    {
        case EFI_HW_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_HardwarePath;
            break;
        case EFI_ACPI_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_AcpiPath;
            break;
        case EFI_MSG_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_Msg;
            break;
        case EFI_MEDIA_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_MediaPath;
            break;
        case EFI_BBS_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_BbsPath;
            break;
        default:
            i_Name = DEVPATH_STR_Path;
            i_Type = TRUE;
            break;
    }

    i_Out += DEVPATH_StrCpyAA(i_Out, End, i_Name);

    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Type)
    {
        i_Out += DEVPATH_U32_ToDecA(i_Out, End, DeviceNode->Type);
        DEVPATH_CharCpy(i_Out, End, ',');
    }
    i_Out += DEVPATH_U32_ToDecA(i_Out, End, DeviceNode->SubType);
    if (DeviceNode->Length > 4)
    {
        BYTE * i_Cur = ((BYTE *)DeviceNode) + 4;
        BYTE * i_End = ((BYTE *)DeviceNode) + DeviceNode->Length;

        while (i_Cur < i_End)
        {
            DEVPATH_CharCpy(i_Out, End, ',');
            DEVPATH_CharCpy(i_Out, End, '0');
            DEVPATH_CharCpy(i_Out, End, 'x');
            if (i_Out + 1 < End)
            {
                i_Out[0] = _I_HEX_EncUpper[*i_Cur >>  4];
                i_Out[1] = _I_HEX_EncUpper[*i_Cur & 0xF];
            }
            else if (i_Out < End)
                i_Out[0] = _I_HEX_EncUpper[*i_Cur >>  4];
            i_Cur++;
            i_Out += 2;
        }
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

static SINTN EFIAPI DEVPATH_NTT_Unknown_W(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    BOOLEAN i_Type = FALSE;
    const CHAR8 * i_Name;
    CHAR16 * i_Out = Out;

    switch (DeviceNode->Type)
    {
        case EFI_HW_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_HardwarePath;
            break;
        case EFI_ACPI_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_AcpiPath;
            break;
        case EFI_MSG_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_Msg;
            break;
        case EFI_MEDIA_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_MediaPath;
            break;
        case EFI_BBS_DEVICE_PATH_TYPE:
            i_Name = DEVPATH_STR_BbsPath;
            break;
        default:
            i_Name = DEVPATH_STR_Path;
            i_Type = TRUE;
            break;
    }

    i_Out += DEVPATH_StrCpyAW(i_Out, End, i_Name);

    DEVPATH_CharCpy(i_Out, End, '(');
    if (i_Type)
    {
        i_Out += DEVPATH_U32_ToDecW(i_Out, End, DeviceNode->Type);
        DEVPATH_CharCpy(i_Out, End, ',');
    }
    i_Out += DEVPATH_U32_ToDecW(i_Out, End, DeviceNode->SubType);
    if (DeviceNode->Length > 4)
    {
        BYTE * i_Cur = ((BYTE *)DeviceNode) + 4;
        BYTE * i_End = ((BYTE *)DeviceNode) + DeviceNode->Length;

        while (i_Cur < i_End)
        {
            DEVPATH_CharCpy(i_Out, End, ',');
            DEVPATH_CharCpy(i_Out, End, '0');
            DEVPATH_CharCpy(i_Out, End, 'x');
            if (i_Out + 1 < End)
            {
                i_Out[0] = _I_HEX_EncUpper[*i_Cur >>  4];
                i_Out[1] = _I_HEX_EncUpper[*i_Cur & 0xF];
            }
            else if (i_Out < End)
                i_Out[0] = _I_HEX_EncUpper[*i_Cur >>  4];
            i_Cur++;
            i_Out += 2;
        }
    }
    DEVPATH_CharCpy(i_Out, End, ')');

    return i_Out - Out;
}

//------------------------------------------------------------------------------

_T_DEVPATH_NTTMapA DEVPATH_NTTMapU[] = {
    { 0x0101, DEVPATH_NTT_HW_PCI_U },
    { 0x0102, DEVPATH_NTT_HW_PCCARD_U },
    { 0x0103, DEVPATH_NTT_HW_MEMMAP_U },
    { 0x0104, DEVPATH_NTT_HW_VENDOR_U },
    { 0x0105, DEVPATH_NTT_HW_CONTROLLER_U },
    { 0x0106, DEVPATH_NTT_HW_BMC_U },
    { 0x0201, DEVPATH_NTT_ACPI_ACPI_U },
    { 0x0202, DEVPATH_NTT_ACPI_ACPI_EX_U },
    { 0x0203, DEVPATH_NTT_ACPI_ADR_U },
    { 0x0301, DEVPATH_NTT_MSG_ATAPI_U },
    { 0x0302, DEVPATH_NTT_MSG_SCSI_U },
    { 0x0303, DEVPATH_NTT_MSG_FIBRECHANNEL_U },
    { 0x0304, DEVPATH_NTT_MSG_1394_U },
    { 0x0305, DEVPATH_NTT_MSG_USB_U },
    { 0x0306, DEVPATH_NTT_MSG_I2O_U },
    { 0x0309, DEVPATH_NTT_MSG_INFINIBAND_U },
    { 0x030A, DEVPATH_NTT_MSG_VENDOR_U },
    { 0x030B, DEVPATH_NTT_MSG_MAC_ADDRESS_U },
    { 0x030C, DEVPATH_NTT_MSG_IPV4_U },
    { 0x030D, DEVPATH_NTT_MSG_IPV6_U },
    { 0x030E, DEVPATH_NTT_MSG_UART_U },
    { 0x030F, DEVPATH_NTT_MSG_USB_CLASS_U },
    { 0x0310, DEVPATH_NTT_MSG_USB_WWID_U },
    { 0x0311, DEVPATH_NTT_MSG_LOGICAL_UNIT_U },
    { 0x0312, DEVPATH_NTT_MSG_SATA_U },
    { 0x0313, DEVPATH_NTT_MSG_ISCSI_U },
    { 0x0314, DEVPATH_NTT_MSG_VLAN_U },
    { 0x0315, DEVPATH_NTT_MSG_FIBRECHANNEL_EX_U },
    { 0x0316, DEVPATH_NTT_MSG_SAS_EX_U },
    { 0x0317, DEVPATH_NTT_MSG_NVME_NAMESPACE_U },
    { 0x0318, DEVPATH_NTT_MSG_URI_U },
    { 0x0319, DEVPATH_NTT_MSG_UFS_U },
    { 0x031A, DEVPATH_NTT_MSG_SD_U },
    { 0x031B, DEVPATH_NTT_MSG_BLUETOOTH_U },
    { 0x031C, DEVPATH_NTT_MSG_WIRELESS_U },
    { 0x031D, DEVPATH_NTT_MSG_EMMC_U },
    { 0x031E, DEVPATH_NTT_MSG_BLUETOOTH_LE_U },
    { 0x031F, DEVPATH_NTT_MSG_DNS_U },
    { 0x0401, DEVPATH_NTT_MEDIA_HARD_DRIVE_U },
    { 0x0402, DEVPATH_NTT_MEDIA_CDROM_U },
    { 0x0403, DEVPATH_NTT_MEDIA_VENDOR_U },
    { 0x0404, DEVPATH_NTT_MEDIA_FILE_PATH_U },
    { 0x0405, DEVPATH_NTT_MEDIA_MEDIA_PROTOCOL_FILE_U },
    { 0x0406, DEVPATH_NTT_MEDIA_PIWG_FW_FILE_U },
    { 0x0407, DEVPATH_NTT_MEDIA_PIWG_FW_VOLUME_U },
    { 0x0408, DEVPATH_NTT_MEDIA_RELATIVE_OFFSET_RANGE_U },
    { 0x0409, DEVPATH_NTT_MEDIA_RAM_DISK_U },
    { 0x0501, DEVPATH_NTT_BBS_BBS_U }
};

_T_DEVPATH_NTTMapW DEVPATH_NTTMapW[] = {
    { 0x0101, DEVPATH_NTT_HW_PCI_W },
    { 0x0102, DEVPATH_NTT_HW_PCCARD_W },
    { 0x0103, DEVPATH_NTT_HW_MEMMAP_W },
    { 0x0104, DEVPATH_NTT_HW_VENDOR_W },
    { 0x0105, DEVPATH_NTT_HW_CONTROLLER_W },
    { 0x0106, DEVPATH_NTT_HW_BMC_W },
    { 0x0201, DEVPATH_NTT_ACPI_ACPI_W },
    { 0x0202, DEVPATH_NTT_ACPI_ACPI_EX_W },
    { 0x0203, DEVPATH_NTT_ACPI_ADR_W },
    { 0x0301, DEVPATH_NTT_MSG_ATAPI_W },
    { 0x0302, DEVPATH_NTT_MSG_SCSI_W },
    { 0x0303, DEVPATH_NTT_MSG_FIBRECHANNEL_W },
    { 0x0304, DEVPATH_NTT_MSG_1394_W },
    { 0x0305, DEVPATH_NTT_MSG_USB_W },
    { 0x0306, DEVPATH_NTT_MSG_I2O_W },
    { 0x0309, DEVPATH_NTT_MSG_INFINIBAND_W },
    { 0x030A, DEVPATH_NTT_MSG_VENDOR_W },
    { 0x030B, DEVPATH_NTT_MSG_MAC_ADDRESS_W },
    { 0x030C, DEVPATH_NTT_MSG_IPV4_W },
    { 0x030D, DEVPATH_NTT_MSG_IPV6_W },
    { 0x030E, DEVPATH_NTT_MSG_UART_W },
    { 0x030F, DEVPATH_NTT_MSG_USB_CLASS_W },
    { 0x0310, DEVPATH_NTT_MSG_USB_WWID_W },
    { 0x0311, DEVPATH_NTT_MSG_LOGICAL_UNIT_W },
    { 0x0312, DEVPATH_NTT_MSG_SATA_W },
    { 0x0313, DEVPATH_NTT_MSG_ISCSI_W },
    { 0x0314, DEVPATH_NTT_MSG_VLAN_W },
    { 0x0315, DEVPATH_NTT_MSG_FIBRECHANNEL_EX_W },
    { 0x0316, DEVPATH_NTT_MSG_SAS_EX_W },
    { 0x0317, DEVPATH_NTT_MSG_NVME_NAMESPACE_W },
    { 0x0318, DEVPATH_NTT_MSG_URI_W },
    { 0x0319, DEVPATH_NTT_MSG_UFS_W },
    { 0x031A, DEVPATH_NTT_MSG_SD_W },
    { 0x031B, DEVPATH_NTT_MSG_BLUETOOTH_W },
    { 0x031C, DEVPATH_NTT_MSG_WIRELESS_W },
    { 0x031D, DEVPATH_NTT_MSG_EMMC_W },
    { 0x031E, DEVPATH_NTT_MSG_BLUETOOTH_LE_W },
    { 0x031F, DEVPATH_NTT_MSG_DNS_W },
    { 0x0401, DEVPATH_NTT_MEDIA_HARD_DRIVE_W },
    { 0x0402, DEVPATH_NTT_MEDIA_CDROM_W },
    { 0x0403, DEVPATH_NTT_MEDIA_VENDOR_W },
    { 0x0404, DEVPATH_NTT_MEDIA_FILE_PATH_W },
    { 0x0405, DEVPATH_NTT_MEDIA_MEDIA_PROTOCOL_FILE_W },
    { 0x0406, DEVPATH_NTT_MEDIA_PIWG_FW_FILE_W },
    { 0x0407, DEVPATH_NTT_MEDIA_PIWG_FW_VOLUME_W },
    { 0x0408, DEVPATH_NTT_MEDIA_RELATIVE_OFFSET_RANGE_W },
    { 0x0409, DEVPATH_NTT_MEDIA_RAM_DISK_W },
    { 0x0501, DEVPATH_NTT_BBS_BBS_W }
};

//------------------------------------------------------------------------------

SINTN EFIAPI _F_DEVPATH_EncNodeU(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    const UINT16 i_TST = (((UINT16)DeviceNode->Type) << 8) | DeviceNode->SubType;
    const UINTN i_Sz = sizeof(_T_DEVPATH_NTTMapW);
    UINTN i_Begin = 0;
    UINTN i_End = (sizeof(DEVPATH_NTTMapU) / i_Sz) - 1;

    for (;;)
    {
        const UINTN i_Off = (i_End - i_Begin) / 2;
        const UINTN i_Pos = i_Begin + i_Off;
        const UINT16 i_CurTST = DEVPATH_NTTMapU[i_Pos].s_TST;

        if (i_CurTST == i_TST)
        {
            const SINTN i_Ret = DEVPATH_NTTMapU[i_Pos].s_Fn(Out, End, DeviceNode, DisplayOnly, AllowShortcuts);
            if (i_Ret >= 0)
                return i_Ret;
            break;
        }
        else if (i_CurTST < i_TST)
            i_Begin = i_Pos + 1;
        else if (i_Pos > 0)
            i_End = i_Pos - 1;
        else
            break;

        if (i_Begin > i_End)
            break;
    }

    return DEVPATH_NTT_Unknown_A(Out, End, DeviceNode, DisplayOnly, AllowShortcuts);
}

SINTN EFIAPI _F_DEVPATH_EncNodeW(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    const UINT16 i_TST = (((UINT16)DeviceNode->Type) << 8) | DeviceNode->SubType;
    const UINTN i_Sz = sizeof(_T_DEVPATH_NTTMapW);
    UINTN i_Begin = 0;
    UINTN i_End = (sizeof(DEVPATH_NTTMapW) / i_Sz) - 1;

    for (;;)
    {
        const UINTN i_Off = (i_End - i_Begin) / 2;
        const UINTN i_Pos = i_Begin + i_Off;
        const UINT16 i_CurTST = DEVPATH_NTTMapW[i_Pos].s_TST;

        if (i_CurTST == i_TST)
        {
            const SINTN i_Ret = DEVPATH_NTTMapW[i_Pos].s_Fn(Out, End, DeviceNode, DisplayOnly, AllowShortcuts);
            if (i_Ret >= 0)
                return i_Ret;
            break;
        }
        else if (i_CurTST < i_TST)
            i_Begin = i_Pos + 1;
        else if (i_Pos > 0)
            i_End = i_Pos - 1;
        else
            break;

        if (i_Begin > i_End)
            break;
    }

    return DEVPATH_NTT_Unknown_W(Out, End, DeviceNode, DisplayOnly, AllowShortcuts);
}

//------------------------------------------------------------------------------
