//------------------------------------------------------------------------------
// @file
// EFI basic definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DEFS
#define _H_EFI_DEFS
//------------------------------------------------------------------------------
#include <efi_platform.h>
//------------------------------------------------------------------------------

#ifndef IN
#define IN
#endif

#ifndef OUT
#define OUT
#endif

#ifndef OPTIONAL
#define OPTIONAL
#endif

#ifndef CONST
#define CONST const
#endif

#define EFI_WORD_SIZE                       (sizeof(UINTN) * 8)

#define EFI_FALSE                           (0 == 1)
#define EFI_TRUE                            (1 == 1)

#define EFI_WARN_MASK                       0
#define EFI_WARN_PIAS_MASK                  ((UINTN)0x02 << (EFI_WORD_SIZE - 4))
#define EFI_WARN_OEM_MASK                   ((UINTN)0x04 << (EFI_WORD_SIZE - 4))
#define EFI_ERR_MASK                        ((UINTN)0x08 << (EFI_WORD_SIZE - 4))
#define EFI_ERR_PIAS_MASK                   ((UINTN)0x0A << (EFI_WORD_SIZE - 4))
#define EFI_ERR_OEM_MASK                    ((UINTN)0x0C << (EFI_WORD_SIZE - 4))

#define EFI_WARN(a)                         (a)
#define EFI_ERROR(a)                        (a & EFI_ERR_MASK)

#define EFI_ERR_DEF(a)                      (a | EFI_ERR_MASK)

#define EFI_SUCCESS                         0
#define EFI_LOAD_ERROR                      EFI_ERR_DEF(1)
#define EFI_INVALID_PARAMETER               EFI_ERR_DEF(2)
#define EFI_UNSUPPORTED                     EFI_ERR_DEF(3)
#define EFI_BAD_BUFFER_SIZE                 EFI_ERR_DEF(4)
#define EFI_BUFFER_TOO_SMALL                EFI_ERR_DEF(5)
#define EFI_NOT_READY                       EFI_ERR_DEF(6)
#define EFI_DEVICE_ERROR                    EFI_ERR_DEF(7)
#define EFI_WRITE_PROTECTED                 EFI_ERR_DEF(8)
#define EFI_OUT_OF_RESOURCES                EFI_ERR_DEF(9)
#define EFI_VOLUME_CORRUPTED                EFI_ERR_DEF(10)
#define EFI_VOLUME_FULL                     EFI_ERR_DEF(11)
#define EFI_NO_MEDIA                        EFI_ERR_DEF(12)
#define EFI_MEDIA_CHANGED                   EFI_ERR_DEF(13)
#define EFI_NOT_FOUND                       EFI_ERR_DEF(14)
#define EFI_ACCESS_DENIED                   EFI_ERR_DEF(15)
#define EFI_NO_RESPONSE                     EFI_ERR_DEF(16)
#define EFI_NO_MAPPING                      EFI_ERR_DEF(17)
#define EFI_TIMEOUT                         EFI_ERR_DEF(18)
#define EFI_NOT_STARTED                     EFI_ERR_DEF(19)
#define EFI_ALREADY_STARTED                 EFI_ERR_DEF(20)
#define EFI_ABORTED                         EFI_ERR_DEF(21)
#define EFI_ICMP_ERROR                      EFI_ERR_DEF(22)
#define EFI_TFTP_ERROR                      EFI_ERR_DEF(23)
#define EFI_PROTOCOL_ERROR                  EFI_ERR_DEF(24)
#define EFI_INCOMPATIBLE_VERSION            EFI_ERR_DEF(25)
#define EFI_SECURITY_VIOLATION              EFI_ERR_DEF(26)
#define EFI_CRC_ERROR                       EFI_ERR_DEF(27)
#define EFI_END_OF_MEDIA                    EFI_ERR_DEF(28)
#define EFI_END_OF_FILE                     EFI_ERR_DEF(31)
#define EFI_INVALID_LANGUAGE                EFI_ERR_DEF(32)
#define EFI_COMPROMISED_DATA                EFI_ERR_DEF(33)
#define EFI_IP_ADDRESS_CONFLICT             EFI_ERR_DEF(34)
#define EFI_HTTP_ERROR                      EFI_ERR_DEF(35)

