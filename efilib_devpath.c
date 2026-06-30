//------------------------------------------------------------------------------
// @file
// EFILIB - Device Path Utilities
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_devpath.h"
#include "efilib_devpath_enc.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
#include <efilib_mem.h>
//------------------------------------------------------------------------------
#include <protocol/efi_loaded_image_device_path.h>
//------------------------------------------------------------------------------

typedef UINTN (EFIAPI *_T_DEVPATH_NodeToTextW)(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);

typedef struct _S_DEVPATH_NTTMapW {
    UINT16                   s_TST;
    _T_DEVPATH_NodeToTextW   s_Fn;
} _T_DEVPATH_NTTMapW;

//------------------------------------------------------------------------------

const EFI_GUID gEFI_DEVICE_PATH_PROTOCOL_GUID              = EFI_DEVICE_PATH_PROTOCOL_GUID;
const EFI_GUID gEFI_LOADED_IMAGE_DEVICE_PATH_PROTOCOL_GUID = EFI_LOADED_IMAGE_DEVICE_PATH_PROTOCOL_GUID;

EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL *gDPFTP           = NULL;

//------------------------------------------------------------------------------

const EFI_DEVICE_PATH_PROTOCOL      _I_DEVPATH_EndAll  = { EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE, EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE, 4 };
const EFI_DEVICE_PATH_PROTOCOL      _I_DEVPATH_EndInst = { EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE, EFI_END_INSTANCE_DEVICE_PATH_SUBTYPE, 4 };

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_DEVPATH_Init()
{
    const EFI_GUID i_DPFTP_GUID = EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL_GUID;
    EFI_STATUS i_Ret;

    i_Ret = gBS->LocateProtocol((EFI_GUID *)(&i_DPFTP_GUID), NULL, (VOID **)&gDPFTP);
    if (i_Ret != EFI_SUCCESS)
        return i_Ret;

    return i_Ret;
}

//------------------------------------------------------------------------------

BOOLEAN EFIAPI _F_DEVPATH_IsValid(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, UINTN MaxSize)
{
    if (DevicePath == NULL)
        return FALSE;

    const UINTN i_MaxSize = (MaxSize) ? MaxSize : _D_DEVPATH_LEN_MAX;
    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return 0;
        i_TLen += i_Node->Length;
        if (i_TLen > i_MaxSize)
            return 0;
        i_Ptr += i_Node->Length;

        if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;
    }

    return TRUE;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_DEVPATH_Size(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    if (DevicePath == NULL)
        return 0;

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return 0;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return 0;
        i_Ptr += i_Node->Length;

        if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;
    }

    return i_TLen;
}

UINTN EFIAPI _F_DEVPATH_SizeMI(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    if (DevicePath == NULL)
        return 0;

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return 0;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return 0;
        i_Ptr += i_Node->Length;

        if ((i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE) &&
            (i_Node->SubType == EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE))
            break;
    }

    return i_TLen;
}

//------------------------------------------------------------------------------

BOOLEAN EFIAPI _F_DEVPATH_PathIsEqual(const EFI_DEVICE_PATH_PROTOCOL * DevicePath1, const EFI_DEVICE_PATH_PROTOCOL * DevicePath2)
{
    if ((DevicePath1 == NULL) || (DevicePath2 == NULL))
        return FALSE;

    const BYTE * i_Ptr1 = (const BYTE *)DevicePath1;
    const BYTE * i_Ptr2 = (const BYTE *)DevicePath2;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node1 = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr1;
        const EFI_DEVICE_PATH_PROTOCOL * i_Node2 = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr2;
        if (i_Node1->Length < 4)
            return FALSE;
        i_TLen += i_Node1->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return FALSE;
        if ((i_Node1->Length != i_Node2->Length) ||
            (i_Node1->Type != i_Node2->Type) ||
            (i_Node1->SubType != i_Node2->SubType))
            return FALSE;
        if (memcmp(i_Ptr1 + 4, i_Ptr2 + 4, i_Node1->Length - 4))
            return FALSE;
        i_Ptr1 += i_Node1->Length;
        i_Ptr2 += i_Node2->Length;

        if (i_Node1->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;
    }

    return TRUE;
}

