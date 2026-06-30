//------------------------------------------------------------------------------
// @file
// EFI CPU Arch Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_CPU_ARCH_PROTOCOL
#define _H_EFI_CPU_ARCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_CPU_ARCH_PROTOCOL_GUID     { 0x26BACCB1, 0x6F42, 0x11D4, { 0xBC, 0xE7, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81 } }

// IA-32 Exception types
#define EXCEPT_IA32_DIVIDE_ERROR                      0
#define EXCEPT_IA32_DEBUG                             1
#define EXCEPT_IA32_NMI                               2
#define EXCEPT_IA32_BREAKPOINT                        3
#define EXCEPT_IA32_OVERFLOW                          4
#define EXCEPT_IA32_BOUND                             5
#define EXCEPT_IA32_INVALID_OPCODE                    6
#define EXCEPT_IA32_DOUBLE_FAULT                      8
#define EXCEPT_IA32_INVALID_TSS                       10
#define EXCEPT_IA32_SEG_NOT_PRESENT                   11
#define EXCEPT_IA32_STACK_FAULT                       12
#define EXCEPT_IA32_GP_FAULT                          13
#define EXCEPT_IA32_PAGE_FAULT                        14
#define EXCEPT_IA32_FP_ERROR                          16
#define EXCEPT_IA32_ALIGNMENT_CHECK                   17
#define EXCEPT_IA32_MACHINE_CHECK                     18
#define EXCEPT_IA32_SIMD                              19

// X64 Exception types
#define EXCEPT_X64_DIVIDE_ERROR                       0
#define EXCEPT_X64_DEBUG                              1
#define EXCEPT_X64_NMI                                2
#define EXCEPT_X64_BREAKPOINT                         3
#define EXCEPT_X64_OVERFLOW                           4
#define EXCEPT_X64_BOUND                              5
#define EXCEPT_X64_INVALID_OPCODE                     6
#define EXCEPT_X64_DOUBLE_FAULT                       8
#define EXCEPT_X64_INVALID_TSS                        10
#define EXCEPT_X64_SEG_NOT_PRESENT                    11
#define EXCEPT_X64_STACK_FAULT                        12
#define EXCEPT_X64_GP_FAULT                           13
#define EXCEPT_X64_PAGE_FAULT                         14
#define EXCEPT_X64_FP_ERROR                           16
#define EXCEPT_X64_ALIGNMENT_CHECK                    17
#define EXCEPT_X64_MACHINE_CHECK                      18
#define EXCEPT_X64_SIMD                               19

// Itanium Processor Family Exception types
#define EXCEPT_IPF_VHTP_TRANSLATION                   0
#define EXCEPT_IPF_INSTRUCTION_TLB                    1
#define EXCEPT_IPF_DATA_TLB                           2
#define EXCEPT_IPF_ALT_INSTRUCTION_TLB                3
#define EXCEPT_IPF_ALT_DATA_TLB                       4
#define EXCEPT_IPF_DATA_NESTED_TLB                    5
#define EXCEPT_IPF_INSTRUCTION_KEY_MISSED             6
#define EXCEPT_IPF_DATA_KEY_MISSED                    7
#define EXCEPT_IPF_DIRTY_BIT                          8
#define EXCEPT_IPF_INSTRUCTION_ACCESS_BIT             9
#define EXCEPT_IPF_DATA_ACCESS_BIT                    10
#define EXCEPT_IPF_BREAKPOINT                         11
#define EXCEPT_IPF_EXTERNAL_INTERRUPT                 12
// 13 - 19 reserved
#define EXCEPT_IPF_PAGE_NOT_PRESENT                   20
#define EXCEPT_IPF_KEY_PERMISSION                     21
#define EXCEPT_IPF_INSTRUCTION_ACCESS_RIGHTS          22
#define EXCEPT_IPF_DATA_ACCESS_RIGHTS                 23
#define EXCEPT_IPF_GENERAL_EXCEPTION                  24
#define EXCEPT_IPF_DISABLED_FP_REGISTER               25
#define EXCEPT_IPF_NAT_CONSUMPTION                    26
#define EXCEPT_IPF_SPECULATION                        27
// 28 reserved
#define EXCEPT_IPF_DEBUG                              29
#define EXCEPT_IPF_UNALIGNED_REFERENCE                30
#define EXCEPT_IPF_UNSUPPORTED_DATA_REFERENCE         31
#define EXCEPT_IPF_FP_FAULT                           32
#define EXCEPT_IPF_FP_TRAP                            33
#define EXCEPT_IPF_LOWER_PRIVILEGE_TRANSFER_TRAP      34
#define EXCEPT_IPF_TAKEN_BRANCH                       35
#define EXCEPT_IPF_SINGLE_STEP                        36
// 37 - 44 reserved
#define EXCEPT_IPF_IA32_EXCEPTION                     45
#define EXCEPT_IPF_IA32_INTERCEPT                     46
#define EXCEPT_IPF_IA32_INTERRUPT                     47

