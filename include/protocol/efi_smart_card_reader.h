//------------------------------------------------------------------------------
// @file
// EFI Smart Card Reader Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMART_CARD_READER_PROTOCOL
#define _H_EFI_SMART_CARD_READER_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMART_CARD_READER_PROTOCOL_GUID { 0x2A4D1ADF, 0x21DC, 0x4B81, { 0xA4, 0x2F, 0x8B, 0x8E, 0xE2, 0x38, 0x00, 0x60 } }

// Codes for access mode
#define SCARD_AM_READER                0x0001 // Exclusive access to reader
#define SCARD_AM_CARD                  0x0002 // Exclusive access to card

// Codes for card action
#define SCARD_CA_NORESET               0x0000 // Don’t reset card
#define SCARD_CA_COLDRESET             0x0001 // Perform a cold reset
#define SCARD_CA_WARMRESET             0x0002 // Perform a warm reset
#define SCARD_CA_UNPOWER               0x0003 // Power off the card
#define SCARD_CA_EJECT                 0x0004 // Eject the card

// Protocol types
#define SCARD_PROTOCOL_UNDEFINED       0x0000
#define SCARD_PROTOCOL_T0              0x0001
#define SCARD_PROTOCOL_T1              0x0002
#define SCARD_PROTOCOL_RAW             0x0004

// Codes for state type
#define SCARD_UNKNOWN                  0x0000 // state is unknown
#define SCARD_ABSENT                   0x0001 // Card is absent
#define SCARD_INACTIVE                 0x0002 // Card is present and not powered
#define SCARD_ACTIVE                   0x0003 // Card is present and powered

// Macro to generate a ControlCode & PC/SC part 10 control code
#define SCARD_CTL_CODE(code)           (0x42000000 + (code))
#define CM_IOCTL_GET_FEATURE_REQUEST   SCARD_CTL_CODE(3400)

//------------------------------------------------------------------------------

struct _EFI_SMART_CARD_READER_PROTOCOL;
typedef struct _EFI_SMART_CARD_READER_PROTOCOL EFI_SMART_CARD_READER_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_READER_CONNECT)(IN EFI_SMART_CARD_READER_PROTOCOL *This, IN UINT32 AccessMode, IN UINT32 CardAction, IN UINT32 PreferredProtocols, OUT UINT32 *ActiveProtocol);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_READER_DISCONNECT)(IN EFI_SMART_CARD_READER_PROTOCOL *This, IN UINT32 CardAction);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_READER_STATUS)(IN EFI_SMART_CARD_READER_PROTOCOL *This, OUT CHAR16 *ReaderName OPTIONAL, IN OUT UINTN *ReaderNameLength OPTIONAL, OUT UINT32 *State OPTIONAL, OUT UINT32 *CardProtocol OPTIONAL, OUT UINT8 *Atr OPTIONAL, IN OUT UINTN *AtrLength OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_READER_TRANSMIT)(IN EFI_SMART_CARD_READER_PROTOCOL *This, IN UINT8 *CAPDU, IN UINTN CAPDULength, OUT UINT8 *RAPDU, IN OUT UINTN *RAPDULength);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_READER_CONTROL)(IN EFI_SMART_CARD_READER_PROTOCOL *This, IN UINT32 ControlCode, IN UINT8 *InBuffer OPTIONAL, IN UINTN InBufferLength OPTIONAL, OUT UINT8 *OutBuffer OPTIONAL, IN OUT UINTN *OutBufferLength OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_READER_GET_ATTRIB)(IN EFI_SMART_CARD_READER_PROTOCOL *This, IN UINT32 Attrib, OUT UINT8 *OutBuffer, IN OUT UINTN *OutBufferLength);

//------------------------------------------------------------------------------

struct _EFI_SMART_CARD_READER_PROTOCOL {
    EFI_SMART_CARD_READER_CONNECT           SCardConnect;
    EFI_SMART_CARD_READER_DISCONNECT        SCardDisconnect;
    EFI_SMART_CARD_READER_STATUS            SCardStatus;
    EFI_SMART_CARD_READER_TRANSMIT          SCardTransmit;
    EFI_SMART_CARD_READER_CONTROL           SCardControl;
    EFI_SMART_CARD_READER_GET_ATTRIB        SCardGetAttrib;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMART_CARD_READER_PROTOCOL
//------------------------------------------------------------------------------