//------------------------------------------------------------------------------

BOOLEAN EFIAPI _F_DEVPATH_NodeIsEqual(const EFI_DEVICE_PATH_PROTOCOL * DeviceNode1, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode2)
{
    if ((DeviceNode1 == NULL) || (DeviceNode2 == NULL))
        return FALSE;

    if ((DeviceNode1->Length != DeviceNode2->Length) ||
        (DeviceNode1->Type != DeviceNode2->Type) ||
        (DeviceNode1->SubType != DeviceNode2->SubType))
        return FALSE;

    return !memcmp(((BYTE *)DeviceNode1) + 4, ((BYTE *)DeviceNode2) + 4, DeviceNode1->Length - 4);
}

//------------------------------------------------------------------------------

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_Dup(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    if (!DevicePath)
        return NULL;

    const UINTN i_ESize = _F_DEVPATH_Size(DevicePath);
    if (i_ESize == 0)
        return NULL;

    BYTE * i_Dst = _F_AllocatePool(i_ESize);
    if (!i_Dst)
        return NULL;

    memcpy(i_Dst, DevicePath, i_ESize);
    const UINTN i_DSize = i_ESize - sizeof(EFI_DEVICE_PATH_PROTOCOL);
    ((EFI_DEVICE_PATH_PROTOCOL *)(i_Dst + i_DSize))->SubType = EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE;
   
    return (EFI_DEVICE_PATH_PROTOCOL *)i_Dst;
}

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_DupMI(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    if (!DevicePath)
        return NULL;

    const UINTN i_ESize = _F_DEVPATH_SizeMI(DevicePath);
    if (i_ESize == 0)
        return NULL;

    BYTE * i_Dst = _F_AllocatePool(i_ESize);
    if (!i_Dst)
        return NULL;

    memcpy(i_Dst, DevicePath, i_ESize);
    return (EFI_DEVICE_PATH_PROTOCOL *)i_Dst;
}

//------------------------------------------------------------------------------

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_Append(const EFI_DEVICE_PATH_PROTOCOL * Src1, const EFI_DEVICE_PATH_PROTOCOL * Src2)
{
    BYTE * i_Out;
    const UINTN i_D1Len = (Src1) ? _F_DEVPATH_Size(Src1) : 0;
    const UINTN i_D2Len = (Src2) ? _F_DEVPATH_Size(Src2) : 0;
    const UINTN i_D1Cpy = (i_D1Len > 4) ? i_D1Len - 4 : 0;
    const UINTN i_D2Cpy = (i_D2Len > 4) ? i_D2Len - 4 : 0;
    const UINTN i_DACpy = i_D1Cpy + i_D2Cpy;

    i_Out = _F_AllocatePool(i_DACpy + sizeof(EFI_DEVICE_PATH_PROTOCOL));
    if (!i_Out)
        return NULL;

    if (i_D1Cpy)
        memcpy(i_Out, Src1, i_D1Cpy);
    if (i_D2Cpy)
        memcpy(i_Out + i_D1Cpy, Src2, i_D2Cpy);
    *((EFI_DEVICE_PATH_PROTOCOL *)(i_Out + i_DACpy)) = _I_DEVPATH_EndAll;

    return (EFI_DEVICE_PATH_PROTOCOL *)i_Out;
}

//------------------------------------------------------------------------------

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_AppendNode(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode)
{
    BYTE * i_Out;
    const UINTN i_DPLen = (DevicePath) ? _F_DEVPATH_Size(DevicePath) : 0;
    const UINTN i_DNLen = (DeviceNode) ? DeviceNode->Length : 0;
    const UINTN i_DPCpy = (i_DPLen > 4) ? i_DPLen - 4 : 0;
    const UINTN i_DNCpy = (i_DNLen >= 4) ? i_DNLen : 0;
    const UINTN i_DACpy = i_DPCpy + i_DNCpy;

    i_Out = _F_AllocatePool(i_DACpy + sizeof(EFI_DEVICE_PATH_PROTOCOL));
    if (!i_Out)
        return NULL;

    if (i_DPCpy)
        memcpy(i_Out, DevicePath, i_DPCpy);
    if (i_DNCpy)
        memcpy(i_Out + i_DPCpy, DeviceNode, i_DNCpy);
    *((EFI_DEVICE_PATH_PROTOCOL *)(i_Out + i_DACpy)) = _I_DEVPATH_EndAll;

    return (EFI_DEVICE_PATH_PROTOCOL *)i_Out;
}