// EBC Exception types
#define EXCEPT_EBC_UNDEFINED                          0
#define EXCEPT_EBC_DIVIDE_ERROR                       1
#define EXCEPT_EBC_DEBUG                              2
#define EXCEPT_EBC_BREAKPOINT                         3
#define EXCEPT_EBC_OVERFLOW                           4
#define EXCEPT_EBC_INVALID_OPCODE                     5
#define EXCEPT_EBC_STACK_FAULT                        6
#define EXCEPT_EBC_ALIGNMENT_CHECK                    7
#define EXCEPT_EBC_INSTRUCTION_ENCODING               8
#define EXCEPT_EBC_BAD_BREAK                          9
#define EXCEPT_EBC_STEP                               10
#define MAX_EBC_EXCEPTION                             EXCEPT_EBC_STEP

// ARM processor exception types
#define EXCEPT_ARM_RESET                              0
#define EXCEPT_ARM_UNDEFINED_INSTRUCTION              1
#define EXCEPT_ARM_SOFTWARE_INTERRUPT                 2
#define EXCEPT_ARM_PREFETCH_ABORT                     3
#define EXCEPT_ARM_DATA_ABORT                         4
#define EXCEPT_ARM_RESERVED                           5
#define EXCEPT_ARM_IRQ                                6
#define EXCEPT_ARM_FIQ                                7
// Maximum valid ARM exception.
#define MAX_ARM_EXCEPTION                             EXCEPT_ARM_FIQ

// AARCH64 processor exception types.
#define EXCEPT_AARCH64_SYNCHRONOUS_EXCEPTIONS         0
#define EXCEPT_AARCH64_IRQ                            1
#define EXCEPT_AARCH64_FIQ                            2
#define EXCEPT_AARCH64_SERROR                         3
// Maximum valid AARCH64 exception.
#define MAX_AARCH64_EXCEPTION                         EXCEPT_AARCH64_SERROR

// RISC-V processor exception types.
#define EXCEPT_RISCV_INST_MISALIGNED                  0
#define EXCEPT_RISCV_INST_ACCESS_FAULT                1
#define EXCEPT_RISCV_ILLEGAL_INST                     2
#define EXCEPT_RISCV_BREAKPOINT                       3
#define EXCEPT_RISCV_LOAD_ADDRESS_MISALIGNED          4
#define EXCEPT_RISCV_LOAD_ACCESS_FAULT                5
#define EXCEPT_RISCV_STORE_AMO_ADDRESS_MISALIGNED     6
#define EXCEPT_RISCV_STORE_AMO_ACCESS_FAULT           7
#define EXCEPT_RISCV_ENV_CALL_FROM_UMODE              8
#define EXCEPT_RISCV_ENV_CALL_FROM_SMODE              9
#define EXCEPT_RISCV_ENV_CALL_FROM_VS_MODE            10
#define EXCEPT_RISCV_ENV_CALL_FROM_MMODE              11
#define EXCEPT_RISCV_INST_ACCESS_PAGE_FAULT           12
#define EXCEPT_RISCV_LOAD_ACCESS_PAGE_FAULT           13
#define EXCEPT_RISCV_14                               14
#define EXCEPT_RISCV_STORE_ACCESS_PAGE_FAULT          15
#define EXCEPT_RISCV_16                               16
#define EXCEPT_RISCV_17                               17
#define EXCEPT_RISCV_18                               18
#define EXCEPT_RISCV_19                               19
#define EXCEPT_RISCV_INST_GUEST_PAGE_FAULT            20
#define EXCEPT_RISCV_LOAD_GUEST_PAGE_FAULT            21
#define EXCEPT_RISCV_VIRTUAL_INSTRUCTION              22
#define EXCEPT_RISCV_STORE_GUEST_PAGE_FAULT           23
#define EXCEPT_RISCV_MAX_EXCEPTIONS                   (EXCEPT_RISCV_STORE_GUEST_PAGE_FAULT)