#define EFI_WARN_UNKNOWN_GLYPH              1
#define EFI_WARN_DELETE_FAILURE             2
#define EFI_WARN_WRITE_FAILURE              3
#define EFI_WARN_BUFFER_TOO_SMALL           4
#define EFI_WARN_STALE_DATA                 5
#define EFI_WARN_FILE_SYSTEM                6
#define EFI_WARN_RESET_REQUIRED             7

// UDP Token Status definition
#define EFI_NETWORK_UNREACHABLE             EFI_ERR_DEF(100)
#define EFI_HOST_UNREACHABLE                EFI_ERR_DEF(101)
#define EFI_PROTOCOL_UNREACHABLE            EFI_ERR_DEF(102)
#define EFI_PORT_UNREACHABLE                EFI_ERR_DEF(103)

// TCP Token Status definition
#define EFI_CONNECTION_FIN                  EFI_ERR_DEF(104)
#define EFI_CONNECTION_RESET                EFI_ERR_DEF(105)
#define EFI_CONNECTION_REFUSED              EFI_ERR_DEF(106)

// Memory Attribute Definitions
#define EFI_MEMORY_UC                       0x0000000000000001
#define EFI_MEMORY_WC                       0x0000000000000002
#define EFI_MEMORY_WT                       0x0000000000000004
#define EFI_MEMORY_WB                       0x0000000000000008
#define EFI_MEMORY_UCE                      0x0000000000000010
#define EFI_MEMORY_WP                       0x0000000000001000
#define EFI_MEMORY_RP                       0x0000000000002000
#define EFI_MEMORY_XP                       0x0000000000004000
#define EFI_MEMORY_NV                       0x0000000000008000
#define EFI_MEMORY_MORE_RELIABLE            0x0000000000010000
#define EFI_MEMORY_RO                       0x0000000000020000
#define EFI_MEMORY_SP                       0x0000000000040000
#define EFI_MEMORY_CPU_CRYPTO               0x0000000000080000
#define EFI_MEMORY_HOT_PLUGGABLE            0x0000000000100000
#define EFI_MEMORY_RUNTIME                  0x8000000000000000
#define EFI_MEMORY_ISA_VALID                0x4000000000000000
#define EFI_MEMORY_ISA_MASK                 0x0FFFF00000000000

#define BIT0                                0x00000001
#define BIT1                                0x00000002
#define BIT2                                0x00000004
#define BIT3                                0x00000008
#define BIT4                                0x00000010
#define BIT5                                0x00000020
#define BIT6                                0x00000040
#define BIT7                                0x00000080
#define BIT8                                0x00000100
#define BIT9                                0x00000200
#define BIT10                               0x00000400
#define BIT11                               0x00000800
#define BIT12                               0x00001000
#define BIT13                               0x00002000
#define BIT14                               0x00004000
#define BIT15                               0x00008000
#define BIT16                               0x00010000
#define BIT17                               0x00020000
#define BIT18                               0x00040000
#define BIT19                               0x00080000
#define BIT20                               0x00100000
#define BIT21                               0x00200000
#define BIT22                               0x00400000
#define BIT23                               0x00800000
#define BIT24                               0x01000000
#define BIT25                               0x02000000
#define BIT26                               0x04000000
#define BIT27                               0x08000000
#define BIT28                               0x10000000
#define BIT29                               0x20000000
#define BIT30                               0x40000000
#define BIT31                               0x80000000
#define BIT32                               0x0000000100000000ull
#define BIT33                               0x0000000200000000ull
#define BIT34                               0x0000000400000000ull
#define BIT35                               0x0000000800000000ull
#define BIT36                               0x0000001000000000ull
#define BIT37                               0x0000002000000000ull
#define BIT38                               0x0000004000000000ull
#define BIT39                               0x0000008000000000ull
#define BIT40                               0x0000010000000000ull
#define BIT41                               0x0000020000000000ull
#define BIT42                               0x0000040000000000ull
#define BIT43                               0x0000080000000000ull
#define BIT44                               0x0000100000000000ull
#define BIT45                               0x0000200000000000ull
#define BIT46                               0x0000400000000000ull
#define BIT47                               0x0000800000000000ull
#define BIT48                               0x0001000000000000ull
#define BIT49                               0x0002000000000000ull
#define BIT50                               0x0004000000000000ull
#define BIT51                               0x0008000000000000ull
#define BIT52                               0x0010000000000000ull
#define BIT53                               0x0020000000000000ull
#define BIT54                               0x0040000000000000ull
#define BIT55                               0x0080000000000000ull
#define BIT56                               0x0100000000000000ull
#define BIT57                               0x0200000000000000ull
#define BIT58                               0x0400000000000000ull
#define BIT59                               0x0800000000000000ull
#define BIT60                               0x1000000000000000ull
#define BIT61                               0x2000000000000000ull
#define BIT62                               0x4000000000000000ull
#define BIT63                               0x8000000000000000ull

