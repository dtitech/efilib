//------------------------------------------------------------------------------
// @file
// ATA/ATAPI structures and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_STD_ATAPI
#define _H_STD_ATAPI
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// ATA/ATAPI Signature equates
#define ATA_SIGNATURE                       0x0101         // defined in ACS-3
#define ATAPI_SIGNATURE                     0xEB14         // defined in ACS-3
#define ATAPI_SIGNATURE_32                  0xEB140101     // defined in ACS-3

// ATA Packet Command Code
#define ATA_CMD_IDENTIFY_DEVICE             0xA1           // defined from ATA-3

// ATA Security commands
#define ATA_CMD_SECURITY_SET_PASSWORD       0xF1           // defined in ACS-3
#define ATA_CMD_SECURITY_UNLOCK             0xF2           // defined in ACS-3
#define ATA_CMD_SECURITY_ERASE_PREPARE      0xF3           // defined in ACS-3
#define ATA_CMD_SECURITY_ERASE_UNIT         0xF4           // defined in ACS-3
#define ATA_CMD_SECURITY_FREEZE_LOCK        0xF5           // defined in ACS-3
#define ATA_CMD_SECURITY_DISABLE_PASSWORD   0xF6           // defined in ACS-3
#define ATA_SECURITY_BUFFER_LENGTH          512

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_ATA_IDENTIFY_DATA {
    UINT16                   config; ///< General Configuration
    UINT16                   obsolete_1;
    UINT16                   specific_config; ///< Specific Configuration
    UINT16                   obsolete_3;
    UINT16                   retired_4_5[2];
    UINT16                   obsolete_6;
    UINT16                   cfa_reserved_7_8[2];
    UINT16                   retired_9;
    CHAR8                    SerialNo[20]; ///< word 10~19
    UINT16                   retired_20_21[2];
    UINT16                   obsolete_22;
    CHAR8                    FirmwareVer[8]; ///< word 23~26
    CHAR8                    ModelName[40]; ///< word 27~46
    UINT16                   multi_sector_cmd_max_sct_cnt;
    UINT16                   trusted_computing_support;
    UINT16                   capabilities_49;
    UINT16                   capabilities_50;
    UINT16                   obsolete_51_52[2];
    UINT16                   field_validity;
    UINT16                   obsolete_54_58[5];
    UINT16                   multi_sector_setting;
    UINT16                   user_addressable_sectors_lo;
    UINT16                   user_addressable_sectors_hi;
    UINT16                   obsolete_62;
    UINT16                   multi_word_dma_mode;
    UINT16                   advanced_pio_modes;
    UINT16                   min_multi_word_dma_cycle_time;
    UINT16                   rec_multi_word_dma_cycle_time;
    UINT16                   min_pio_cycle_time_without_flow_control;
    UINT16                   min_pio_cycle_time_with_flow_control;
    UINT16                   reserved_69_74[6];
    UINT16                   queue_depth;
    UINT16                   reserved_76_79[4]; ///< reserved for Serial ATA
    UINT16                   major_version_no;
    UINT16                   minor_version_no;
    UINT16                   command_set_supported_82; ///< word 82
    UINT16                   command_set_supported_83; ///< word 83
    UINT16                   command_set_feature_extn; ///< word 84
    UINT16                   command_set_feature_enb_85; ///< word 85
    UINT16                   command_set_feature_enb_86; ///< word 86
    UINT16                   command_set_feature_default; ///< word 87
    UINT16                   ultra_dma_mode; ///< word 88
    UINT16                   time_for_security_erase_unit;
    UINT16                   time_for_enhanced_security_erase_unit;
    UINT16                   advanced_power_management_level;
    UINT16                   master_password_identifier;
    UINT16                   hardware_configuration_test_result;
    UINT16                   acoustic_management_value;
    UINT16                   stream_minimum_request_size;
    UINT16                   streaming_transfer_time_for_dma;
    UINT16                   streaming_access_latency_for_dma_and_pio;
    UINT16                   streaming_performance_granularity[2];///< word 98~99
    UINT16                   maximum_lba_for_48bit_addressing[4]; ///< word 100~103
    UINT16                   streaming_transfer_time_for_pio;
    UINT16                   reserved_105;
    UINT16                   phy_logic_sector_support; ///< word 106
    UINT16                   interseek_delay_for_iso7779;
    UINT16                   world_wide_name[4]; ///< word 108~111
    UINT16                   reserved_for_128bit_wwn_112_115[4];
    UINT16                   reserved_for_technical_report;
    UINT16                   logic_sector_size_lo; ///< word 117
    UINT16                   logic_sector_size_hi; ///< word 118
    UINT16                   features_and_command_sets_supported_ext; ///< word 119
    UINT16                   features_and_command_sets_enabled_ext; ///< word 120
    UINT16                   reserved_121_126[8];
    UINT16                   obsolete_127;
    UINT16                   security_status; ///< word 128
    UINT16                   vendor_specific_129_159[31];
    UINT16                   cfa_power_mode; ///< word 160
    UINT16                   reserved_for_compactflash_161_175[15];
    CHAR8                    media_serial_number[60]; ///< word 176~205
    UINT16                   sct_command_transport; ///< word 206
    UINT16                   reserved_207_208[2];
    UINT16                   alignment_logic_in_phy_blocks; ///< word 209
    UINT16                   write_read_verify_sector_count_mode3[2]; ///< word 210~211
    UINT16                   verify_sector_count_mode2[2];
    UINT16                   nv_cache_capabilities;
    UINT16                   nv_cache_size_in_logical_block_lsw; ///< word 215
    UINT16                   nv_cache_size_in_logical_block_msw; ///< word 216
    UINT16                   nv_cache_read_speed;
    UINT16                   nv_cache_write_speed;
    UINT16                   nv_cache_options; ///< word 219
    UINT16                   write_read_verify_mode; ///< word 220
    UINT16                   reserved_221;
    UINT16                   transport_major_revision_number;
    UINT16                   transport_minor_revision_number;
    UINT16                   reserved_224_233[10];
    UINT16                   min_number_per_download_microcode_mode3; ///< word 234
    UINT16                   max_number_per_download_microcode_mode3; ///< word 235
    UINT16                   reserved_236_254[19];
    UINT16                   integrity_word;
} EFI_ATA_IDENTIFY_DATA;

