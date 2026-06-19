//------------------------------------------------------------------------------
// @file
// EFILIB - Precise Timestamp functions
//
// Copyright (c) 2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_timestamp.h"
//------------------------------------------------------------------------------
#include <efilib_acpi.h>
#include <protocol/efi_timestamp.h>
#if defined(MACHINE_X86) && !defined(_WIN32)
#include <x86gprintrin.h>
#elif defined(MACHINE_ARM64) && defined(_MSC_VER)
#include <intrin.h>
#endif
//------------------------------------------------------------------------------

#ifdef MACHINE_X86
#define TSC_CLKWAIT               (62799 * 3)

#ifdef _WIN32
#define __CDEINTERRUPT_DISABLE    _disable()
#define __CDEINTERRUPT_ENABLE     _enable()
#else
#define __CDEINTERRUPT_DISABLE    __asm__ volatile("cli")
#define __CDEINTERRUPT_ENABLE     __asm__ volatile("sti")
#endif
#endif

//------------------------------------------------------------------------------

// Timestamp granularity 1s = 1000000us (microseconds)
#define _D_TS_Second         1000000llu
#define _D_TS_Hour           (3600llu * _D_TS_Second)
#define _D_TS_Minute         (60llu * _D_TS_Second)
#define _D_TS_NanoSecond     (1000000000llu / _D_TS_Second)

//------------------------------------------------------------------------------

#ifdef MACHINE_X86
typedef struct _S_TS_TSC {
    UINT64                   s_IV;     // Time Initial Value
    UINT64                   s_PerSec; // TSC per Second
    UINT64                   s_Mod;    // Modifier
    UINT64                   s_Sec;    // Seconds
    UINT64                   s_Frac;   // Fractions
    UINT64                   s_Last;   // Last
} _T_TS_TSC;
#endif

#ifdef MACHINE_ARM64
typedef struct _S_TS_CNT {
    UINT64                   s_IV;     // Time Initial Value
    UINT64                   s_PerSec; // CNT per Second
    UINT64                   s_Mod;    // Modifier
    UINT64                   s_Sec;    // Seconds
    UINT64                   s_Frac;   // Fractions
    UINT64                   s_Last;   // Last
} _T_TS_CNT;
#endif

typedef struct _S_TS_TSP {
    UINT64                   s_IV;     // Time Initial Value
    UINT64                   s_PerSec; // TSP per Second
    UINTN                    s_Op;     // Operation 0 = div, 1 = mul
    UINT64                   s_Mod;    // Modifier
    EFI_TIMESTAMP_PROTOCOL * s_Proto;
} _T_TS_TSP;

typedef struct _S_TS_TM {
    UINT64                   s_IV;     // Time Initial Value
} _T_TS_TM;

typedef struct _S_TS {
    union {
        #if defined(MACHINE_X86)
        _T_TS_TSC            s_TSC;
        #elif defined(MACHINE_ARM64)
        _T_TS_CNT            s_CNT;
        #endif
        _T_TS_TSP            s_TSP;
        _T_TS_TM             s_TM;
    };
} _T_TS;

//------------------------------------------------------------------------------

UINTN                    _I_TS_Src  = 0;
_T_TS                    _I_TS      = { 0 };

//------------------------------------------------------------------------------

UINT64 EFIAPI ETIME_Get();

_T_TIMESTAMP_Get _F_TIMESTAMP_Get = ETIME_Get;

//------------------------------------------------------------------------------
// X86 CPU Timestamp Counter
//------------------------------------------------------------------------------

#ifdef MACHINE_X86
#ifndef _WIN32
unsigned int __indword(unsigned short p)
{
    unsigned int v;
    __asm__ __volatile__("inl %w[p], %k[v]": [v] "=a" (v) : [p] "Nd" (p));
    return v;
}
#endif

//------------------------------------------------------------------------------

static uint16_t EFIAPI TSC_GetACPICount(uint16_t AcpiPmTmrBase)
{
    // NOTE: PmTmr requires 32Bit read!
    return UINT16_MAX & (unsigned long)__indword(AcpiPmTmrBase);
}