#define EFI_TIME_ADJUST_DAYLIGHT            0x01
#define EFI_TIME_IN_DAYLIGHT                0x02

#define EFI_UNSPECIFIED_TIMEZONE            0x07FF

#define EFI_TABLE_REVISION(Major, Minor)    ((Major << 16) | (Minor))

#define EFI_2_110_SPECIFICATION_VERSION     ((2 << 16) | (110))
#define EFI_2_100_SPECIFICATION_VERSION     ((2 << 16) | (100))
#define EFI_2_90_SPECIFICATION_VERSION      ((2 << 16) | (90))
#define EFI_2_80_SPECIFICATION_VERSION      ((2 << 16) | (80))
#define EFI_2_70_SPECIFICATION_VERSION      ((2 << 16) | (70))
#define EFI_2_60_SPECIFICATION_VERSION      ((2 << 16) | (60))
#define EFI_2_50_SPECIFICATION_VERSION      ((2 << 16) | (50))
#define EFI_2_40_SPECIFICATION_VERSION      ((2 << 16) | (40))
#define EFI_2_31_SPECIFICATION_VERSION      ((2 << 16) | (31))
#define EFI_2_30_SPECIFICATION_VERSION      ((2 << 16) | (30))
#define EFI_2_20_SPECIFICATION_VERSION      ((2 << 16) | (20))
#define EFI_2_10_SPECIFICATION_VERSION      ((2 << 16) | (10))
#define EFI_2_00_SPECIFICATION_VERSION      ((2 << 16) | (00))
#define EFI_1_10_SPECIFICATION_VERSION      ((1 << 16) | (10))
#define EFI_1_02_SPECIFICATION_VERSION      ((1 << 16) | (02))
#define EFI_SPECIFICATION_VERSION           EFI_2_110_SPECIFICATION_VERSION


typedef VOID                               *EFI_EVENT;
typedef VOID                               *EFI_HANDLE;
typedef VOID                               *EFI_HII_HANDLE;
typedef VOID                               *EFI_PORT_HANDLE;
typedef UINT64                              EFI_LBA;
typedef UINT64                              EFI_PHYSICAL_ADDRESS;
typedef UINTN                               EFI_STATUS;
typedef UINT64                              EFI_TL;
typedef UINTN                               EFI_TPL;
typedef UINT64                              EFI_VIRTUAL_ADDRESS;

typedef UINT16                              EFI_QUESTION_ID;
typedef UINT16                              EFI_IMAGE_ID;
typedef UINT16                              EFI_STRING_ID;
typedef UINT16                              EFI_FORM_ID;
typedef UINT16                              EFI_VARSTORE_ID;
typedef UINT16                              EFI_ANIMATION_ID;
typedef UINT16                              EFI_DEFAULT_ID;

typedef CHAR16                             *EFI_STRING;