//------------------------------------------------------------------------------

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_AppendInstance(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, const EFI_DEVICE_PATH_PROTOCOL * DevicePathInstance)
{
    BYTE * i_Out = NULL;
    const UINTN i_DPLen = (DevicePath) ? _F_DEVPATH_SizeMI(DevicePath) : 0;
    const UINTN i_DILen = (DevicePathInstance) ? _F_DEVPATH_Size(DevicePathInstance) : 0;
    const UINTN i_DPCpy = (i_DPLen > 4) ? i_DPLen - 4 : 0;
    const UINTN i_DICpy = (i_DILen > 4) ? i_DILen - 4 : 0;
    const UINTN i_DACpy = i_DPCpy + i_DICpy;

    if ((i_DPCpy) && (i_DICpy))
    {
        i_Out = _F_AllocatePool(i_DACpy + (sizeof(EFI_DEVICE_PATH_PROTOCOL) * 2));
        if (!i_Out)
            return NULL;

        memcpy(i_Out, DevicePath, i_DPCpy);
        *((EFI_DEVICE_PATH_PROTOCOL *)(i_Out + i_DPCpy)) = _I_DEVPATH_EndInst;
        memcpy(i_Out + i_DPCpy + sizeof(EFI_DEVICE_PATH_PROTOCOL), DevicePathInstance, i_DICpy);
        *((EFI_DEVICE_PATH_PROTOCOL *)(i_Out + i_DACpy + sizeof(EFI_DEVICE_PATH_PROTOCOL))) = _I_DEVPATH_EndInst;
    }
    else if (i_DACpy)
    {
        i_Out = _F_AllocatePool(i_DACpy + sizeof(EFI_DEVICE_PATH_PROTOCOL));
        if (!i_Out)
            return NULL;

        if (i_DPCpy)
            memcpy(i_Out, DevicePath, i_DPCpy);
        else
            memcpy(i_Out, DevicePathInstance, i_DICpy);
        *((EFI_DEVICE_PATH_PROTOCOL *)(i_Out + i_DACpy)) = _I_DEVPATH_EndAll;
    }

    return (EFI_DEVICE_PATH_PROTOCOL *)i_Out;
}

//------------------------------------------------------------------------------

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_GetNextInstance(EFI_DEVICE_PATH_PROTOCOL **DevicePathInstance, UINTN *DevicePathInstanceSize)
{
    EFI_DEVICE_PATH_PROTOCOL * i_DevicePath = *DevicePathInstance;

    const UINTN i_ESize = _F_DEVPATH_Size(i_DevicePath);
    if (i_ESize == 0)
    {
        return NULL;
    }

    BYTE * i_Dst = _F_AllocatePool(i_ESize);
    if (!i_Dst)
        return NULL;

    const UINTN i_DSize = i_ESize - sizeof(EFI_DEVICE_PATH_PROTOCOL);
    BYTE * i_Cur = (BYTE *)i_DevicePath;
    BYTE * i_Next = i_Cur + i_ESize;

    if (DevicePathInstanceSize)
        *DevicePathInstanceSize = i_ESize;

    memcpy(i_Dst, i_Cur, i_ESize);
    if (((EFI_DEVICE_PATH_PROTOCOL *)(i_Cur + i_DSize))->SubType == EFI_END_INSTANCE_DEVICE_PATH_SUBTYPE)
    {
        *DevicePathInstance = (EFI_DEVICE_PATH_PROTOCOL *)i_Next;
        ((EFI_DEVICE_PATH_PROTOCOL *)(i_Dst + i_DSize))->SubType = EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE;
    }
    else
        *DevicePathInstance = NULL;

    return (EFI_DEVICE_PATH_PROTOCOL *)i_Dst;
}

