//------------------------------------------------------------------------------
// @file
// EFI System Management Mode System Table definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_SYSTEM_TABLE
#define _H_EFI_SMM_SYSTEM_TABLE
//------------------------------------------------------------------------------
#include <guid/efi_configuration_table.h>
#include <protocol/efi_smm_cpu_io.h>
//------------------------------------------------------------------------------

#define SMM_SMST_SIGNATURE                       0x54534D53lu
#define EFI_SMM_SYSTEM_TABLE_REVISION            (0<<16) | (0x09)

//------------------------------------------------------------------------------

typedef struct _EFI_SMI_CPU_SAVE_STATE {
    UINT8          Reserved1[248];
    UINT32         SMBASE;
    UINT32         SMMRevId;
    UINT16         IORestart;
    UINT16         AutoHALTRestart;
    UINT8          Reserved2[164];
    UINT32         ES;
    UINT32         CS;
    UINT32         SS;
    UINT32         DS;
    UINT32         FS;
    UINT32         GS;
    UINT32         LDTBase;
    UINT32         TR;
    UINT32         DR7;
    UINT32         DR6;
    UINT32         EAX;
    UINT32         ECX;
    UINT32         EDX;
    UINT32         EBX;
    UINT32         ESP;
    UINT32         EBP;
    UINT32         ESI;
    UINT32         EDI;
    UINT32         EIP;
    UINT32         EFLAGS;
    UINT32         CR3;
    UINT32         CR0;
} EFI_SMI_CPU_SAVE_STATE;

typedef struct _EFI_SMI_OPTIONAL_FPSAVE_STATE {
    UINT16         Fcw;
    UINT16         Fsw;
    UINT16         Ftw;
    UINT16         Opcode;
    UINT32         Eip;
    UINT16         Cs;
    UINT16         Rsvd1;
    UINT32         DataOffset;
    UINT16         Ds;
    UINT8          Rsvd2[10];
    UINT8          St0Mm0[10], Rsvd3[6];
    UINT8          St0Mm1[10], Rsvd4[6];
    UINT8          St0Mm2[10], Rsvd5[6];
    UINT8          St0Mm3[10], Rsvd6[6];
    UINT8          St0Mm4[10], Rsvd7[6];
    UINT8          St0Mm5[10], Rsvd8[6];
    UINT8          St0Mm6[10], Rsvd9[6];
    UINT8          St0Mm7[10], Rsvd10[6];
    UINT8          Rsvd11[22*16];
} EFI_SMI_OPTIONAL_FPSAVE_STATE;

typedef struct _EFI_PMI_SYSTEM_CONTEXT
{
    UINT64         reserved;
    UINT64          r1,  r2,  r3,  r4,  r5,  r6,  r7,  r8;
    UINT64          r9, r10, r11, r12, r13, r14, r15, r16;
    UINT64         r17, r18, r19, r20, r21, r22, r23, r24;
    UINT64         r25, r26, r27, r28, r29, r30, r31; 
    UINT64         pr;
    UINT64         b0, b1, b2, b3, b4, b5, b6, b7;
    // application registers
    UINT64         ar_rsc;
    UINT64         ar_bsp;
    UINT64         ar_bspstore;
    UINT64         ar_rnat;
    UINT64         ar_fcr;
    UINT64         ar_eflag;
    UINT64         ar_csd;
    UINT64         ar_ssd;
    UINT64         ar_cflg;
    UINT64         ar_fsr;
    UINT64         ar_fir;
    UINT64         ar_fdr;
    UINT64         ar_ccv;
    UINT64         ar_unat;
    UINT64         ar_fpsr;
    UINT64         ar_pfs;
    UINT64         ar_lc;
    UINT64         ar_ec;
    // control registers
    UINT64         cr_dcr;
    UINT64         cr_itm;
    UINT64         cr_iva;
    UINT64         cr_pta;
    UINT64         cr_ipsr;
    UINT64         cr_isr;
    UINT64         cr_iip;
    UINT64         cr_ifa;
    UINT64         cr_itir;
    UINT64         cr_iipa;
    UINT64         cr_ifs;
    UINT64         cr_iim;
    UINT64         cr_iha;
    // debug registers
    UINT64         dbr0, dbr1, dbr2, dbr3, dbr4, dbr5, dbr6, dbr7;
    UINT64         ibr0, ibr1, ibr2, ibr3, ibr4, ibr5, ibr6, ibr7;
    // virtual registers
    UINT64         int_nat; // nat bits for R1-R31
} EFI_PMI_SYSTEM_CONTEXT;