typedef UINT8                               EFI_MAC_ADDRESS[32];
typedef UINT32                              EFI_IPv4_ADDRESS;
typedef UINT8                               EFI_IPv6_ADDRESS[16];

typedef enum _EFI_ALLOCATE_TYPE {
    AllocateAnyPages,
    AllocateMaxAddress,
    AllocateAddress,
    MaxAllocateType
} EFI_ALLOCATE_TYPE;

typedef enum _EFI_MEMORY_TYPE {
    EfiReservedMemoryType,
    EfiLoaderCode,
    EfiLoaderData,
    EfiBootServicesCode,
    EfiBootServicesData,
    EfiRuntimeServicesCode,
    EfiRuntimeServicesData,
    EfiConventionalMemory,
    EfiUnusableMemory,
    EfiACPIReclaimMemory,
    EfiACPIMemoryNVS,
    EfiMemoryMappedIO,
    EfiMemoryMappedIOPortSpace,
    EfiPalCode,
    EfiPersistentMemory,
    EfiMaxMemoryType
} EFI_MEMORY_TYPE;

typedef struct _EFI_GUID {
    UINT32                                  Data1;
    UINT16                                  Data2;
    UINT16                                  Data3;
    UINT8                                   Data4[8];
} EFI_GUID;

typedef struct _EFI_MEMORY_DESCRIPTOR {
    UINT32                                  Type;
    EFI_PHYSICAL_ADDRESS                    PhysicalStart;
    EFI_VIRTUAL_ADDRESS                     VirtualStart;
    UINT64                                  NumberOfPages;
    UINT64                                  Attribute;
} EFI_MEMORY_DESCRIPTOR;

typedef struct _EFI_TABLE_HEADER {
    UINT64                                  Signature;
    UINT32                                  Revision;
    UINT32                                  HeaderSize;
    UINT32                                  CRC32;
    UINT32                                  Reserved;
} EFI_TABLE_HEADER;

typedef struct _EFI_TIME {
    UINT16                                  Year;
    UINT8                                   Month;
    UINT8                                   Day;
    UINT8                                   Hour;
    UINT8                                   Minute;
    UINT8                                   Second;
    UINT8                                   Pad1;
    UINT32                                  Nanosecond;
    INT16                                   TimeZone;
    UINT8                                   Daylight;
    UINT8                                   PAD2;
} EFI_TIME;

typedef struct _EFI_TIME_CAPABILITIES {
    UINT32                                  Resolution;
    UINT32                                  Accuracy;
    BOOLEAN                                 SetsToZero;
} EFI_TIME_CAPABILITIES;

typedef union _EFI_IP_ADDRESS {
    UINT32                                  Addr[4];
    EFI_IPv4_ADDRESS                        v4;
    EFI_IPv6_ADDRESS                        v6;
} EFI_IP_ADDRESS;

typedef struct _BLUETOOTH_ADDRESS {
    UINT8                                   Address[6];
} BLUETOOTH_ADDRESS;

typedef struct _BLUETOOTH_LE_ADDRESS {
    UINT8                                   Address[6];
    UINT8                                   Type;
} BLUETOOTH_LE_ADDRESS;

typedef struct _BLUETOOTH_CLASS_OF_DEVICE {
    UINT8                                   FormatType:2;
    UINT8                                   MinorDeviceClass:6;
    UINT16                                  MajorDeviceClass:5;
    UINT16                                  MajorServiceClass:11;
} BLUETOOTH_CLASS_OF_DEVICE;

typedef struct _EFI_EXP_BASE10_DATA {
    INT16                                   Value;
    INT16                                   Exponent;
} EFI_EXP_BASE10_DATA;

struct _EFI_LIST_ENTRY;
typedef struct _EFI_LIST_ENTRY EFI_LIST_ENTRY;

struct _EFI_LIST_ENTRY {
    EFI_LIST_ENTRY          *ForwardLink;
    EFI_LIST_ENTRY          *BackLink;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DEFS
//------------------------------------------------------------------------------