//------------------------------------------------------------------------------

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_GetParentPath(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    if (DevicePath == NULL)
        return NULL;

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    UINTN i_PSize = 0;
    UINTN i_PLen = 0;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return NULL;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return NULL;
        i_Ptr += i_Node->Length;

        if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;

        i_PLen += i_PSize;
        i_PSize = i_Node->Length;
    }

    if (i_PLen > 0)
    {
        BYTE * i_Parent = _F_AllocatePool(i_PLen + sizeof(EFI_DEVICE_PATH_PROTOCOL));
        if (!i_Parent)
            return NULL;

        EFI_DEVICE_PATH_PROTOCOL * i_End = (EFI_DEVICE_PATH_PROTOCOL *)(i_Parent + i_PLen);

        memcpy(i_Parent, DevicePath, i_PLen);
        i_End->Type = EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE;
        i_End->SubType = EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE;
        i_End->Length = 4;

        return (EFI_DEVICE_PATH_PROTOCOL *)i_Parent;
    }

    return NULL;
}

//------------------------------------------------------------------------------

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_CreateDeviceNode(UINT8 NodeType, UINT8 NodeSubType, UINT16 NodeLength)
{
    EFI_DEVICE_PATH_PROTOCOL * i_Out = _F_AllocateZeroPool(NodeLength);
    if (!i_Out)
        return NULL;

    i_Out->Type = NodeType;
    i_Out->SubType = NodeSubType;
    i_Out->Length = NodeLength;

    return i_Out;
}

//------------------------------------------------------------------------------

const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_FirstNodeByType(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, UINT8 NodeType, UINT8 NodeSubType)
{
    if (!DevicePath)
        return NULL;

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return NULL;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return NULL;
        i_Ptr += i_Node->Length;

        if ((i_Node->Type == NodeType) && (i_Node->SubType == NodeSubType))
            return i_Node;
        else if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;
    }

    return NULL;
}

//------------------------------------------------------------------------------

const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_NextNode(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    if (!DevicePath)
        return NULL;

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    if (DevicePath->Length < 4)
        return NULL;
    if (DevicePath->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
        return NULL;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return NULL;
        i_Ptr += i_Node->Length;

        if (i_Node->Type != EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            return i_Node;
        else
            break;
    }

    return NULL;
}

const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_NextNodeByType(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, UINT8 NodeType, UINT8 NodeSubType)
{
    if (!DevicePath)
        return NULL;

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    UINTN i_TLen = 0;

    if (DevicePath->Length < 4)
        return NULL;
    if (DevicePath->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
        return NULL;
    i_TLen += DevicePath->Length;
    i_Ptr += DevicePath->Length;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return NULL;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return NULL;
        i_Ptr += i_Node->Length;

        if ((i_Node->Type == NodeType) && (i_Node->SubType == NodeSubType))
            return i_Node;
        else if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;
    }

    return NULL;
}

//------------------------------------------------------------------------------

const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_LastNode(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    if (!DevicePath)
        return NULL;

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    const EFI_DEVICE_PATH_PROTOCOL * i_Last = NULL;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return NULL;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return NULL;
        i_Ptr += i_Node->Length;

        if (i_Node->Type != EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            i_Last = i_Node;
        else
            break;
    }

    return i_Last;
}

const EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_LastNodeByType(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, UINT8 NodeType, UINT8 NodeSubType)
{
    if (!DevicePath)
        return NULL;

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    const EFI_DEVICE_PATH_PROTOCOL * i_Last = NULL;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return NULL;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return NULL;
        i_Ptr += i_Node->Length;

        if ((i_Node->Type == NodeType) && (i_Node->SubType == NodeSubType))
            i_Last = i_Node;
        else if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;
    }

    return i_Last;
}

//------------------------------------------------------------------------------

