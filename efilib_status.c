//------------------------------------------------------------------------------
// @file
// EFILIB - Status utils
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_status.h"
//------------------------------------------------------------------------------

const CHAR8 * EFI_STATUS_StrWarnT[] = {
    "EFI_SUCCESS",
    "EFI_WARN_UNKNOWN_GLYPH",
    "EFI_WARN_DELETE_FAILURE",
    "EFI_WARN_WRITE_FAILURE",
    "EFI_WARN_BUFFER_TOO_SMALL",
    "EFI_WARN_STALE_DATA",
    "EFI_WARN_FILE_SYSTEM",
    "EFI_WARN_RESET_REQUIRED",
};

const CHAR8 * EFI_STATUS_StrWarnH[] = {
    "Success",                    // EFI_SUCCESS
    "Warning Unknown Glyph",      // EFI_WARN_UNKNOWN_GLYPH
    "Warning Delete Failure",     // EFI_WARN_DELETE_FAILURE
    "Warning Write Failure",      // EFI_WARN_WRITE_FAILURE
    "Warning Buffer Too Small",   // EFI_WARN_BUFFER_TOO_SMALL
    "Warning Stale Data",         // EFI_WARN_STALE_DATA
    "Warning File System",        // EFI_WARN_FILE_SYSTEM
    "Warning Reset Required",     // EFI_WARN_RESET_REQUIRED
};

const CHAR8 * EFI_STATUS_StrErrT[] = {
    "EFI_LOAD_ERROR",
    "EFI_INVALID_PARAMETER",
    "EFI_UNSUPPORTED",
    "EFI_BAD_BUFFER_SIZE",
    "EFI_BUFFER_TOO_SMALL",
    "EFI_NOT_READY",
    "EFI_DEVICE_ERROR",
    "EFI_WRITE_PROTECTED",
    "EFI_OUT_OF_RESOURCES",
    "EFI_VOLUME_CORRUPTED",
    "EFI_VOLUME_FULL",
    "EFI_NO_MEDIA",
    "EFI_MEDIA_CHANGED",
    "EFI_NOT_FOUND",
    "EFI_ACCESS_DENIED",
    "EFI_NO_RESPONSE",
    "EFI_NO_MAPPING",
    "EFI_TIMEOUT",
    "EFI_NOT_STARTED",
    "EFI_ALREADY_STARTED",
    "EFI_ABORTED",
    "EFI_ICMP_ERROR",
    "EFI_TFTP_ERROR",
    "EFI_PROTOCOL_ERROR",
    "EFI_INCOMPATIBLE_VERSION",
    "EFI_SECURITY_VIOLATION",
    "EFI_CRC_ERROR",
    "EFI_END_OF_MEDIA",
    "EFI_ERROR_29",
    "EFI_ERROR_30",
    "EFI_END_OF_FILE",
    "EFI_INVALID_LANGUAGE",
    "EFI_COMPROMISED_DATA",
    "EFI_IP_ADDRESS_CONFLICT",
    "EFI_HTTP_ERROR"
};

const CHAR8 * EFI_STATUS_StrErrH[] = {
    "Load Error",                 // EFI_LOAD_ERROR
    "Invalid Parameter",          // EFI_INVALID_PARAMETER
    "Unsupported",                // EFI_UNSUPPORTED
    "Bad Buffer Size",            // EFI_BAD_BUFFER_SIZE
    "Buffer Too Small",           // EFI_BUFFER_TOO_SMALL
    "Not Ready",                  // EFI_NOT_READY
    "Device Error",               // EFI_DEVICE_ERROR
    "Write Protected",            // EFI_WRITE_PROTECTED
    "Out of Resources",           // EFI_OUT_OF_RESOURCES
    "Volume Corrupt",             // EFI_VOLUME_CORRUPTED
    "Volume Full",                // EFI_VOLUME_FULL
    "No Media",                   // EFI_NO_MEDIA
    "Media changed",              // EFI_MEDIA_CHANGED
    "Not Found",                  // EFI_NOT_FOUND
    "Access Denied",              // EFI_ACCESS_DENIED
    "No Response",                // EFI_NO_RESPONSE
    "No mapping",                 // EFI_NO_MAPPING
    "Time out",                   // EFI_TIMEOUT
    "Not started",                // EFI_NOT_STARTED
    "Already started",            // EFI_ALREADY_STARTED
    "Aborted",                    // EFI_ABORTED
    "ICMP Error",                 // EFI_ICMP_ERROR
    "TFTP Error",                 // EFI_TFTP_ERROR
    "Protocol Error",             // EFI_PROTOCOL_ERROR
    "Incompatible Version",       // EFI_INCOMPATIBLE_VERSION
    "Security Violation",         // EFI_SECURITY_VIOLATION
    "CRC Error",                  // EFI_CRC_ERROR
    "End of Media",               // EFI_END_OF_MEDIA
    "Reserved (29)",              // RESERVED
    "Reserved (30)",              // RESERVED
    "End of File",                // EFI_END_OF_FILE
    "Invalid Language",           // EFI_INVALID_LANGUAGE
    "Compromised Data",           // EFI_COMPROMISED_DATA
    "IP Address Conflict",        // EFI_IP_ADDRESS_CONFLICT
    "HTTP Error"                  // EFI_HTTP_ERROR
};

//------------------------------------------------------------------------------

const CHAR8 * EFIAPI _F_EFI_StatusToStrTA(const EFI_STATUS Status)
{
    if (Status & EFI_ERR_MASK)
    {
        const UINTN i_Status = Status & (~EFI_ERR_MASK);

        if ((i_Status > 0) && (i_Status <= (sizeof(EFI_STATUS_StrErrT) / sizeof(CHAR8 *))))
            return EFI_STATUS_StrErrT[i_Status - 1];

        return "EFI_UNKNOWN_ERROR";
    }
    else if (Status < (sizeof(EFI_STATUS_StrWarnT) / sizeof(CHAR8 *)))
    {
        return EFI_STATUS_StrWarnT[Status];
    }

    return "EFI_UNKNOWN_STATUS";
}

const CHAR8 * EFIAPI _F_EFI_StatusToStrHA(const EFI_STATUS Status)
{
    if (Status & EFI_ERR_MASK)
    {
        const UINTN i_Status = Status & (~EFI_ERR_MASK);

        if ((i_Status > 0) && (i_Status <= (sizeof(EFI_STATUS_StrErrH) / sizeof(CHAR8 *))))
            return EFI_STATUS_StrErrH[i_Status - 1];

        return "Unknown error";
    }
    else if (Status < (sizeof(EFI_STATUS_StrWarnH) / sizeof(CHAR8 *)))
    {
        return EFI_STATUS_StrWarnH[Status];
    }

    return "Unknown status";
}

//------------------------------------------------------------------------------