// RISC-V processor exception types for interrupts
#define EXCEPT_RISCV_IS_IRQ(x)                        ((x & 0x8000000000000000ull) != 0)
#define EXCEPT_RISCV_IRQ_INDEX(x)                     (x & 0x7FFFFFFFFFFFFFFFull)
#define EXCEPT_RISCV_IRQ_0                            0x8000000000000000ull
#define EXCEPT_RISCV_IRQ_SOFT_FROM_SMODE              0x8000000000000001ull
#define EXCEPT_RISCV_IRQ_SOFT_FROM_VSMODE             0x8000000000000002ull
#define EXCEPT_RISCV_IRQ_SOFT_FROM_MMODE              0x8000000000000003ull
#define EXCEPT_RISCV_IRQ_4                            0x8000000000000004ull
#define EXCEPT_RISCV_IRQ_TIMER_FROM_SMODE             0x8000000000000005ull
#define EXCEPT_RISCV_MAX_IRQS                         (EXCEPT_RISCV_IRQ_INDEX(EXCEPT_RISCV_IRQ_TIMER_FROM_SMODE))

// RISC-V processor interrupt types.
#define EXCEPT_RISCV_SUPERVISOR_SOFTWARE_INT          1
#define EXCEPT_RISCV_MACHINE_SOFTWARE_INT             3
#define EXCEPT_RISCV_SUPERVISOR_TIMER_INT             5
#define EXCEPT_RISCV_MACHINE_TIMER_INT                7
#define EXCEPT_RISCV_SUPERVISOR_EXTERNAL_INT          9
#define EXCEPT_RISCV_MACHINE_EXTERNAL_INT             11

// LoongArch processor exception types.
#define EXCEPT_LOONGARCH_INT                          0
#define EXCEPT_LOONGARCH_PIL                          1
#define EXCEPT_LOONGARCH_PIS                          2
#define EXCEPT_LOONGARCH_PIF                          3
#define EXCEPT_LOONGARCH_PME                          4
#define EXCEPT_LOONGARCH_PNR                          5
#define EXCEPT_LOONGARCH_PNX                          6
#define EXCEPT_LOONGARCH_PPI                          7
#define EXCEPT_LOONGARCH_ADE                          8
#define EXCEPT_LOONGARCH_ALE                          9
#define EXCEPT_LOONGARCH_BCE                          10
#define EXCEPT_LOONGARCH_SYS                          11
#define EXCEPT_LOONGARCH_BRK                          12
#define EXCEPT_LOONGARCH_INE                          13
#define EXCEPT_LOONGARCH_IPE                          14
#define EXCEPT_LOONGARCH_FPD                          15
#define EXCEPT_LOONGARCH_SXD                          16
#define EXCEPT_LOONGARCH_ASXD                         17
#define EXCEPT_LOONGARCH_FPE                          18
#define EXCEPT_LOONGARCH_WPE                          19
#define EXCEPT_LOONGARCH_BTD                          20
#define EXCEPT_LOONGARCH_BTE                          21
#define EXCEPT_LOONGARCH_GSPR                         22
#define EXCEPT_LOONGARCH_HVC                          23
#define EXCEPT_LOONGARCH_GCXC                         24
// Maximum valid LoongArch exception.
#define MAX_LOONGARCH_EXCEPTION                       64