typedef struct {
    UINT64          f2[2],  f3[2],  f4[2],  f5[2],  f6[2],  f7[2];
    UINT64          f8[2],  f9[2], f10[2], f11[2], f12[2], f13[2];
    UINT64         f14[2], f15[2], f16[2], f17[2], f18[2], f19[2];
    UINT64         f20[2], f21[2], f22[2], f23[2], f24[2], f25[2];
    UINT64         f26[2], f27[2], f28[2], f29[2], f30[2], f31[2];
} EFI_PMI_OPTIONAL_FLOATING_POINT_CONTEXT;

typedef union _EFI_SMM_CPU_SAVE_STATE {
    EFI_SMI_CPU_SAVE_STATE                  Ia32SaveState;
    EFI_PMI_SYSTEM_CONTEXT                  ItaniumSaveState;
} EFI_SMM_CPU_SAVE_STATE;

typedef union _EFI_SMM_FLOATING_POINT_SAVE_STATE {
    EFI_SMI_OPTIONAL_FPSAVE_STATE           Ia32FpSave;
    EFI_PMI_OPTIONAL_FLOATING_POINT_CONTEXT ItaniumFpSave;
} EFI_SMM_FLOATING_POINT_SAVE_STATE;

struct _EFI_SMM_SYSTEM_TABLE;
typedef struct _EFI_SMM_SYSTEM_TABLE EFI_SMM_SYSTEM_TABLE;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SMM_INSTALL_CONFIGURATION_TABLE)(IN struct _EFI_SMM_SYSTEM_TABLE *SystemTable, IN EFI_GUID *Guid, IN VOID *Table, IN UINTN TableSize);

typedef EFI_STATUS (EFIAPI *EFI_SMMST_ALLOCATE_POOL)(IN EFI_MEMORY_TYPE PoolType, IN UINTN Size, OUT VOID **Buffer);
typedef EFI_STATUS (EFIAPI *EFI_SMMST_FREE_POOL)(IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_SMMST_ALLOCATE_PAGES)(IN EFI_ALLOCATE_TYPE Type, IN EFI_MEMORY_TYPE MemoryType, IN UINTN NumberOfPages, OUT EFI_PHYSICAL_ADDRESS *Memory);
typedef EFI_STATUS (EFIAPI *EFI_SMMST_FREE_PAGES)(IN EFI_PHYSICAL_ADDRESS Memory, IN UINTN NumberOfPages);

//------------------------------------------------------------------------------

struct _EFI_SMM_SYSTEM_TABLE {
    EFI_TABLE_HEADER                        Hdr;
    CHAR16                                 *SmmFirmwareVendor;
    UINT32                                  SmmFirmwareRevision;
    EFI_SMM_INSTALL_CONFIGURATION_TABLE     SmmInstallConfigurationTable;

    // I/O Services
    EFI_GUID                                EfiSmmCpuIoGuid;
    EFI_SMM_CPU_IO_INTERFACE                SmmIo;

    // Runtime memory service
    EFI_SMMST_ALLOCATE_POOL                 SmmAllocatePool;
    EFI_SMMST_FREE_POOL                     SmmFreePool;
    EFI_SMMST_ALLOCATE_PAGES                SmmAllocatePages;
    EFI_SMMST_FREE_PAGES                    SmmFreePages;

    // CPU information records
    UINTN                                   CurrentlyExecutingCpu;
    UINTN                                   NumberOfCpus;
    EFI_SMM_CPU_SAVE_STATE                 *CpuSaveState;
    EFI_SMM_FLOATING_POINT_SAVE_STATE      *CpuOptionalFloatingPointState;

    // Extensibility table
    UINTN                                   NumberOfTableEntries;
    EFI_CONFIGURATION_TABLE                *SmmConfigurationTable;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_SYSTEM_TABLE
//------------------------------------------------------------------------------