static UINT64 EFIAPI TSC_GetPerSec(uint16_t AcpiPmTmrBase)
{
    int64_t   i_Cnt          = TSC_CLKWAIT;
    uint64_t  i_TSC_PerIntv  = 100000; // TSC per Interval
    size_t    i_EFlags       = __readeflags(); // save flags

    __CDEINTERRUPT_DISABLE;
    TSC_GetACPICount(AcpiPmTmrBase);

    if (1)
    {
        uint16_t i_Prev = TSC_GetACPICount(AcpiPmTmrBase);
        // get TSC start
        const uint64_t i_TSC_Start = __rdtsc();

        while (i_Cnt > 0)
        {
            uint16_t i_Diff;
            uint16_t i_Curr = TSC_GetACPICount(AcpiPmTmrBase);
            if (i_Curr >= i_Prev)
                i_Diff = i_Curr - i_Prev;
            else
                i_Diff = ~(i_Prev - i_Curr) + 1;

            i_Prev = i_Curr;
            i_Cnt -= i_Diff;
        }

        // get TSC end ~50ms
        const uint64_t i_TSC_End = __rdtsc();
        // calculate the additional number of TSC
        const uint64_t i_TSC_Ticks = i_TSC_End - i_TSC_Start;

        //
        //          i_TSC_Ticks           i_TSC_PerInt
        //     -------------------- == -------------------      -->
        //      TSC_CLKWAIT - i_Cnt       TSC_CLKWAIT
        //
        //
        //                       i_TSC_Ticks * TSC_CLKWAIT
        //      i_TSC_PerInt = -----------------------------
        //                          TSC_CLKWAIT - i_Cnt
        //
        //          NOTE: "i_Cnt" is negative. " - i_Cnt " ADDs additional ticks gone through
        //
        // get number of CPU TSC per ACPI PmTmr ClkTick (3.57MHz)
        i_TSC_PerIntv = ((i_TSC_Ticks) * TSC_CLKWAIT) / (TSC_CLKWAIT - i_Cnt);

        // restore IF interrupt flag
        if (0x200 & i_EFlags)
            __CDEINTERRUPT_ENABLE;
    }

    return (UINT64)(19 * i_TSC_PerIntv);
}

UINT64 EFIAPI TSC_Get()
{
    const UINT64 i_PerSec = _I_TS.s_TSC.s_PerSec;
    const UINT64 i_Mod    = _I_TS.s_TSC.s_Mod;
    const UINT64 i_TSC    = __rdtsc();

    // Fill
    if (i_TSC >= _I_TS.s_TSC.s_Last)
        _I_TS.s_TSC.s_Frac += i_TSC - _I_TS.s_TSC.s_Last;
    else
        _I_TS.s_TSC.s_Frac += i_TSC + (UINT64_MAX - _I_TS.s_TSC.s_Last);
    _I_TS.s_TSC.s_Last = i_TSC;

    // Accumulator has more than second
    if (_I_TS.s_TSC.s_Frac >= i_PerSec)
    {
        _I_TS.s_TSC.s_Sec += _I_TS.s_TSC.s_Frac / i_PerSec;
        _I_TS.s_TSC.s_Frac %= i_PerSec;
    }

    const UINT64 i_Out = (_I_TS.s_TSC.s_Sec * _D_TS_Second) +
                         (_I_TS.s_TSC.s_Frac / i_Mod);

    return i_Out - (_I_TS.s_TSC.s_IV);
}