// LoongArch processor Interrupt types.
#define EXCEPT_LOONGARCH_INT_SIP0                     0
#define EXCEPT_LOONGARCH_INT_SIP1                     1
#define EXCEPT_LOONGARCH_INT_IP0                      2
#define EXCEPT_LOONGARCH_INT_IP1                      3
#define EXCEPT_LOONGARCH_INT_IP2                      4
#define EXCEPT_LOONGARCH_INT_IP3                      5
#define EXCEPT_LOONGARCH_INT_IP4                      6
#define EXCEPT_LOONGARCH_INT_IP5                      7
#define EXCEPT_LOONGARCH_INT_IP6                      8
#define EXCEPT_LOONGARCH_INT_IP7                      9
#define EXCEPT_LOONGARCH_INT_PMC                      10
#define EXCEPT_LOONGARCH_INT_TIMER                    11
#define EXCEPT_LOONGARCH_INT_IPI                      12
// Maximum valid LoongArch interrupt.
#define MAX_LOONGARCH_INTERRUPT                       16

//------------------------------------------------------------------------------

typedef INTN EFI_EXCEPTION_TYPE;

typedef enum _EFI_CPU_FLUSH_TYPE {
    EfiCpuFlushTypeWriteBackInvalidate,
    EfiCpuFlushTypeWriteBack,
    EfiCpuFlushTypeInvalidate,
    EfiCpuMaxFlushType
} EFI_CPU_FLUSH_TYPE;

typedef enum _EFI_CPU_INIT_TYPE {
    EfiCpuInit,
    EfiCpuMaxInitType
} EFI_CPU_INIT_TYPE;

// FXSAVE_STATE - FP / MMX / XMM registers
typedef struct _EFI_FX_SAVE_STATE_IA32 {
   UINT16                    Fcw, Fsw, Ftw;
   UINT16                    Opcode;
   UINT32                    Eip;
   UINT16                    Cs;
   UINT16                    Reserved1;
   UINT32                    DataOffset;
   UINT16                    Ds;
   UINT8                     Reserved2[10];
   UINT8                     St0Mm0[10], Reserved3[6];
   UINT8                     St1Mm1[10], Reserved4[6];
   UINT8                     St2Mm2[10], Reserved5[6];
   UINT8                     St3Mm3[10], Reserved6[6];
   UINT8                     St4Mm4[10], Reserved7[6];
   UINT8                     St5Mm5[10], Reserved8[6];
   UINT8                     St6Mm6[10], Reserved9[6];
   UINT8                     St7Mm7[10], Reserved10[6];
   UINT8                     Xmm0[16], Xmm1[16], Xmm2[16], Xmm3[16],
                             Xmm4[16], Xmm5[16], Xmm6[16], Xmm7[16];
   UINT8                     Reserved11[14 * 16];
} EFI_FX_SAVE_STATE_IA32;

// FXSAVE_STATE - FP / MMX / XMM registers
typedef struct _EFI_FX_SAVE_STATE_X64 {
   UINT16                    Fcw, Fsw, Ftw;
   UINT16                    Opcode;
   UINT64                    Rip;
   UINT64                    DataOffset;
   UINT8                     Reserved1[8];
   UINT8                     St0Mm0[10], Reserved2[6];
   UINT8                     St1Mm1[10], Reserved3[6];
   UINT8                     St2Mm2[10], Reserved4[6];
   UINT8                     St3Mm3[10], Reserved5[6];
   UINT8                     St4Mm4[10], Reserved6[6];
   UINT8                     St5Mm5[10], Reserved7[6];
   UINT8                     St6Mm6[10], Reserved8[6];
   UINT8                     St7Mm7[10], Reserved9[6];
   UINT8                     Xmm0[16], Xmm1[16], Xmm2[16], Xmm3[16],
                             Xmm4[16], Xmm5[16], Xmm6[16], Xmm7[16];
   UINT8                     Reserved11[14 * 16];
} EFI_FX_SAVE_STATE_X64;

// System context for IA-32 processors
typedef struct _EFI_SYSTEM_CONTEXT_IA32 {
   // ExceptionData is additional data pushed on the stack by
   // some types of IA-32 exceptions
   UINT32                    ExceptionData;
   EFI_FX_SAVE_STATE_IA32    FxSaveState;
   UINT32                    Dr0, Dr1, Dr2, Dr3, Dr6, Dr7;
   UINT32                    Cr0, Cr1 /* Reserved */, Cr2, Cr3, Cr4;
   UINT32                    Eflags;
   UINT32                    Ldtr, Tr;
   UINT32                    Gdtr[2], Idtr[2];
   UINT32                    Eip;
   UINT32                    Gs, Fs, Es, Ds, Cs, Ss;
   UINT32                    Edi, Esi, Ebp, Esp, Ebx, Edx, Ecx, Eax;
} EFI_SYSTEM_CONTEXT_IA32;