BOOLEAN EFIAPI _F_DEVPATH_IsMultiInstance(const EFI_DEVICE_PATH_PROTOCOL * DevicePath)
{
    if (!DevicePath)
        return FALSE;

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return FALSE;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return FALSE;
        i_Ptr += i_Node->Length;

        if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
        {
            if (i_Node->SubType == EFI_END_INSTANCE_DEVICE_PATH_SUBTYPE)
                return TRUE;
            else
                break;
        }
    }

    return FALSE;
}

//------------------------------------------------------------------------------

SINTN EFIAPI _F_DEVPATH_NodeToTextU(CHAR8 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    if (!DeviceNode)
    {
        if ((Out) && (Count > 0))
            *Out = 0;
        return 0;
    }

    CHAR8 * i_Out = Out;
    CHAR8 * i_End = (i_Out) ? (i_Out + Count) : i_Out;

    i_Out += _F_DEVPATH_EncNodeU(i_Out, i_End, DeviceNode, DisplayOnly, AllowShortcuts);

    if (i_Out < Out)
        *i_Out = 0;
    else if ((Out) && (Count > 0))
        *(Out + (Count - 1)) = 0;

    return i_Out - Out;
}

SINTN EFIAPI _F_DEVPATH_NodeToTextW(CHAR16 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    if (!DeviceNode)
    {
        if ((Out) && (Count > 0))
            *Out = 0;
        return 0;
    }

    CHAR16 * i_Out = Out;
    CHAR16 * i_End = (i_Out) ? (i_Out + Count) : i_Out;

    i_Out += _F_DEVPATH_EncNodeW(i_Out, i_End, DeviceNode, DisplayOnly, AllowShortcuts);

    if (i_Out < Out)
        *i_Out = 0;
    else if ((Out) && (Count > 0))
        *(Out + (Count - 1)) = 0;

    return i_Out - Out;
}

