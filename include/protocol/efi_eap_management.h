//------------------------------------------------------------------------------
// @file
// EFI EAP Management Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_EAP_MANAGEMENT_PROTOCOL
#define _H_EFI_EAP_MANAGEMENT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_EAP_MANAGEMENT_PROTOCOL_GUID    { 0xBB62E663, 0x625D, 0x40B2, { 0xA0, 0x88, 0xBB, 0xE8, 0x36, 0x23, 0xA2, 0x45 } }
#define EFI_EAP_MANAGEMENT2_PROTOCOL_GUID   { 0x5E93C847, 0x456D, 0x40B3, { 0xA6, 0xB4, 0x78, 0xB0, 0xC9, 0xCF, 0x7F, 0x20 } }

#define PAE_SUPPORT_AUTHENTICATOR      0x01
#define PAE_SUPPORT_SUPPLICANT         0x02

// Definitions for ValidFieldMask
#define AUTH_PERIOD_FIELD_VALID        0x01
#define HELD_PERIOD_FIELD_VALID        0x02
#define START_PERIOD_FIELD_VALID       0x04
#define MAX_START_FIELD_VALID          0x08

//------------------------------------------------------------------------------

typedef enum _EFI_EAPOL_SUPPLICANT_PAE_STATE {
    Logoff,
    Disconnected,
    Connecting,
    Acquired,
    Authenticating,
    Held,
    Authenticated,
    MaxSupplicantPaeState
} EFI_EAPOL_SUPPLICANT_PAE_STATE;

typedef struct _EFI_EAPOL_PORT_INFO {
    EFI_PORT_HANDLE          PortNumber;
    UINT8                    ProtocolVersion;
    UINT8                    PaeCapabilities;
} EFI_EAPOL_PORT_INFO;

typedef struct _EFI_EAPOL_SUPPLICANT_PAE_CONFIGURATION {
    UINT8                    ValidFieldMask;
    UINTN                    AuthPeriod;
    UINTN                    HeldPeriod;
    UINTN                    StartPeriod;
    UINTN                    MaxStart;
} EFI_EAPOL_SUPPLICANT_PAE_CONFIGURATION;

typedef struct _EFI_EAPOL_SUPPLICANT_PAE_STATISTICS {
    UINTN                    EapolFramesReceived;
    UINTN                    EapolFramesTransmitted;
    UINTN                    EapolStartFramesTransmitted;
    UINTN                    EapolLogoffFramesTransmitted;
    UINTN                    EapRespIdFramesTransmitted;
    UINTN                    EapResponseFramesTransmitted;
    UINTN                    EapReqIdFramesReceived;
    UINTN                    EapRequestFramesReceived;
    UINTN                    InvalidEapolFramesReceived;
    UINTN                    EapLengthErrorFramesReceived;
    UINTN                    LastEapolFrameVersion;
    UINTN                    LastEapolFrameSource;
} EFI_EAPOL_SUPPLICANT_PAE_STATISTICS;

struct _EFI_EAP_MANAGEMENT_PROTOCOL;
struct _EFI_EAP_MANAGEMENT2_PROTOCOL;
typedef struct _EFI_EAP_MANAGEMENT_PROTOCOL EFI_EAP_MANAGEMENT_PROTOCOL;
typedef struct _EFI_EAP_MANAGEMENT2_PROTOCOL EFI_EAP_MANAGEMENT2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_EAP_GET_SYSTEM_CONFIGURATION)(IN EFI_EAP_MANAGEMENT_PROTOCOL *This, OUT BOOLEAN *SystemAuthControl, OUT EFI_EAPOL_PORT_INFO *PortInfo OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_EAP_SET_SYSTEM_CONFIGURATION)(IN EFI_EAP_MANAGEMENT_PROTOCOL *This, IN BOOLEAN SystemAuthControl);
typedef EFI_STATUS (EFIAPI *EFI_EAP_INITIALIZE_PORT)(IN EFI_EAP_MANAGEMENT_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_EAP_USER_LOGON)(IN EFI_EAP_MANAGEMENT_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_EAP_USER_LOGOFF)(IN EFI_EAP_MANAGEMENT_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_EAP_GET_SUPPLICANT_STATUS)(IN EFI_EAP_MANAGEMENT_PROTOCOL *This, OUT EFI_EAPOL_SUPPLICANT_PAE_STATE *CurrentState, IN OUT EFI_EAPOL_SUPPLICANT_PAE_CONFIGURATION *Configuration OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_EAP_SET_SUPPLICANT_CONFIGURATION)(IN EFI_EAP_MANAGEMENT_PROTOCOL *This, IN EFI_EAPOL_SUPPLICANT_PAE_CONFIGURATION *Configuration);
typedef EFI_STATUS (EFIAPI *EFI_EAP_GET_SUPPLICANT_STATISTICS)(IN EFI_EAP_MANAGEMENT_PROTOCOL *This, OUT EFI_EAPOL_SUPPLICANT_PAE_STATISTICS *Statistics);