EFI_STATUS EFIAPI TSC_Init()
{
    UINT16 i_AcpiPmTmrBase = UINT16_MAX;
    #ifdef MACHINE64
    _T_ACPI_XSDT * i_XSDT = NULL;
    #else
    _T_ACPI_RSDT * i_RSDT = NULL;
    #endif
    BOOLEAN i_Found = FALSE;

    #ifdef MACHINE64
    if (_F_ACPI_GetXSDT(&i_XSDT) != EFI_SUCCESS)
        return EFI_UNSUPPORTED;
    #else
    if (_F_ACPI_GetRSDT(&i_RSDT) != EFI_SUCCESS)
        return EFI_UNSUPPORTED;
    #endif

    #ifdef MACHINE64
    const UINTN i_Count = i_XSDT->Header.Length - sizeof(_T_ACPI_XSDT);
    #else
    const UINTN i_Count = i_RSDT->Header.Length - sizeof(_T_ACPI_RSDT);
    #endif
    for (UINTN i_Pos = 0; i_Pos < i_Count; i_Pos++)
    {
        #ifdef MACHINE64
        ACPI_DESCRIPTION_HEADER * i_Tbl = (ACPI_DESCRIPTION_HEADER *)i_XSDT->Ptr[i_Pos];
        #else
        ACPI_DESCRIPTION_HEADER * i_Tbl = (ACPI_DESCRIPTION_HEADER *)i_RSDT->Ptr[i_Pos];
        #endif
        if (i_Tbl->Signature == ACPI_FACP_TABLE_SIGNATURE)
        {
            ACPI_6_2_FIXED_ACPI_DESCRIPTION_TABLE * i_FACP = (ACPI_6_2_FIXED_ACPI_DESCRIPTION_TABLE *)i_Tbl;
            i_Found = TRUE;
            i_AcpiPmTmrBase = (UINT16)i_FACP->PmTmrBlk;
            break;
        }
    }

    if (!i_Found)
        return EFI_UNSUPPORTED;

    _I_TS.s_TSC.s_IV = 0;
    _I_TS.s_TSC.s_PerSec = TSC_GetPerSec(i_AcpiPmTmrBase);
    _I_TS.s_TSC.s_Mod = _I_TS.s_TSC.s_PerSec / _D_TS_Second;
    _I_TS.s_TSC.s_Sec = 0;
    _I_TS.s_TSC.s_Frac = 0;
    _I_TS.s_TSC.s_Last = __rdtsc();
    _I_TS.s_TSC.s_IV = TSC_Get();

    _I_TS_Src = _D_TIMESTAMP_TSC;
    _F_TIMESTAMP_Get = TSC_Get;

    return EFI_SUCCESS;
}
#endif

//------------------------------------------------------------------------------
// ARM64 CPU Counter
//------------------------------------------------------------------------------

#ifdef MACHINE_ARM64
#ifdef _WIN32
#define ARM64_CNTFRQ_EL0 ARM64_SYSREG(3, 3, 14, 0, 0)
#define ARM64_CNTPCT_EL0 ARM64_SYSREG(3, 3, 14, 0, 1)
#define ARM64_CNTVCT_EL0 ARM64_SYSREG(3, 3, 14, 0, 2)
#endif

UINT64 EFIAPI ArmReadCntFrq()
{
    UINT64 i_Ret;
    #if _WIN32
    i_Ret = _ReadStatusReg(ARM64_CNTFRQ_EL0);
    #else
    __asm__ __volatile__("mrs %0, cntfrq_el0" : "=r"(i_Ret));
    #endif
    return i_Ret;
}

UINT64 EFIAPI ArmReadCntPct()
{
    UINT64 i_Ret;
    #ifdef _WIN32
    __isb(_ARM64_BARRIER_SY);
    i_Ret = _ReadStatusReg(ARM64_CNTPCT_EL0);
    #else
    __asm__ __volatile__("isb; mrs %0, cntpct_el0" : "=r"(i_Ret));
    #endif
    return i_Ret;
}

UINT64 EFIAPI CNT_Get()
{
    const UINT64 i_PerSec = _I_TS.s_CNT.s_PerSec;
    const UINT64 i_Mod    = _I_TS.s_CNT.s_Mod;
    const UINT64 i_TSC    = ArmReadCntPct();

    // Fill
    if (i_TSC >= _I_TS.s_CNT.s_Last)
        _I_TS.s_CNT.s_Frac += i_TSC - _I_TS.s_CNT.s_Last;
    else
        _I_TS.s_CNT.s_Frac += i_TSC + (UINT64_MAX - _I_TS.s_CNT.s_Last);
    _I_TS.s_CNT.s_Last = i_TSC;

    // Accumulator has more than second
    if (_I_TS.s_CNT.s_Frac >= i_PerSec)
    {
        _I_TS.s_CNT.s_Sec += _I_TS.s_CNT.s_Frac / i_PerSec;
        _I_TS.s_CNT.s_Frac %= i_PerSec;
    }

    const UINT64 i_Out = (_I_TS.s_CNT.s_Sec * _D_TS_Second) +
                         (_I_TS.s_CNT.s_Frac / i_Mod);

    return i_Out - (_I_TS.s_CNT.s_IV);
}

EFI_STATUS EFIAPI CNT_Init()
{
    UINT64 i_Freq = ArmReadCntFrq();

    if (i_Freq == 0)
        return EFI_UNSUPPORTED;

    _I_TS.s_CNT.s_IV = 0;
    _I_TS.s_CNT.s_PerSec = i_Freq;
    _I_TS.s_CNT.s_Mod = i_Freq / _D_TS_Second;
    _I_TS.s_CNT.s_Sec = 0;
    _I_TS.s_CNT.s_Frac = 0;
    _I_TS.s_CNT.s_Last = ArmReadCntPct();
    _I_TS.s_CNT.s_IV = CNT_Get();

    _I_TS_Src = _D_TIMESTAMP_CNT;
    _F_TIMESTAMP_Get = CNT_Get;

    return EFI_SUCCESS;
}
#endif