CHAR8 * EFIAPI _F_DEVPATH_NodeToTextDU(const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    SINTN i_Ret = _F_DEVPATH_NodeToTextW(NULL, 0, DeviceNode, DisplayOnly, AllowShortcuts);
    if (i_Ret >= 0)
    {
        const UINTN i_Size = i_Ret + 1;
        CHAR8 * i_Out = (CHAR8 *)_F_AllocatePool(i_Size);
        if (i_Out)
        {
            i_Ret = _F_DEVPATH_NodeToTextU(i_Out, i_Size, DeviceNode, DisplayOnly, AllowShortcuts);
            if (i_Ret + 1 == i_Size)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

CHAR16 * EFIAPI _F_DEVPATH_NodeToTextDW(const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    SINTN i_Ret = _F_DEVPATH_NodeToTextW(NULL, 0, DeviceNode, DisplayOnly, AllowShortcuts);
    if (i_Ret >= 0)
    {
        const UINTN i_Size = i_Ret + 1;
        CHAR16 * i_Out = (CHAR16 *)_F_AllocatePool(i_Size * sizeof(CHAR16));
        if (i_Out)
        {
            i_Ret = _F_DEVPATH_NodeToTextW(i_Out, i_Size, DeviceNode, DisplayOnly, AllowShortcuts);
            if (i_Ret + 1 == i_Size)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

//------------------------------------------------------------------------------

SINTN EFIAPI _F_DEVPATH_ToTextU(CHAR8 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DevicePath, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    if (!DevicePath)
    {
        if ((Out) && (Count > 0))
            *Out = 0;
        return 0;
    }

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    UINTN i_NCnt = 0;
    CHAR8 * i_Out = Out;
    CHAR8 * i_End = (Out) ? Out + Count : Out;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return FALSE;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return FALSE;
        i_Ptr += i_Node->Length;

        if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;

        if (i_NCnt)
        {
            if (i_Out + 1 < i_End)
                *i_Out = 0x2F; // '/'
            i_Out++;
        }
        i_NCnt++;

        const SINTN i_RLen = _F_DEVPATH_EncNodeU(i_Out, i_End, i_Node, DisplayOnly, AllowShortcuts);
        if (i_RLen < 0)
        {
            if (i_Out < Out)
                *i_Out = 0;
            return ((i_Out - Out) + 1) * -1;
        }

        i_Out += i_RLen;
    }

    if (i_Out < i_End)
        *i_Out = 0;
    else if ((Out) && (Count > 0))
        *(Out + (Count - 1)) = 0;

    return i_Out - Out;
}

SINTN EFIAPI _F_DEVPATH_ToTextW(CHAR16 * Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * DevicePath, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    if (!DevicePath)
    {
        if ((Out) && (Count > 0))
            *Out = 0;
        return 0;
    }

    const BYTE * i_Ptr = (const BYTE *)DevicePath;
    UINTN i_NCnt = 0;
    CHAR16 * i_Out = Out;
    CHAR16 * i_End = (Out) ? Out + Count : Out;
    UINTN i_TLen = 0;

    for (;;)
    {
        const EFI_DEVICE_PATH_PROTOCOL * i_Node = (EFI_DEVICE_PATH_PROTOCOL *)i_Ptr;
        if (i_Node->Length < 4)
            return FALSE;
        i_TLen += i_Node->Length;
        if (i_TLen > _D_DEVPATH_LEN_MAX)
            return FALSE;
        i_Ptr += i_Node->Length;

        if (i_Node->Type == EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE)
            break;

        if (i_NCnt)
        {
            if (i_Out + 1 < i_End)
                *i_Out = 0x2F; // '/'
            i_Out++;
        }
        i_NCnt++;

        const SINTN i_RLen = _F_DEVPATH_EncNodeW(i_Out, i_End, i_Node, DisplayOnly, AllowShortcuts);
        if (i_RLen < 0)
        {
            if (i_Out < Out)
                *i_Out = 0;
            return ((i_Out - Out) + 1) * -1;
        }

        i_Out += i_RLen;
    }

    if (i_Out < i_End)
        *i_Out = 0;
    else if ((Out) && (Count > 0))
        *(Out + (Count - 1)) = 0;

    return i_Out - Out;
}

CHAR8 * EFIAPI _F_DEVPATH_ToTextDU(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    SINTN i_Ret = _F_DEVPATH_ToTextU(NULL, 0, DevicePath, DisplayOnly, AllowShortcuts);
    if (i_Ret >= 0)
    {
        const UINTN i_Size = i_Ret + 1;
        CHAR8 * i_Out = (CHAR8 *)_F_AllocatePool(i_Size);
        if (i_Out)
        {
            i_Ret = _F_DEVPATH_ToTextU(i_Out, i_Size, DevicePath, DisplayOnly, AllowShortcuts);
            if (i_Ret + 1 == i_Size)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

CHAR16 * EFIAPI _F_DEVPATH_ToTextDW(const EFI_DEVICE_PATH_PROTOCOL * DevicePath, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts)
{
    SINTN i_Ret = _F_DEVPATH_ToTextW(NULL, 0, DevicePath, DisplayOnly, AllowShortcuts);
    if (i_Ret >= 0)
    {
        const UINTN i_Size = i_Ret + 1;
        CHAR16 * i_Out = (CHAR16 *)_F_AllocatePool(i_Size * sizeof(CHAR16));
        if (i_Out)
        {
            i_Ret = _F_DEVPATH_ToTextW(i_Out, i_Size, DevicePath, DisplayOnly, AllowShortcuts);
            if (i_Ret + 1 == i_Size)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

//------------------------------------------------------------------------------

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_NodeFromText(const CHAR16 * TextDeviceNode)
{
    if (gDPFTP == NULL)
        return NULL;

    return gDPFTP->ConvertTextToDevicNode(TextDeviceNode);
}

EFI_DEVICE_PATH_PROTOCOL * EFIAPI _F_DEVPATH_FromText(const CHAR16 * TextDevicePath)
{
    if (gDPFTP == NULL)
        return NULL;

    return gDPFTP->ConvertTextToDevicPath(TextDevicePath);
}

//------------------------------------------------------------------------------