// System context for x64 processors
typedef struct _EFI_SYSTEM_CONTEXT_X64 {
   // ExceptionData is additional data pushed on the stack by
   // some types of x64 64-bit mode exceptions
   UINT64                    ExceptionData;   
   EFI_FX_SAVE_STATE_X64     FxSaveState;
   UINT64                    Dr0, Dr1, Dr2, Dr3, Dr6, Dr7;
   UINT64                    Cr0, Cr1 /* Reserved */, Cr2, Cr3, Cr4, Cr8;
   UINT64                    Rflags;
   UINT64                    Ldtr, Tr;
   UINT64                    Gdtr[2], Idtr[2];
   UINT64                    Rip;
   UINT64                    Gs, Fs, Es, Ds, Cs, Ss;
   UINT64                    Rdi, Rsi, Rbp, Rsp, Rbx, Rdx, Rcx, Rax;
   UINT64                    R8, R9, R10, R11, R12, R13, R14, R15;
} EFI_SYSTEM_CONTEXT_X64;

// System context for Itanium processor family
typedef struct _EFI_SYSTEM_CONTEXT_IPF {
   UINT64                    Reserved;
   UINT64                     R1,  R2,  R3,  R4,  R5,  R6,  R7,  R8,  R9, R10,
                             R11, R12, R13, R14, R15, R16, R17, R18, R19, R20,
                             R21, R22, R23, R24, R25, R26, R27, R28, R29, R30,
                             R31;
   UINT64                     F2[2],  F3[2],  F4[2],  F5[2],  F6[2],
                              F7[2],  F8[2],  F9[2], F10[2], F11[2],
                             F12[2], F13[2], F14[2], F15[2], F16[2],
                             F17[2], F18[2], F19[2], F20[2], F21[2],
                             F22[2], F23[2], F24[2], F25[2], F26[2],
                             F27[2], F28[2], F29[2], F30[2], F31[2];
   UINT64                    Pr;
   UINT64                    B0, B1, B2, B3, B4, B5, B6, B7;
   // application registers
   UINT64                    ArRsc, ArBsp, ArBspstore, ArRnat;
   UINT64                    ArFcr;
   UINT64                    ArEflag, ArCsd, ArSsd, ArCflg;
   UINT64                    ArFsr, ArFir, ArFdr;
   UINT64                    ArCcv;
   UINT64                    ArUnat;
   UINT64                    ArFpsr;
   UINT64                    ArPfs, ArLc, ArEc;
   // control registers
   UINT64                    CrDcr, CrItm, CrIva, CrPta, CrIpsr, CrIsr;
   UINT64                    CrIip, CrIfa, CrItir, CrIipa, CrIfs, CrIim;
   UINT64                    CrIha;
   // debug registers
   UINT64                    Dbr0, Dbr1, Dbr2, Dbr3, Dbr4, Dbr5, Dbr6, Dbr7;
   UINT64                    Ibr0, Ibr1, Ibr2, Ibr3, Ibr4, Ibr5, Ibr6, Ibr7;
   // virtual registers
   UINT64                    IntNat; // nat bits for R1-R31
} EFI_SYSTEM_CONTEXT_IPF;

// System context for virtual EBC processors
typedef struct _EFI_SYSTEM_CONTEXT_EBC {
    UINT64                   R0, R1, R2, R3, R4, R5, R6, R7;
    UINT64                   Flags;
    UINT64                   ControlFlags;
    UINT64                   Ip;
} EFI_SYSTEM_CONTEXT_EBC;

// ARM processor context definition
typedef struct _EFI_SYSTEM_CONTEXT_ARM {
    UINT32                   R0,  R1,  R2,  R3,  R4,  R5,  R6,  R7,
                             R8,  R9, R10, R11, R12;
    UINT32                   SP, LR, PC;
    UINT32                   CPSR, DFSR, DFAR, IFSR;
} EFI_SYSTEM_CONTEXT_ARM;