typedef struct _EFI_ATAPI_IDENTIFY_DATA {
    UINT16                   config; ///< General Configuration
    UINT16                   reserved_1;
    UINT16                   specific_config; ///< Specific Configuration
    UINT16                   reserved_3_9[7];
    CHAR8                    SerialNo[20]; ///< word 10~19
    UINT16                   reserved_20_22[3];
    CHAR8                    FirmwareVer[8]; ///< word 23~26
    CHAR8                    ModelName[40]; ///< word 27~46
    UINT16                   reserved_47_48[2];
    UINT16                   capabilities_49;
    UINT16                   capabilities_50;
    UINT16                   obsolete_51;
    UINT16                   reserved_52;
    UINT16                   field_validity; ///< word 53
    UINT16                   reserved_54_61[8];
    UINT16                   dma_dir;
    UINT16                   multi_word_dma_mode; ///< word 63
    UINT16                   advanced_pio_modes; ///< word 64
    UINT16                   min_multi_word_dma_cycle_time;
    UINT16                   rec_multi_word_dma_cycle_time;
    UINT16                   min_pio_cycle_time_without_flow_control;
    UINT16                   min_pio_cycle_time_with_flow_control;
    UINT16                   reserved_69_70[2];
    UINT16                   obsolete_71_72[2];
    UINT16                   reserved_73_74[2];
    UINT16                   queue_depth;
    UINT16                   reserved_76_79[4];
    UINT16                   major_version_no; ///< word 80
    UINT16                   minor_version_no; ///< word 81
    UINT16                   cmd_set_support_82;
    UINT16                   cmd_set_support_83;
    UINT16                   cmd_feature_support;
    UINT16                   cmd_feature_enable_85;
    UINT16                   cmd_feature_enable_86;
    UINT16                   cmd_feature_default;
    UINT16                   ultra_dma_select;
    UINT16                   time_required_for_sec_erase; ///< word 89
    UINT16                   time_required_for_enhanced_sec_erase; ///< word 90
    UINT16                   reserved_91;
    UINT16                   master_pwd_revison_code;
    UINT16                   hardware_reset_result; ///< word 93
    UINT16                   current_auto_acoustic_mgmt_value;
    UINT16                   reserved_95_107[13];
    UINT16                   world_wide_name[4]; ///< word 108~111
    UINT16                   reserved_for_128bit_wwn_112_115[4];
    UINT16                   reserved_116_124[9];
    UINT16                   atapi_byte_count_0_behavior; ///< word 125
    UINT16                   obsolete_126;
    UINT16                   removable_media_status_notification_support;
    UINT16                   security_status;
    UINT16                   reserved_129_160[32];
    UINT16                   cfa_reserved_161_175[15];
    UINT16                   reserved_176_254[79];
    UINT16                   integrity_word;
} EFI_ATAPI_IDENTIFY_DATA;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_STD_ATAPI
//------------------------------------------------------------------------------