typedef EFI_STATUS (EFIAPI *EFI_EAP2_GET_SYSTEM_CONFIGURATION)(IN EFI_EAP_MANAGEMENT2_PROTOCOL *This, OUT BOOLEAN *SystemAuthControl, OUT EFI_EAPOL_PORT_INFO *PortInfo OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_EAP2_SET_SYSTEM_CONFIGURATION)(IN EFI_EAP_MANAGEMENT2_PROTOCOL *This, IN BOOLEAN SystemAuthControl);
typedef EFI_STATUS (EFIAPI *EFI_EAP2_INITIALIZE_PORT)(IN EFI_EAP_MANAGEMENT2_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_EAP2_USER_LOGON)(IN EFI_EAP_MANAGEMENT2_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_EAP2_USER_LOGOFF)(IN EFI_EAP_MANAGEMENT2_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_EAP2_GET_SUPPLICANT_STATUS)(IN EFI_EAP_MANAGEMENT2_PROTOCOL *This, OUT EFI_EAPOL_SUPPLICANT_PAE_STATE *CurrentState, IN OUT EFI_EAPOL_SUPPLICANT_PAE_CONFIGURATION *Configuration OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_EAP2_SET_SUPPLICANT_CONFIGURATION)(IN EFI_EAP_MANAGEMENT2_PROTOCOL *This, IN EFI_EAPOL_SUPPLICANT_PAE_CONFIGURATION *Configuration);
typedef EFI_STATUS (EFIAPI *EFI_EAP2_GET_SUPPLICANT_STATISTICS)(IN EFI_EAP_MANAGEMENT2_PROTOCOL *This, OUT EFI_EAPOL_SUPPLICANT_PAE_STATISTICS *Statistics);
typedef EFI_STATUS (EFIAPI *EFI_EAP2_GET_KEY)(IN EFI_EAP_MANAGEMENT2_PROTOCOL *This, IN OUT UINT8 *Msk, IN OUT UINTN *MskSize, IN OUT UINT8 *Emsk, IN OUT UINT8 *EmskSize);

//------------------------------------------------------------------------------

struct _EFI_EAP_MANAGEMENT_PROTOCOL {
    EFI_EAP_GET_SYSTEM_CONFIGURATION        GetSystemConfiguration;
    EFI_EAP_SET_SYSTEM_CONFIGURATION        SetSystemConfiguration;
    EFI_EAP_INITIALIZE_PORT                 InitializePort;
    EFI_EAP_USER_LOGON                      UserLogon;
    EFI_EAP_USER_LOGOFF                     UserLogoff;
    EFI_EAP_GET_SUPPLICANT_STATUS           GetSupplicantStatus;
    EFI_EAP_SET_SUPPLICANT_CONFIGURATION    SetSupplicantConfiguration;
    EFI_EAP_GET_SUPPLICANT_STATISTICS       GetSupplicantStatistics;
};

struct _EFI_EAP_MANAGEMENT2_PROTOCOL {
    EFI_EAP2_GET_SYSTEM_CONFIGURATION       GetSystemConfiguration;
    EFI_EAP2_SET_SYSTEM_CONFIGURATION       SetSystemConfiguration;
    EFI_EAP2_INITIALIZE_PORT                InitializePort;
    EFI_EAP2_USER_LOGON                     UserLogon;
    EFI_EAP2_USER_LOGOFF                    UserLogoff;
    EFI_EAP2_GET_SUPPLICANT_STATUS          GetSupplicantStatus;
    EFI_EAP2_SET_SUPPLICANT_CONFIGURATION   SetSupplicantConfiguration;
    EFI_EAP2_GET_SUPPLICANT_STATISTICS      GetSupplicantStatistics;
    EFI_EAP2_GET_KEY                        GetKey;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_EAP_MANAGEMENT_PROTOCOL
//------------------------------------------------------------------------------