/// AARCH64 processor context definition.
typedef struct _EFI_SYSTEM_CONTEXT_AARCH64 {
    // General Purpose Registers
    UINT64                    X0,  X1,  X2,  X3,  X4,  X5,  X6,  X7,  X8,
                              X9, X10, X11, X12, X13, X14, X15, X16, X17,
                             X18, X19, X20, X21, X22, X23, X24, X25, X26,
                             X27, X28;
    UINT64                   FP; // x29 - Frame Pointer
    UINT64                   LR; // x30 - Link Register
    UINT64                   SP; // x31 - Stack Pointer
    // FP/SIMD Registers
    UINT64                    V0[2],  V1[2],  V2[2],  V3[2],  V4[2],  V5[2],
                              V6[2],  V7[2],  V8[2],  V9[2], V10[2], V11[2],
                             V12[2], V13[2], V14[2], V15[2], V16[2], V17[2],
                             V18[2], V19[2], V20[2], V21[2], V22[2], V23[2],
                             V24[2], V25[2], V26[2], V27[2], V28[2], V29[2],
                             V30[2], V31[2];
    UINT64                   ELR;       // Exception Link Register
    UINT64                   SPSR;      // Saved Processor Status Register
    UINT64                   FPSR;      // Floating Point Status Register
    UINT64                   ESR;       // Exception syndrome register
    UINT64                   FAR;       // Fault Address Register
} EFI_SYSTEM_CONTEXT_AARCH64;

// System context for RISC-V 32
typedef struct _EFI_SYSTEM_CONTEXT_RISCV32 {
    // Integer registers
    UINT32                   Zero, Ra, Sp, Gp, Tp, T0, T1, T2;
    UINT32                   S0FP, S1, A0, A1, A2, A3, A4, A5, A6, A7;
    UINT32                   S2, S3, S4, S5, S6, S7, S8, S9, S10, S11;
    UINT32                   T3, T4, T5, T6;
    // Floating registers for F, D and Q Standard Extensions
    UINT128                  Ft0, Ft1, Ft2, Ft3, Ft4, Ft5, Ft6, Ft7;
    UINT128                  Fs0, Fs1, Fa0, Fa1, Fa2, Fa3, Fa4, Fa5, Fa6, Fa7;
    UINT128                  Fs2, Fs3, Fs4, Fs5, Fs6, Fs7, Fs8, Fs9, Fs10, Fs11;
    UINT128                  Ft8, Ft9, Ft10, Ft11;
} EFI_SYSTEM_CONTEXT_RISCV32;

// System context for RISC-V 64
typedef struct _EFI_SYSTEM_CONTEXT_RISCV64 {
    // Integer registers
    UINT64                   Zero, Ra, Sp, Gp, Tp, T0, T1, T2;
    UINT64                   S0FP, S1, A0, A1, A2, A3, A4, A5, A6, A7;
    UINT64                   S2, S3, S4, S5, S6, S7, S8, S9, S10, S11;
    UINT64                   T3, T4, T5, T6;
    // Floating registers for F, D and Q Standard Extensions
    UINT128                  Ft0, Ft1, Ft2, Ft3, Ft4, Ft5, Ft6, Ft7;
    UINT128                  Fs0, Fs1, Fa0, Fa1, Fa2, Fa3, Fa4, Fa5, Fa6, Fa7;
    UINT128                  Fs2, Fs3, Fs4, Fs5, Fs6, Fs7, Fs8, Fs9, Fs10, Fs11;
    UINT128                  Ft8, Ft9, Ft10, Ft11;
} EFI_SYSTEM_CONTEXT_RISCV64;

// System context for LoongArch64 processors
typedef struct _EFI_SYSTEM_CONTEXT_LOONGARCH64 {
    UINT64                    R0,  R1,  R2,  R3,  R4,  R5,  R6,  R7,  R8,
                              R9, R10, R11, R12, R13, R14, R15, R16, R17,
                             R18, R19, R20, R21, R22, R23, R24, R25, R26,
                             R27, R28, R29, R30, R31;
    UINT64                   CRMD;  // CuRrent MoDe information
    UINT64                   PRMD;  // PRe-exception MoDe information
    UINT64                   EUEN;  // Extended component Unit ENable
    UINT64                   MISC;  // MISCellaneous controller
    UINT64                   ECFG;  // Execption ConFiGuration
    UINT64                   ESTAT; // Exeption STATus
    UINT64                   ERA;   // Exception Return Address
    UINT64                   BADV;  // BAD Virtual address
    UINT64                   BADI;  // BAD Instruction
} EFI_SYSTEM_CONTEXT_LOONGARCH64;