//------------------------------------------------------------------------------
// UEFI Timestamp Protocol
//------------------------------------------------------------------------------

UINT64 EFIAPI TSP_Get()
{
    const UINT64 i_Stamp  = (_I_TS.s_TSP.s_Proto)->GetTimestamp();
    const UINT64 i_PerSec = _I_TS.s_TSP.s_PerSec;
    const UINT64 i_Mod    = _I_TS.s_TSP.s_Mod;
    const UINT64 i_Frac   = i_Stamp % i_PerSec;

    UINT64 i_Out = (i_Stamp / i_PerSec) * _D_TS_Second;
    if (_I_TS.s_TSP.s_Op)
        i_Out += i_Frac / i_Mod;
    else
        i_Out += i_Frac * i_Mod;

    return i_Out - (_I_TS.s_TSP.s_IV);
}

static EFI_STATUS EFIAPI TSP_Init()
{
    const EFI_GUID i_TspGUID = EFI_TIMESTAMP_PROTOCOL_GUID;
    EFI_STATUS i_Status;
    EFI_TIMESTAMP_PROPERTIES i_Props;

    i_Status = gBS->HandleProtocol(gIH, (EFI_GUID *)&i_TspGUID, (VOID **) &(_I_TS.s_TSP.s_Proto));
    if (i_Status != EFI_SUCCESS)
        return i_Status;

    i_Status = (_I_TS.s_TSP.s_Proto)->GetProperties(&i_Props);
    if ((i_Status != EFI_SUCCESS) || (i_Props.Frequency == 0))
    {
        _I_TS.s_TSP.s_Proto = NULL;
        return i_Status;
    }

    _I_TS.s_TSP.s_IV = 0;
    _I_TS.s_TSP.s_PerSec = i_Props.Frequency;
    if (i_Props.Frequency < _D_TS_Second)
    {
        _I_TS.s_TSP.s_Op = 0;
        _I_TS.s_TSP.s_Mod = _D_TS_Second / i_Props.Frequency;
    }
    else
    {
        _I_TS.s_TSP.s_Op = 1;
        _I_TS.s_TSP.s_Mod = i_Props.Frequency / _D_TS_Second;
    }

    _I_TS.s_TSP.s_IV = TSP_Get();

    _I_TS_Src = _D_TIMESTAMP_TSP;
    _F_TIMESTAMP_Get = TSP_Get;

    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------
// UEFI Time
//------------------------------------------------------------------------------

UINT64 EFIAPI ETIME_Get()
{
    EFI_TIME i_Time;

    EFI_STATUS i_Status = gRT->GetTime(&i_Time, NULL);
    UINT64 i_Out = 0;
    if (i_Status == EFI_SUCCESS)
        i_Out = ((UINT64)i_Time.Hour * _D_TS_Hour) + (i_Time.Minute * _D_TS_Minute) +
                (i_Time.Second * _D_TS_Second) + (i_Time.Nanosecond / _D_TS_NanoSecond);

    return i_Out - (_I_TS.s_TM.s_IV);
}

EFI_STATUS EFIAPI ETIME_Init()
{
    EFI_STATUS Status;
    EFI_TIME Time;
    EFI_TIME_CAPABILITIES Caps;

    Status = gRT->GetTime(&Time, &Caps);
    if (Status != EFI_SUCCESS)
        return Status;

    _I_TS.s_TM.s_IV = 0;
    _I_TS.s_TM.s_IV = ETIME_Get();

    _I_TS_Src = _D_TIMESTAMP_TIME;
    _F_TIMESTAMP_Get = ETIME_Get;

    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------

VOID EFIAPI _F_TIMESTAMP_Init()
{
    #if defined(MACHINE_X86)
    if (TSC_Init() == EFI_SUCCESS)
        return;
    #elif defined(MACHINE_ARM64)
    if (CNT_Init() == EFI_SUCCESS)
        return;
    #endif

    if (TSP_Init() == EFI_SUCCESS)
        return;

    ETIME_Init();
}

UINTN EFIAPI _F_TIMESTAMP_Source()
{
    return _I_TS_Src;
}

//------------------------------------------------------------------------------