// Universal EFI_SYSTEM_CONTEXT definition
typedef union _EFI_SYSTEM_CONTEXT {
    EFI_SYSTEM_CONTEXT_IA32        *SystemContextIa32;
    EFI_SYSTEM_CONTEXT_X64         *SystemContextX64;
    EFI_SYSTEM_CONTEXT_IPF         *SystemContextIpf;
    EFI_SYSTEM_CONTEXT_EBC         *SystemContextEbc;
    EFI_SYSTEM_CONTEXT_ARM         *SystemContextArm;
    EFI_SYSTEM_CONTEXT_AARCH64     *SystemContextAArch64;
    EFI_SYSTEM_CONTEXT_RISCV32     *SystemContextRiscV32;
    EFI_SYSTEM_CONTEXT_RISCV64     *SystemContextRiscV64;
    EFI_SYSTEM_CONTEXT_LOONGARCH64 *SystemContextLongArch64;
} EFI_SYSTEM_CONTEXT;

struct _EFI_CPU_ARCH_PROTOCOL;
typedef struct _EFI_CPU_ARCH_PROTOCOL EFI_CPU_ARCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (*EFI_CPU_INTERRUPT_HANDLER)(IN EFI_EXCEPTION_TYPE InterruptType, IN EFI_SYSTEM_CONTEXT SystemContext);

typedef EFI_STATUS (EFIAPI *EFI_CPU_FLUSH_DATA_CACHE)(IN CONST EFI_CPU_ARCH_PROTOCOL *This, IN EFI_PHYSICAL_ADDRESS Start, IN UINT64 Length, IN EFI_CPU_FLUSH_TYPE FlushType);
typedef EFI_STATUS (EFIAPI *EFI_CPU_ENABLE_INTERRUPT)(IN CONST EFI_CPU_ARCH_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_CPU_DISABLE_INTERRUPT)(IN CONST EFI_CPU_ARCH_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_CPU_GET_INTERRUPT_STATE)(IN CONST EFI_CPU_ARCH_PROTOCOL *This, OUT BOOLEAN *State);
typedef EFI_STATUS (EFIAPI *EFI_CPU_INIT)(IN CONST EFI_CPU_ARCH_PROTOCOL *This, IN EFI_CPU_INIT_TYPE InitType);
typedef EFI_STATUS (EFIAPI *EFI_CPU_REGISTER_INTERRUPT_HANDLER)(IN CONST EFI_CPU_ARCH_PROTOCOL *This, IN EFI_EXCEPTION_TYPE InterruptType, IN EFI_CPU_INTERRUPT_HANDLER InterruptHandler);
typedef EFI_STATUS (EFIAPI *EFI_CPU_GET_TIMER_VALUE)(IN CONST EFI_CPU_ARCH_PROTOCOL *This, IN UINT32 TimerIndex, OUT UINT64 *TimerValue, OUT UINT64 *TimerPeriod OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_CPU_SET_MEMORY_ATTRIBUTES)(IN CONST EFI_CPU_ARCH_PROTOCOL *This, IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length, IN UINT64 Attributes);

//------------------------------------------------------------------------------

struct _EFI_CPU_ARCH_PROTOCOL {
    EFI_CPU_FLUSH_DATA_CACHE           FlushDataCache;
    EFI_CPU_ENABLE_INTERRUPT           EnableInterrupt;
    EFI_CPU_DISABLE_INTERRUPT          DisableInterrupt;
    EFI_CPU_GET_INTERRUPT_STATE        GetInterruptState;
    EFI_CPU_INIT                       Init;
    EFI_CPU_REGISTER_INTERRUPT_HANDLER RegisterInterruptHandler;
    EFI_CPU_GET_TIMER_VALUE            GetTimerValue;
    EFI_CPU_SET_MEMORY_ATTRIBUTES      SetMemoryAttributes;
    UINT32                             NumberOfTimers;
    UINT32                             DmaBufferAlignment;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_CPU_ARCH_PROTOCOL
//------------------------------------------------------------------------------
