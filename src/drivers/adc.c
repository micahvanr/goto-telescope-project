//======================================================================================//{
//  File: adc.c
//  Overview: Provides functions for initializing, configuring, and using the ADC peripheral.
//  Features:
//      List of features (should describe important functions)
//  Notes: Additional notes that user might/should want to know. (None)
//======================================================================================//}

//} Include Statements
//=========================================//{

#include "adc.h"
#include "assert_handler.h"
#include "nvic.h"
#include "rcc.h"
#include "stm32f4xx.h"
#include <stdint.h>

//======================================================================================//}
//                  Private Constants
//======================================================================================//{

//} Initialization Handler Constants
//=========================================//{

typedef enum : uint8_t {
    ADC1_INIT_NUM = 0,
    ADC2_INIT_NUM = 1,
    ADC3_INIT_NUM = 2,
} adc_init_port_num_e;

//} Misc. Constants
//=========================================//{

typedef enum : uint32_t {
    ADC_SEQ_NUM_1  = 0,
    ADC_SEQ_NUM_2  = 1,
    ADC_SEQ_NUM_3  = 2,
    ADC_SEQ_NUM_4  = 3,
    ADC_SEQ_NUM_5  = 4,
    ADC_SEQ_NUM_6  = 5,
    ADC_SEQ_NUM_7  = 6,
    ADC_SEQ_NUM_8  = 7,
    ADC_SEQ_NUM_9  = 8,
    ADC_SEQ_NUM_10 = 9,
    ADC_SEQ_NUM_11 = 10,
    ADC_SEQ_NUM_12 = 11,
    ADC_SEQ_NUM_13 = 12,
    ADC_SEQ_NUM_14 = 13,
    ADC_SEQ_NUM_15 = 14,
    ADC_SEQ_NUM_16 = 15,
} adc_seq_nums_e;

typedef enum : uint8_t {
    ADC_SEQ_REG_NUM_1 = 0,
    ADC_SEQ_REG_NUM_2 = 1,
    ADC_SEQ_REG_NUM_3 = 2,
} adc_seq_regs_e;

typedef enum : uint8_t {
    ADC_SAMPLING_TIME_REG_NUM_1 = 0,
    ADC_SAMPLING_TIME_REG_NUM_2 = 1,
} adc_sampling_time_regs_e;

typedef enum : uint32_t {
    ADC_GROUP_REGULAR,
    ADC_GROUP_INJECTED_1,
    ADC_GROUP_INJECTED_2,
    ADC_GROUP_INJECTED_3,
    ADC_GROUP_INJECTED_4,
} adc_groups_e;

typedef enum : uint32_t {
    ADC_COMMON_ADC_WIDTH = 8,
} adc_common_reg_info_e;

//========================================================//}
//          Register Constants
//========================================================//{

//} ADC Specific Constants
//=========================================//{

// clang-format off
typedef enum : uint32_t {
    ADC_SR_OVR_POS   = 5U,   // Overrun
    ADC_SR_STRT_POS  = 4U,   // Regular channel start flag
    ADC_SR_JSTRT_POS = 3U,   // Injected channel start flag
    ADC_SR_JEOC_POS  = 2U,   // Injected channel end of conversion
    ADC_SR_EOC_POS   = 1U,   // Regular channel end of conversion
    ADC_SR_AWD_POS   = 0U,   // Analog watchdog flag
} adc_sr_pos_e;

typedef enum : uint32_t {
    ADC_SR_OVR   = (1U << ADC_SR_OVR_POS),     // Overrun
    ADC_SR_STRT  = (1U << ADC_SR_STRT_POS),    // Regular channel start flag
    ADC_SR_JSTRT = (1U << ADC_SR_JSTRT_POS),   // Injected channel start flag
    ADC_SR_JEOC  = (1U << ADC_SR_JEOC_POS),    // Injected channel end of conversion
    ADC_SR_EOC   = (1U << ADC_SR_EOC_POS),     // Regular channel end of conversion
    ADC_SR_AWD   = (1U << ADC_SR_AWD_POS),     // Analog watchdog flag
} adc_sr_e;

typedef enum : uint32_t {
    ADC_SR_OVR_MASK   = 0b1U,   // 1 bit(s)
    ADC_SR_STRT_MASK  = 0b1U,   // 1 bit(s)
    ADC_SR_JSTRT_MASK = 0b1U,   // 1 bit(s)
    ADC_SR_JEOC_MASK  = 0b1U,   // 1 bit(s)
    ADC_SR_EOC_MASK   = 0b1U,   // 1 bit(s)
    ADC_SR_AWD_MASK   = 0b1U,   // 1 bit(s)
} adc_sr_mask_e;

typedef enum : uint32_t {
    ADC_CR1_OVRIE_POS   = 26U,   // Overrun interrupt enable
    ADC_CR1_RES_POS     = 24U,   // Resolution
    ADC_CR1_AWDEN_POS   = 23U,   // Analog watchdog enable on regular channels
    ADC_CR1_JAWDEN_POS  = 22U,   // Analog watchdog enable on injected channels
    ADC_CR1_DISCNUM_POS = 13U,   // Discontinuous mode channel count
    ADC_CR1_JDISCEN_POS = 12U,   // Discontinuous mode on injected channels
    ADC_CR1_DISCEN_POS  = 11U,   // Discontinuous mode on regular channels
    ADC_CR1_JAUTO_POS   = 10U,   // Automatic injected group conversion
    ADC_CR1_AWDSGL_POS  = 9U,    // Enable the watchdog on a single channel in scan mode
    ADC_CR1_SCAN_POS    = 8U,    // Scan mode
    ADC_CR1_JEOCIE_POS  = 7U,    // Interrupt enable for injected channels
    ADC_CR1_AWDIE_POS   = 6U,    // Analog watchdog interrupt enable
    ADC_CR1_EOCIE_POS   = 5U,    // Interrupt enable for EOC
    ADC_CR1_AWDCH_POS   = 0U,    // Analog watchdog channel select bits
} adc_cr1_pos_e;

typedef enum : uint32_t {
    ADC_CR1_OVRIE   = (1U << ADC_CR1_OVRIE_POS),     // Overrun interrupt enable
    ADC_CR1_RES     = (1U << ADC_CR1_RES_POS),       // Resolution
    ADC_CR1_AWDEN   = (1U << ADC_CR1_AWDEN_POS),     // Analog watchdog enable on regular channels
    ADC_CR1_JAWDEN  = (1U << ADC_CR1_JAWDEN_POS),    // Analog watchdog enable on injected channels
    ADC_CR1_DISCNUM = (1U << ADC_CR1_DISCNUM_POS),   // Discontinuous mode channel count
    ADC_CR1_JDISCEN = (1U << ADC_CR1_JDISCEN_POS),   // Discontinuous mode on injected channels
    ADC_CR1_DISCEN  = (1U << ADC_CR1_DISCEN_POS),    // Discontinuous mode on regular channels
    ADC_CR1_JAUTO   = (1U << ADC_CR1_JAUTO_POS),     // Automatic injected group conversion
    ADC_CR1_AWDSGL  = (1U << ADC_CR1_AWDSGL_POS),    // Enable the watchdog on a single channel in scan mode
    ADC_CR1_SCAN    = (1U << ADC_CR1_SCAN_POS),      // Scan mode
    ADC_CR1_JEOCIE  = (1U << ADC_CR1_JEOCIE_POS),    // Interrupt enable for injected channels
    ADC_CR1_AWDIE   = (1U << ADC_CR1_AWDIE_POS),     // Analog watchdog interrupt enable
    ADC_CR1_EOCIE   = (1U << ADC_CR1_EOCIE_POS),     // Interrupt enable for EOC
    ADC_CR1_AWDCH   = (1U << ADC_CR1_AWDCH_POS),     // Analog watchdog channel select bits
} adc_cr1_e;

typedef enum : uint32_t {
    ADC_CR1_OVRIE_MASK   = 0b1U,       // 1 bit(s)
    ADC_CR1_RES_MASK     = 0b11U,      // 2 bit(s)
    ADC_CR1_AWDEN_MASK   = 0b1U,       // 1 bit(s)
    ADC_CR1_JAWDEN_MASK  = 0b1U,       // 1 bit(s)
    ADC_CR1_DISCNUM_MASK = 0b111U,     // 3 bit(s)
    ADC_CR1_JDISCEN_MASK = 0b1U,       // 1 bit(s)
    ADC_CR1_DISCEN_MASK  = 0b1U,       // 1 bit(s)
    ADC_CR1_JAUTO_MASK   = 0b1U,       // 1 bit(s)
    ADC_CR1_AWDSGL_MASK  = 0b1U,       // 1 bit(s)
    ADC_CR1_SCAN_MASK    = 0b1U,       // 1 bit(s)
    ADC_CR1_JEOCIE_MASK  = 0b1U,       // 1 bit(s)
    ADC_CR1_AWDIE_MASK   = 0b1U,       // 1 bit(s)
    ADC_CR1_EOCIE_MASK   = 0b1U,       // 1 bit(s)
    ADC_CR1_AWDCH_MASK   = 0b11111U,   // 5 bit(s)
} adc_cr1_mask_e;

typedef enum : uint32_t {
    ADC_CR2_SWSTART_POS  = 30U,   // Start conversion of regular channels
    ADC_CR2_EXTEN_POS    = 28U,   // External trigger enable for regular channels
    ADC_CR2_EXTSEL_POS   = 24U,   // External event select for regular group
    ADC_CR2_JSWSTART_POS = 22U,   // Start conversion of injected channels
    ADC_CR2_JEXTEN_POS   = 20U,   // External trigger enable for injected channels
    ADC_CR2_JEXTSEL_POS  = 16U,   // External event select for injected group
    ADC_CR2_ALIGN_POS    = 11U,   // Data alignment
    ADC_CR2_EOCS_POS     = 10U,   // End of conversion selection
    ADC_CR2_DDS_POS      = 9U,    // DMA disable selection (for single ADC mode)
    ADC_CR2_DMA_POS      = 8U,    // Direct memory access mode (for single ADC mode)
    ADC_CR2_CONT_POS     = 1U,    // Continuous conversion
    ADC_CR2_ADON_POS     = 0U,    // A/D Converter ON / OFF
} adc_cr2_pos_e;

typedef enum : uint32_t {
    ADC_CR2_SWSTART  = (1U << ADC_CR2_SWSTART_POS),    // Start conversion of regular channels
    ADC_CR2_EXTEN    = (1U << ADC_CR2_EXTEN_POS),      // External trigger enable for regular channels
    ADC_CR2_EXTSEL   = (1U << ADC_CR2_EXTSEL_POS),     // External event select for regular group
    ADC_CR2_JSWSTART = (1U << ADC_CR2_JSWSTART_POS),   // Start conversion of injected channels
    ADC_CR2_JEXTEN   = (1U << ADC_CR2_JEXTEN_POS),     // External trigger enable for injected channels
    ADC_CR2_JEXTSEL  = (1U << ADC_CR2_JEXTSEL_POS),    // External event select for injected group
    ADC_CR2_ALIGN    = (1U << ADC_CR2_ALIGN_POS),      // Data alignment
    ADC_CR2_EOCS     = (1U << ADC_CR2_EOCS_POS),       // End of conversion selection
    ADC_CR2_DDS      = (1U << ADC_CR2_DDS_POS),        // DMA disable selection (for single ADC mode)
    ADC_CR2_DMA      = (1U << ADC_CR2_DMA_POS),        // Direct memory access mode (for single ADC mode)
    ADC_CR2_CONT     = (1U << ADC_CR2_CONT_POS),       // Continuous conversion
    ADC_CR2_ADON     = (1U << ADC_CR2_ADON_POS),       // A/D Converter ON / OFF
} adc_cr2_e;

typedef enum : uint32_t {
    ADC_CR2_SWSTART_MASK  = 0b1U,      // 1 bit(s)
    ADC_CR2_EXTEN_MASK    = 0b11U,     // 2 bit(s)
    ADC_CR2_EXTSEL_MASK   = 0b1111U,   // 4 bit(s)
    ADC_CR2_JSWSTART_MASK = 0b1U,      // 1 bit(s)
    ADC_CR2_JEXTEN_MASK   = 0b11U,     // 2 bit(s)
    ADC_CR2_JEXTSEL_MASK  = 0b1111U,   // 4 bit(s)
    ADC_CR2_ALIGN_MASK    = 0b1U,      // 1 bit(s)
    ADC_CR2_EOCS_MASK     = 0b1U,      // 1 bit(s)
    ADC_CR2_DDS_MASK      = 0b1U,      // 1 bit(s)
    ADC_CR2_DMA_MASK      = 0b1U,      // 1 bit(s)
    ADC_CR2_CONT_MASK     = 0b1U,      // 1 bit(s)
    ADC_CR2_ADON_MASK     = 0b1U,      // 1 bit(s)
} adc_cr2_mask_e;

typedef enum : uint32_t {
    ADC_SMPR1_SMPX_X_POS = 0U,   // Sample time bits
} adc_smpr1_pos_e;

typedef enum : uint32_t {
    ADC_SMPR1_SMPX_X = (1U << ADC_SMPR1_SMPX_X_POS),   // Sample time bits
} adc_smpr1_e;

typedef enum : uint32_t {
    ADC_SMPR1_SMPX_X_MASK = 0b11111111111111111111111111111111U,   // 32 bit(s)
} adc_smpr1_mask_e;

typedef enum : uint32_t {
    ADC_SMPR2_SMPX_X_POS = 0U,   // Sample time bits
} adc_smpr2_pos_e;

typedef enum : uint32_t {
    ADC_SMPR2_SMPX_X = (1U << ADC_SMPR2_SMPX_X_POS),   // Sample time bits
} adc_smpr2_e;

typedef enum : uint32_t {
    ADC_SMPR2_SMPX_X_MASK = 0b11111111111111111111111111111111U,   // 32 bit(s)
} adc_smpr2_mask_e;

typedef enum : uint32_t {
    ADC_JOFR1_JOFFSET1_POS = 0U,   // Data offset for injected channel x
} adc_jofr1_pos_e;

typedef enum : uint32_t {
    ADC_JOFR1_JOFFSET1 = (1U << ADC_JOFR1_JOFFSET1_POS),   // Data offset for injected channel x
} adc_jofr1_e;

typedef enum : uint32_t {
    ADC_JOFR1_JOFFSET1_MASK = 0b111111111111U,   // 12 bit(s)
} adc_jofr1_mask_e;

typedef enum : uint32_t {
    ADC_JOFR2_JOFFSET2_POS = 0U,   // Data offset for injected channel x
} adc_jofr2_pos_e;

typedef enum : uint32_t {
    ADC_JOFR2_JOFFSET2 = (1U << ADC_JOFR2_JOFFSET2_POS),   // Data offset for injected channel x
} adc_jofr2_e;

typedef enum : uint32_t {
    ADC_JOFR2_JOFFSET2_MASK = 0b111111111111U,   // 12 bit(s)
} adc_jofr2_mask_e;

typedef enum : uint32_t {
    ADC_JOFR3_JOFFSET3_POS = 0U,   // Data offset for injected channel x
} adc_jofr3_pos_e;

typedef enum : uint32_t {
    ADC_JOFR3_JOFFSET3 = (1U << ADC_JOFR3_JOFFSET3_POS),   // Data offset for injected channel x
} adc_jofr3_e;

typedef enum : uint32_t {
    ADC_JOFR3_JOFFSET3_MASK = 0b111111111111U,   // 12 bit(s)
} adc_jofr3_mask_e;

typedef enum : uint32_t {
    ADC_JOFR4_JOFFSET4_POS = 0U,   // Data offset for injected channel x
} adc_jofr4_pos_e;

typedef enum : uint32_t {
    ADC_JOFR4_JOFFSET4 = (1U << ADC_JOFR4_JOFFSET4_POS),   // Data offset for injected channel x
} adc_jofr4_e;

typedef enum : uint32_t {
    ADC_JOFR4_JOFFSET4_MASK = 0b111111111111U,   // 12 bit(s)
} adc_jofr4_mask_e;

typedef enum : uint32_t {
    ADC_HTR_HT_POS = 0U,   // Analog watchdog higher threshold
} adc_htr_pos_e;

typedef enum : uint32_t {
    ADC_HTR_HT = (1U << ADC_HTR_HT_POS),   // Analog watchdog higher threshold
} adc_htr_e;

typedef enum : uint32_t {
    ADC_HTR_HT_MASK = 0b111111111111U,   // 12 bit(s)
} adc_htr_mask_e;

typedef enum : uint32_t {
    ADC_LTR_LT_POS = 0U,   // Analog watchdog lower threshold
} adc_ltr_pos_e;

typedef enum : uint32_t {
    ADC_LTR_LT = (1U << ADC_LTR_LT_POS),   // Analog watchdog lower threshold
} adc_ltr_e;

typedef enum : uint32_t {
    ADC_LTR_LT_MASK = 0b111111111111U,   // 12 bit(s)
} adc_ltr_mask_e;

typedef enum : uint32_t {
    ADC_SQR1_L_POS    = 20U,   // Regular channel sequence length
    ADC_SQR1_SQ16_POS = 15U,   // 16th conversion in regular sequence
    ADC_SQR1_SQ15_POS = 10U,   // 15th conversion in regular sequence
    ADC_SQR1_SQ14_POS = 5U,    // 14th conversion in regular sequence
    ADC_SQR1_SQ13_POS = 0U,    // 13th conversion in regular sequence
} adc_sqr1_pos_e;

typedef enum : uint32_t {
    ADC_SQR1_L    = (1U << ADC_SQR1_L_POS),      // Regular channel sequence length
    ADC_SQR1_SQ16 = (1U << ADC_SQR1_SQ16_POS),   // 16th conversion in regular sequence
    ADC_SQR1_SQ15 = (1U << ADC_SQR1_SQ15_POS),   // 15th conversion in regular sequence
    ADC_SQR1_SQ14 = (1U << ADC_SQR1_SQ14_POS),   // 14th conversion in regular sequence
    ADC_SQR1_SQ13 = (1U << ADC_SQR1_SQ13_POS),   // 13th conversion in regular sequence
} adc_sqr1_e;

typedef enum : uint32_t {
    ADC_SQR1_L_MASK    = 0b1111U,    // 4 bit(s)
    ADC_SQR1_SQ16_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR1_SQ15_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR1_SQ14_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR1_SQ13_MASK = 0b11111U,   // 5 bit(s)
} adc_sqr1_mask_e;

typedef enum : uint32_t {
    ADC_SQR2_SQ12_POS = 25U,   // 12th conversion in regular sequence
    ADC_SQR2_SQ11_POS = 20U,   // 11th conversion in regular sequence
    ADC_SQR2_SQ10_POS = 15U,   // 10th conversion in regular sequence
    ADC_SQR2_SQ9_POS  = 10U,   // 9th conversion in regular sequence
    ADC_SQR2_SQ8_POS  = 5U,    // 8th conversion in regular sequence
    ADC_SQR2_SQ7_POS  = 0U,    // 7th conversion in regular sequence
} adc_sqr2_pos_e;

typedef enum : uint32_t {
    ADC_SQR2_SQ12 = (1U << ADC_SQR2_SQ12_POS),   // 12th conversion in regular sequence
    ADC_SQR2_SQ11 = (1U << ADC_SQR2_SQ11_POS),   // 11th conversion in regular sequence
    ADC_SQR2_SQ10 = (1U << ADC_SQR2_SQ10_POS),   // 10th conversion in regular sequence
    ADC_SQR2_SQ9  = (1U << ADC_SQR2_SQ9_POS),    // 9th conversion in regular sequence
    ADC_SQR2_SQ8  = (1U << ADC_SQR2_SQ8_POS),    // 8th conversion in regular sequence
    ADC_SQR2_SQ7  = (1U << ADC_SQR2_SQ7_POS),    // 7th conversion in regular sequence
} adc_sqr2_e;

typedef enum : uint32_t {
    ADC_SQR2_SQ12_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR2_SQ11_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR2_SQ10_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR2_SQ9_MASK  = 0b11111U,   // 5 bit(s)
    ADC_SQR2_SQ8_MASK  = 0b11111U,   // 5 bit(s)
    ADC_SQR2_SQ7_MASK  = 0b11111U,   // 5 bit(s)
} adc_sqr2_mask_e;

typedef enum : uint32_t {
    ADC_SQR3_SQ6_POS = 25U,   // 6th conversion in regular sequence
    ADC_SQR3_SQ5_POS = 20U,   // 5th conversion in regular sequence
    ADC_SQR3_SQ4_POS = 15U,   // 4th conversion in regular sequence
    ADC_SQR3_SQ3_POS = 10U,   // 3rd conversion in regular sequence
    ADC_SQR3_SQ2_POS = 5U,    // 2nd conversion in regular sequence
    ADC_SQR3_SQ1_POS = 0U,    // 1st conversion in regular sequence
} adc_sqr3_pos_e;

typedef enum : uint32_t {
    ADC_SQR3_SQ6 = (1U << ADC_SQR3_SQ6_POS),   // 6th conversion in regular sequence
    ADC_SQR3_SQ5 = (1U << ADC_SQR3_SQ5_POS),   // 5th conversion in regular sequence
    ADC_SQR3_SQ4 = (1U << ADC_SQR3_SQ4_POS),   // 4th conversion in regular sequence
    ADC_SQR3_SQ3 = (1U << ADC_SQR3_SQ3_POS),   // 3rd conversion in regular sequence
    ADC_SQR3_SQ2 = (1U << ADC_SQR3_SQ2_POS),   // 2nd conversion in regular sequence
    ADC_SQR3_SQ1 = (1U << ADC_SQR3_SQ1_POS),   // 1st conversion in regular sequence
} adc_sqr3_e;

typedef enum : uint32_t {
    ADC_SQR3_SQ6_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR3_SQ5_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR3_SQ4_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR3_SQ3_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR3_SQ2_MASK = 0b11111U,   // 5 bit(s)
    ADC_SQR3_SQ1_MASK = 0b11111U,   // 5 bit(s)
} adc_sqr3_mask_e;

typedef enum : uint32_t {
    ADC_JSQR_JL_POS   = 20U,   // Injected sequence length
    ADC_JSQR_JSQ4_POS = 15U,   // 4th conversion in injected sequence
    ADC_JSQR_JSQ3_POS = 10U,   // 3rd conversion in injected sequence
    ADC_JSQR_JSQ2_POS = 5U,    // 2nd conversion in injected sequence
    ADC_JSQR_JSQ1_POS = 0U,    // 1st conversion in injected sequence
} adc_jsqr_pos_e;

typedef enum : uint32_t {
    ADC_JSQR_JL   = (1U << ADC_JSQR_JL_POS),     // Injected sequence length
    ADC_JSQR_JSQ4 = (1U << ADC_JSQR_JSQ4_POS),   // 4th conversion in injected sequence
    ADC_JSQR_JSQ3 = (1U << ADC_JSQR_JSQ3_POS),   // 3rd conversion in injected sequence
    ADC_JSQR_JSQ2 = (1U << ADC_JSQR_JSQ2_POS),   // 2nd conversion in injected sequence
    ADC_JSQR_JSQ1 = (1U << ADC_JSQR_JSQ1_POS),   // 1st conversion in injected sequence
} adc_jsqr_e;

typedef enum : uint32_t {
    ADC_JSQR_JL_MASK   = 0b11U,      // 2 bit(s)
    ADC_JSQR_JSQ4_MASK = 0b11111U,   // 5 bit(s)
    ADC_JSQR_JSQ3_MASK = 0b11111U,   // 5 bit(s)
    ADC_JSQR_JSQ2_MASK = 0b11111U,   // 5 bit(s)
    ADC_JSQR_JSQ1_MASK = 0b11111U,   // 5 bit(s)
} adc_jsqr_mask_e;

typedef enum : uint32_t {
    ADC_JDR1_JDATA_POS = 0U,   // Injected data
} adc_jdr1_pos_e;

typedef enum : uint32_t {
    ADC_JDR1_JDATA = (1U << ADC_JDR1_JDATA_POS),   // Injected data
} adc_jdr1_e;

typedef enum : uint32_t {
    ADC_JDR1_JDATA_MASK = 0b1111111111111111U,   // 16 bit(s)
} adc_jdr1_mask_e;

typedef enum : uint32_t {
    ADC_JDR2_JDATA_POS = 0U,   // Injected data
} adc_jdr2_pos_e;

typedef enum : uint32_t {
    ADC_JDR2_JDATA = (1U << ADC_JDR2_JDATA_POS),   // Injected data
} adc_jdr2_e;

typedef enum : uint32_t {
    ADC_JDR2_JDATA_MASK = 0b1111111111111111U,   // 16 bit(s)
} adc_jdr2_mask_e;

typedef enum : uint32_t {
    ADC_JDR3_JDATA_POS = 0U,   // Injected data
} adc_jdr3_pos_e;

typedef enum : uint32_t {
    ADC_JDR3_JDATA = (1U << ADC_JDR3_JDATA_POS),   // Injected data
} adc_jdr3_e;

typedef enum : uint32_t {
    ADC_JDR3_JDATA_MASK = 0b1111111111111111U,   // 16 bit(s)
} adc_jdr3_mask_e;

typedef enum : uint32_t {
    ADC_JDR4_JDATA_POS = 0U,   // Injected data
} adc_jdr4_pos_e;

typedef enum : uint32_t {
    ADC_JDR4_JDATA = (1U << ADC_JDR4_JDATA_POS),   // Injected data
} adc_jdr4_e;

typedef enum : uint32_t {
    ADC_JDR4_JDATA_MASK = 0b1111111111111111U,   // 16 bit(s)
} adc_jdr4_mask_e;

typedef enum : uint32_t {
    ADC_DR_DATA_POS = 0U,   // Regular data
} adc_dr_pos_e;

typedef enum : uint32_t {
    ADC_DR_DATA = (1U << ADC_DR_DATA_POS),   // Regular data
} adc_dr_e;

typedef enum : uint32_t {
    ADC_DR_DATA_MASK = 0b1111111111111111U,   // 16 bit(s)
} adc_dr_mask_e;

//} Common ADC Constants
//=========================================//{

typedef enum : uint32_t {
    ADC_CSR_OVR3_POS   = 21U,   // Overrun flag of ADC3
    ADC_CSR_STRT3_POS  = 20U,   // Regular channel Start flag of ADC 3
    ADC_CSR_JSTRT3_POS = 19U,   // Injected channel Start flag of ADC 3
    ADC_CSR_JEOC3_POS  = 18U,   // Injected channel end of conversion of ADC 3
    ADC_CSR_EOC3_POS   = 17U,   // End of conversion of ADC 3
    ADC_CSR_AWD3_POS   = 16U,   // Analog watchdog flag of ADC 3
    ADC_CSR_OVR2_POS   = 13U,   // Overrun flag of ADC 2
    ADC_CSR_STRT2_POS  = 12U,   // Regular channel Start flag of ADC 2
    ADC_CSR_JSTRT2_POS = 11U,   // Injected channel Start flag of ADC 2
    ADC_CSR_JEOC2_POS  = 10U,   // Injected channel end of conversion of ADC 2
    ADC_CSR_EOC2_POS   = 9U,    // End of conversion of ADC 2
    ADC_CSR_AWD2_POS   = 8U,    // Analog watchdog flag of ADC 2
    ADC_CSR_OVR1_POS   = 5U,    // Overrun flag of ADC 1
    ADC_CSR_STRT1_POS  = 4U,    // Regular channel Start flag of ADC 1
    ADC_CSR_JSTRT1_POS = 3U,    // Injected channel Start flag of ADC 1
    ADC_CSR_JEOC1_POS  = 2U,    // Injected channel end of conversion of ADC 1
    ADC_CSR_EOC1_POS   = 1U,    // End of conversion of ADC 1
    ADC_CSR_AWD1_POS   = 0U,    // Analog watchdog flag of ADC 1
} adc_csr_pos_e;

typedef enum : uint32_t {
    ADC_CSR_OVR3   = (1U << ADC_CSR_OVR3_POS),     // Overrun flag of ADC3
    ADC_CSR_STRT3  = (1U << ADC_CSR_STRT3_POS),    // Regular channel Start flag of ADC 3
    ADC_CSR_JSTRT3 = (1U << ADC_CSR_JSTRT3_POS),   // Injected channel Start flag of ADC 3
    ADC_CSR_JEOC3  = (1U << ADC_CSR_JEOC3_POS),    // Injected channel end of conversion of ADC 3
    ADC_CSR_EOC3   = (1U << ADC_CSR_EOC3_POS),     // End of conversion of ADC 3
    ADC_CSR_AWD3   = (1U << ADC_CSR_AWD3_POS),     // Analog watchdog flag of ADC 3
    ADC_CSR_OVR2   = (1U << ADC_CSR_OVR2_POS),     // Overrun flag of ADC 2
    ADC_CSR_STRT2  = (1U << ADC_CSR_STRT2_POS),    // Regular channel Start flag of ADC 2
    ADC_CSR_JSTRT2 = (1U << ADC_CSR_JSTRT2_POS),   // Injected channel Start flag of ADC 2
    ADC_CSR_JEOC2  = (1U << ADC_CSR_JEOC2_POS),    // Injected channel end of conversion of ADC 2
    ADC_CSR_EOC2   = (1U << ADC_CSR_EOC2_POS),     // End of conversion of ADC 2
    ADC_CSR_AWD2   = (1U << ADC_CSR_AWD2_POS),     // Analog watchdog flag of ADC 2
    ADC_CSR_OVR1   = (1U << ADC_CSR_OVR1_POS),     // Overrun flag of ADC 1
    ADC_CSR_STRT1  = (1U << ADC_CSR_STRT1_POS),    // Regular channel Start flag of ADC 1
    ADC_CSR_JSTRT1 = (1U << ADC_CSR_JSTRT1_POS),   // Injected channel Start flag of ADC 1
    ADC_CSR_JEOC1  = (1U << ADC_CSR_JEOC1_POS),    // Injected channel end of conversion of ADC 1
    ADC_CSR_EOC1   = (1U << ADC_CSR_EOC1_POS),     // End of conversion of ADC 1
    ADC_CSR_AWD1   = (1U << ADC_CSR_AWD1_POS),     // Analog watchdog flag of ADC 1
} adc_csr_e;

typedef enum : uint32_t {
    ADC_CSR_OVR3_MASK   = 0b1U,   // 1 bit(s)
    ADC_CSR_STRT3_MASK  = 0b1U,   // 1 bit(s)
    ADC_CSR_JSTRT3_MASK = 0b1U,   // 1 bit(s)
    ADC_CSR_JEOC3_MASK  = 0b1U,   // 1 bit(s)
    ADC_CSR_EOC3_MASK   = 0b1U,   // 1 bit(s)
    ADC_CSR_AWD3_MASK   = 0b1U,   // 1 bit(s)
    ADC_CSR_OVR2_MASK   = 0b1U,   // 1 bit(s)
    ADC_CSR_STRT2_MASK  = 0b1U,   // 1 bit(s)
    ADC_CSR_JSTRT2_MASK = 0b1U,   // 1 bit(s)
    ADC_CSR_JEOC2_MASK  = 0b1U,   // 1 bit(s)
    ADC_CSR_EOC2_MASK   = 0b1U,   // 1 bit(s)
    ADC_CSR_AWD2_MASK   = 0b1U,   // 1 bit(s)
    ADC_CSR_OVR1_MASK   = 0b1U,   // 1 bit(s)
    ADC_CSR_STRT1_MASK  = 0b1U,   // 1 bit(s)
    ADC_CSR_JSTRT1_MASK = 0b1U,   // 1 bit(s)
    ADC_CSR_JEOC1_MASK  = 0b1U,   // 1 bit(s)
    ADC_CSR_EOC1_MASK   = 0b1U,   // 1 bit(s)
    ADC_CSR_AWD1_MASK   = 0b1U,   // 1 bit(s)
} adc_csr_mask_e;

typedef enum : uint32_t {
    ADC_CCR_TSVREFE_POS = 23U,   // Temperature sensor and VREFINT enable
    ADC_CCR_VBATE_POS   = 22U,   // VBAT enable
    ADC_CCR_ADCPRE_POS  = 16U,   // ADC prescaler
    ADC_CCR_DMA_POS     = 14U,   // Direct memory access mode for multi ADC mode
    ADC_CCR_DDS_POS     = 13U,   // DMA disable selection for multi-ADC mode
    ADC_CCR_DELAY_POS   = 8U,    // Delay between 2 sampling phases
    ADC_CCR_MULT_POS    = 0U,    // Multi ADC mode selection
} adc_ccr_pos_e;

typedef enum : uint32_t {
    ADC_CCR_TSVREFE = (1U << ADC_CCR_TSVREFE_POS),   // Temperature sensor and VREFINT enable
    ADC_CCR_VBATE   = (1U << ADC_CCR_VBATE_POS),     // VBAT enable
    ADC_CCR_ADCPRE  = (1U << ADC_CCR_ADCPRE_POS),    // ADC prescaler
    ADC_CCR_DMA     = (1U << ADC_CCR_DMA_POS),       // Direct memory access mode for multi ADC mode
    ADC_CCR_DDS     = (1U << ADC_CCR_DDS_POS),       // DMA disable selection for multi-ADC mode
    ADC_CCR_DELAY   = (1U << ADC_CCR_DELAY_POS),     // Delay between 2 sampling phases
    ADC_CCR_MULT    = (1U << ADC_CCR_MULT_POS),      // Multi ADC mode selection
} adc_ccr_e;

typedef enum : uint32_t {
    ADC_CCR_TSVREFE_MASK = 0b1U,       // 1 bit(s)
    ADC_CCR_VBATE_MASK   = 0b1U,       // 1 bit(s)
    ADC_CCR_ADCPRE_MASK  = 0b11U,      // 2 bit(s)
    ADC_CCR_DMA_MASK     = 0b11U,      // 2 bit(s)
    ADC_CCR_DDS_MASK     = 0b1U,       // 1 bit(s)
    ADC_CCR_DELAY_MASK   = 0b1111U,    // 4 bit(s)
    ADC_CCR_MULT_MASK    = 0b11111U,   // 5 bit(s)
} adc_ccr_mask_e;

typedef enum : uint32_t {
    ADC_CDR_DATA2_POS = 16U,   // 2nd data item of a pair of regular conversions
    ADC_CDR_DATA1_POS = 0U,    // 1st data item of a pair of regular conversions
} adc_cdr_pos_e;

typedef enum : uint32_t {
    ADC_CDR_DATA2 = (1U << ADC_CDR_DATA2_POS),   // 2nd data item of a pair of regular conversions
    ADC_CDR_DATA1 = (1U << ADC_CDR_DATA1_POS),   // 1st data item of a pair of regular conversions
} adc_cdr_e;

typedef enum : uint32_t {
    ADC_CDR_DATA2_MASK = 0b1111111111111111U,   // 16 bit(s)
    ADC_CDR_DATA1_MASK = 0b1111111111111111U,   // 16 bit(s)
} adc_cdr_mask_e;
// clang-format on

//======================================================================================//}
//                  Global Variables
//======================================================================================//{

volatile uint8_t g_adc_init_status = 0;

//======================================================================================//}
//                  Private Function Prototypes
//======================================================================================//{

static inline void assert_adc_peri_param(adc_reg_def const *const p_adcx);
static inline void assert_clk_pre_param(adc_clk_prescaler_e clk_prescaler);
static inline void assert_channel_num_param(adc_channels_e channel_num);
static inline void assert_seq_num_param(adc_seq_nums_e seq_num);
static inline void assert_sampling_time_param(adc_sampling_time_e sampling_time);
static inline void assert_resolution_param(adc_resolution_e resolution);
static inline void assert_trigger_param(adc_external_trigger_e trigger);
static inline void assert_regular_ev_trig_param(adc_regular_conversion_ev_trigger_e event_trigger);
static inline void assert_injected_ev_trig_param(adc_injected_conversion_ev_trigger_e injected_trigger);
static inline void assert_eoc_sel_param(adc_end_of_conversion_sel_e eoc_sel);
static inline void assert_regular_seq_length_param(uint8_t length);
static inline void assert_injected_seq_length_param(uint8_t length);
static inline void assert_conversion_mode_param(adc_conversion_mode_e conversion_mode);
static inline void assert_data_alignment_param(adc_data_alginment_e data_alignment);
static inline void assert_discont_channel_cnt_param(adc_discont_mode_channel_count_e dicont_channel_cnt);

static inline void set_adc_init_status(adc_reg_def const *const p_adcx);
static inline bool is_adc_init_status(adc_reg_def const *const p_adcx);

static inline uint8_t map_adc_port_to_num(adc_reg_def const *const p_adcx);
static inline adc_seq_regs_e adc_get_seq_reg_num(adc_seq_nums_e const seq_num);
static inline adc_sampling_time_regs_e adc_get_sampling_time_reg_num(adc_channels_e const channel_num);
static inline void adc_configure_regular_group(adc_reg_def *const p_adcx, adc_regular_config regular_conf);
static inline void adc_configure_injected_group(adc_reg_def *const p_adcx, adc_injected_config injected_conf);
static inline uint32_t get_conversion(adc_reg_def *const p_adcx, adc_groups_e group);

//======================================================================================//}
//                  Public Function Implementation
//======================================================================================//{

//============================================================================//{
//  Function: adc_init
//  Overview: Initialize the specified ADC peripheral according to settings in p_adc_handle.
//  Parameters:
//      p_(object)_handle: Structure with the corresponding settings to configure the ADC.
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_init(adc_handle *const p_adc_handle)
{
    set_adc_init_status(p_adc_handle->p_adcx);

    rcc_adc_toggable_clock(p_adc_handle->p_adcx, ENABLE);

    adc_set_clock_prescaler(p_adc_handle->adc_conf.clk_pre);

    adc_on_off(p_adc_handle->p_adcx, ENABLE);

    adc_set_conversion_mode(p_adc_handle->p_adcx, p_adc_handle->adc_conf.conversion_mode);

    adc_set_data_alignment(p_adc_handle->p_adcx, p_adc_handle->adc_conf.data_alignment);

    adc_togglable_scan_mode(p_adc_handle->p_adcx, p_adc_handle->adc_conf.scan);

    // Subtract 1 as we are including 0 in the channel number.
    for (uint8_t channel_num = 0; channel_num <= ADC_NUM_OF_CHANNELS - 1; channel_num++)
    {
        adc_set_channel_sampling_time(p_adc_handle->p_adcx, (adc_channels_e) channel_num,
                                      p_adc_handle->adc_conf.sampling_time[channel_num]);
    }

    adc_set_resolution(p_adc_handle->p_adcx, p_adc_handle->adc_conf.resolution);

    adc_set_end_of_conversion(p_adc_handle->p_adcx, p_adc_handle->adc_conf.eoc_sel);

    adc_configure_regular_group(p_adc_handle->p_adcx, p_adc_handle->regular_config);

    adc_configure_injected_group(p_adc_handle->p_adcx, p_adc_handle->injected_config);
}

//============================================================================//{
//  Function: adc_start_regular_conversion
//  Overview: Start regular group conversion for specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_start_regular_conversion(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    // FIX: Change to assert(x);
    is_adc_init_status(p_adcx);

    p_adcx->CR2 |= ADC_CR2_SWSTART;
}

//============================================================================//{
//  Function: adc_start_injected_conversion
//  Overview: Start injected group conversion for specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_start_injected_conversion(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    p_adcx->CR2 |= ADC_CR2_JSWSTART;
}

void adc_start_regular_conversion_it(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);
    nvic_toggable_irq(ADC_IRQ_NUM_18, ENABLE);

    p_adcx->CR2 |= ADC_CR2_SWSTART;
    p_adcx->CR1 |= ADC_CR1_EOCIE;
}

void adc_start_injected_conversion_it(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);
    nvic_toggable_irq(ADC_IRQ_NUM_18, ENABLE);

    p_adcx->CR2 |= ADC_CR2_JSWSTART;
    p_adcx->CR1 |= ADC_CR1_JEOCIE;
}

//============================================================================//{
//  Function: adc_get_x_conversion
//  Overview: Get x group conversion data for specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//  Return:
//      uint32_t: Data from specified ADC conversion register
//  Note: None
//============================================================================//}
uint32_t adc_get_regular_conversion(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    return get_conversion(p_adcx, ADC_GROUP_REGULAR);
}

uint32_t adc_get_injected_1_conversion(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    return get_conversion(p_adcx, ADC_GROUP_INJECTED_1);
}

uint32_t adc_get_injected_2_conversion(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    return get_conversion(p_adcx, ADC_GROUP_INJECTED_2);
}

uint32_t adc_get_injected_3_conversion(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    return get_conversion(p_adcx, ADC_GROUP_INJECTED_3);
}

uint32_t adc_get_injected_4_conversion(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    return get_conversion(p_adcx, ADC_GROUP_INJECTED_4);
}

//============================================================================//{
//  Function: adc_is_ready_regular_conversion
//  Overview: Check if the specified ADC's regular group has finished a conversion.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//  Return:
//      true
//      false
//  Note: None
//============================================================================//}
bool adc_is_ready_regular_conversion(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);
    uint32_t const eoc_flag = (1 << (ADC_COMMON_ADC_WIDTH * map_adc_port_to_num(p_adcx))) << ADC_CSR_EOC1_POS;

    return ADC_COMMON->CSR & eoc_flag;
}

//============================================================================//{
//  Function: adc_is_ready_injected_conversion
//  Overview: Check if the specified ADC's injected group has finished a conversion.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//  Return:
//      true
//      false
//  Note: None
//============================================================================//}
bool adc_is_ready_injected_conversion(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    return (p_adcx->SR >> ADC_SR_JEOC_POS) & ADC_SR_JEOC_MASK;
}

//============================================================================//{
//  Function: adc_clear_overrun
//  Overview: Clear the overrun status of the specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_clear_overrun(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    p_adcx->SR &= ~ADC_SR_OVR;
}

bool adc_is_overrun(adc_reg_def *const p_adcx)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    return p_adcx->SR & ADC_SR_OVR;
}

//============================================================================//{
//  Function: adc_on_off
//  Overview: Enable or disable the ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      toggle:
//          ENABLE
//          DISABLE
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_on_off(adc_reg_def *const p_adcx, togglable_e const toggle)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    switch (toggle)
    {
        case ENABLE:
            p_adcx->CR2 |= ADC_CR2_ADON;
            break;
        case DISABLE:
            p_adcx->CR2 &= ~ADC_CR2_ADON;
            break;
    }
}

//============================================================================//{
//  Function: adc_set_clock_prescaler
//  Overview: Set clock prescaler of all the ADC peripherals.
//  Parameters:
//      clk_prescaler:
//          ADC_CLK_PRE_DIV2
//          ADC_CLK_PRE_DIV4
//          ADC_CLK_PRE_DIV6
//          ADC_CLK_PRE_DIV8
//  Return:
//  Note: None
//============================================================================//}
void adc_set_clock_prescaler(adc_clk_prescaler_e const clk_prescaler)
{
    assert_clk_pre_param(clk_prescaler);

    ADC_COMMON->CCR &= ~(ADC_CCR_ADCPRE_MASK << ADC_CCR_ADCPRE_POS);
    ADC_COMMON->CCR |= clk_prescaler << ADC_CCR_ADCPRE_POS;
}

//============================================================================//{
//  Function: adc_set_regular_channel_seq
//  Overview: Set the regular channel sequence for the specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      channel_seq: Array where each index is the ADC channel to be converted.
//      The index number corresponds to its sequence number.
//          ADC_INx (0-18)
//      seq_length: Length of sequence (how many channels in the sequence).
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_set_regular_channel_seq(adc_reg_def *const p_adcx,
                                 adc_channels_e const channel_seq[ADC_MAX_REGULAR_SEQ_LENGTH], uint8_t const seq_length)
{
    assert_adc_peri_param(p_adcx);
    assert_regular_seq_length_param(seq_length);
    is_adc_init_status(p_adcx);

    adc_set_regular_seq_length(p_adcx, seq_length);

    for (uint8_t curr_seq_num = ADC_SEQ_NUM_1; curr_seq_num < seq_length; curr_seq_num++)
    {
        assert_channel_num_param(channel_seq[curr_seq_num]);
        adc_seq_regs_e const seq_reg = adc_get_seq_reg_num(curr_seq_num);

        adc_seq_nums_e const seq_num_in_reg = (curr_seq_num % ADC_NUM_SEQS_IN_EA_REG) * ADC_SEQ_BIT_WIDTH;

        p_adcx->SQR[seq_reg] &= ~(ADC_SQR3_SQ1_MASK << seq_num_in_reg);
        p_adcx->SQR[seq_reg] |= channel_seq[curr_seq_num] << seq_num_in_reg;
    }
}

//============================================================================//{
//  Function: adc_set_regular_seq_length
//  Overview: Set the sequence length for the regular group for the specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      length:
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_set_regular_seq_length(adc_reg_def *const p_adcx, uint8_t const length)
{
    assert_adc_peri_param(p_adcx);
    assert_regular_seq_length_param(length);
    is_adc_init_status(p_adcx);

    p_adcx->SQR[ADC_SEQ_REG_NUM_1] &= ~(ADC_SQR1_L_MASK << ADC_SQR1_L_POS);
    p_adcx->SQR[ADC_SEQ_REG_NUM_1] |= ((length - 1) << ADC_SQR1_L_POS);
}

//============================================================================//{
//  Function: adc_set_injected_channel_seq
//  Overview: Set the injected channel sequence for the specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      channel_seq: Array where each index is the ADC channel to be converted.
//      The index number corresponds to its sequence number.
//          ADC_INx (0-18)
//      seq_length: Length of sequence (how many channels in the sequence).
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_set_injected_channel_seq(adc_reg_def *const p_adcx,
                                  adc_channels_e const channel_seq[ADC_MAX_INJECTED_SEQ_LENGTH],
                                  uint8_t const seq_length)
{
    assert_adc_peri_param(p_adcx);
    assert_injected_seq_length_param(seq_length);
    is_adc_init_status(p_adcx);

    adc_set_injected_seq_length(p_adcx, seq_length);

    uint8_t channel_sel      = 0;
    uint8_t starting_seq_num = ADC_MAX_INJECTED_SEQ_LENGTH - seq_length;
    // Sequence is converted in ascending order. The channels must be programmed shifted to the top.
    // So sequence 4 is always programmed while the lower ones may not be.
    for (uint8_t curr_seq_num = starting_seq_num; curr_seq_num < ADC_MAX_INJECTED_SEQ_LENGTH; curr_seq_num++)
    {
        adc_seq_nums_e const seq_num_in_reg = (curr_seq_num % ADC_NUM_SEQS_IN_EA_REG) * ADC_SEQ_BIT_WIDTH;
        p_adcx->JSQR &= ~(ADC_JSQR_JSQ1_MASK << seq_num_in_reg);
        p_adcx->JSQR |= (channel_seq[channel_sel] << seq_num_in_reg);
        channel_sel++;
    }
}

//============================================================================//{
//  Function: adc_set_injected_seq_length
//  Overview: Set the sequence length for the injected group for the specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      length:
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_set_injected_seq_length(adc_reg_def *const p_adcx, uint8_t const length)
{
    assert_adc_peri_param(p_adcx);
    assert_injected_seq_length_param(length);
    is_adc_init_status(p_adcx);

    p_adcx->JSQR &= ~(ADC_JSQR_JL_MASK << ADC_JSQR_JL_POS);
    p_adcx->JSQR |= ((length - 1) << ADC_JSQR_JL_POS);
}

//============================================================================//{
//  Function: adc_set_conversion_mode
//  Overview: Set the conversion mode for the specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      conversion_mode: Whether the ADC will stop after a single conversion or
//      continuously convert.
//          ADC_CONVERSION_MODE_SINGLE
//          ADC_CONVERSION_MODE_CONTINUOUS
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_set_conversion_mode(adc_reg_def *const p_adcx, adc_conversion_mode_e const conversion_mode)
{
    assert_adc_peri_param(p_adcx);
    assert_conversion_mode_param(conversion_mode);
    is_adc_init_status(p_adcx);

    p_adcx->CR2 &= ~(ADC_CR2_CONT_MASK << ADC_CR2_CONT_POS);
    p_adcx->CR2 |= conversion_mode << ADC_CR2_CONT_POS;
}

//============================================================================//{
//  Function: adc_set_data_alignment
//  Overview: Set the data alignment for the specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      data_alignment: How data is aligned in the register.
//          ADC_DATA_ALIGNMENT_RIGHT
//          ADC_DATA_ALIGNMENT_LEFT
//  Return:
//      var type: brief overview
//          OPTIONS_x (x-x)
//  Note: None
//============================================================================//}
void adc_set_data_alignment(adc_reg_def *const p_adcx, adc_data_alginment_e const data_alignment)
{
    assert_adc_peri_param(p_adcx);
    assert_data_alignment_param(data_alignment);
    is_adc_init_status(p_adcx);

    p_adcx->CR2 &= ~(ADC_CR2_ALIGN_MASK << ADC_CR2_ALIGN_POS);
    p_adcx->CR2 |= data_alignment << ADC_CR2_ALIGN_POS;
}

//============================================================================//{
//  Function: adc_togglable_scan_mode
//  Overview: Enable or disable scan mode for specified peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      toggle:
//          ENABLE
//          DISABLE
//  Return:
//      var type: brief overview
//          OPTIONS_x (x-x)
//  Note: Scan mode enabled will cause the ADC to scan through the regular or injected
//      group. After one conversion, it will move to the next channel in the sequence
//      and convert that one.
//============================================================================//}
void adc_togglable_scan_mode(adc_reg_def *const p_adcx, togglable_e const toggle)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);

    switch (toggle)
    {
        case ENABLE:
            p_adcx->CR1 |= ADC_CR1_SCAN;
            break;
        case DISABLE:
            p_adcx->CR1 &= ~ADC_CR1_SCAN;
            break;
    }
}

//============================================================================//{
//  Function: adc_set_regular_discont
//  Overview: Set the discontinuous mode for the regular group for specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      discont_channel_cnt:
//          ADC_DISCONT_CHANNEL_COUNT_x (1-8)
//  Return:
//      None
//  Note: Discontinuous mode enabled makes it to where the end of conversion (EOC) flag is set at the end
//      of n conversions. Grouping conversions into n size groups.
//      n = discont_channel_cnt
//============================================================================//}
void adc_set_regular_discont(adc_reg_def *const p_adcx, adc_discont_mode_channel_count_e discont_channel_cnt,
                             togglable_e toggle)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);
    assert_discont_channel_cnt_param(discont_channel_cnt);

    if (DISABLE == toggle)
    {
        p_adcx->CR1 &= ~ADC_CR1_DISCEN;
    }
    else
    {
        p_adcx->CR1 &= ~ADC_CR1_DISCEN;
        p_adcx->CR1 |= ADC_CR1_DISCEN;

        p_adcx->CR1 &= ADC_CR1_DISCNUM_MASK << ADC_CR1_DISCNUM_POS;
        p_adcx->CR1 |= discont_channel_cnt << ADC_CR1_DISCNUM_POS;
    }
}

//============================================================================//{
//  Function: adc_set_injected_discont
//  Overview: Set the discontinuous mode for the injected group for specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      discont_channel_cnt:
//          ADC_DISCONT_CHANNEL_COUNT_x (1-8)
//  Return:
//      None
//  Note: Discontinuous mode enabled makes it to where the end of conversion (EOC) flag is set at the end
//      of n conversions. Grouping conversions into n size groups.
//      n = discont_channel_cnt
//============================================================================//}
void adc_set_injected_discont(adc_reg_def *const p_adcx, adc_discont_mode_channel_count_e discont_channel_cnt,
                              togglable_e toggle)
{
    assert_adc_peri_param(p_adcx);
    is_adc_init_status(p_adcx);
    assert_discont_channel_cnt_param(discont_channel_cnt);

    if (DISABLE == toggle)
    {
        p_adcx->CR1 &= ~ADC_CR1_JDISCEN;
    }
    else
    {
        p_adcx->CR1 &= ~ADC_CR1_JDISCEN;
        p_adcx->CR1 |= ADC_CR1_JDISCEN;

        p_adcx->CR1 &= ADC_CR1_DISCNUM_MASK << ADC_CR1_DISCNUM_POS;
        p_adcx->CR1 |= discont_channel_cnt << ADC_CR1_DISCNUM_POS;
    }
}

//============================================================================//{
//  Function: adc_set_channel_sampling_time
//  Overview: Set the specified channel's sampling time in the specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      channel: Channel to be set
//          ADC_INx (0-18)
//      sampling_time: Lower cycle = less time to get capacitor up to voltage but faster.
//      Higher cycle vice versa
//          ADC_SAMPLING_TIME_3_CYCLES
//          ADC_SAMPLING_TIME_15_CYCLES
//          ADC_SAMPLING_TIME_28_CYCLES
//          ADC_SAMPLING_TIME_56_CYCLES
//          ADC_SAMPLING_TIME_84_CYCLES
//          ADC_SAMPLING_TIME_112_CYCLES
//          ADC_SAMPLING_TIME_144_CYCLES
//          ADC_SAMPLING_TIME_480_CYCLES
//  Return:
//      None
//  Note: Sampling time should be set with trial and error. Ensure sampling time is high
//      enough to get reliable conversion.
//============================================================================//}
void adc_set_channel_sampling_time(adc_reg_def *const p_adcx, adc_channels_e const channel,
                                   adc_sampling_time_e const sampling_time)
{
    assert_adc_peri_param(p_adcx);
    assert_channel_num_param(channel);
    assert_sampling_time_param(sampling_time);
    is_adc_init_status(p_adcx);

    adc_sampling_time_regs_e const sampling_time_reg_num = adc_get_sampling_time_reg_num(channel);

    // "channel % 10" because 10 channels in first sample register.
    adc_channels_e const channel_num_in_reg = (channel % 10) * ADC_SAMPLING_TIME_BIT_WIDTH;

    p_adcx->SMPR[sampling_time_reg_num] &= ~(ADC_SMPR1_SMPX_X_MASK << channel_num_in_reg);
    p_adcx->SMPR[sampling_time_reg_num] |= sampling_time << channel_num_in_reg;
}

//============================================================================//{
//  Function: adc_set_regular_conversion_trig
//  Overview: Set regular conversion external trigger for specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      trigger:
//          ADC_EXTERNAL_TRIGGER_DISABLED
//          ADC_EXTERNAL_TRIGGER_RISING
//          ADC_EXTERNAL_TRIGGER_FALLING
//          ADC_EXTERNAL_TRIGGER_RISING_FALLING
//      event_trigger:
//          ADC_REGULAR_EV_TRIG_TIMER1_CC1_EV
//          ADC_REGULAR_EV_TRIG_TIMER1_CC2_EV
//          ADC_REGULAR_EV_TRIG_TIMER1_CC3_EV
//          ADC_REGULAR_EV_TRIG_TIMER2_CC2_EV
//          ADC_REGULAR_EV_TRIG_TIMER2_CC3_EV
//          ADC_REGULAR_EV_TRIG_TIMER2_CC4_EV
//          ADC_REGULAR_EV_TRIG_TIMER2_TRGO_EV
//          ADC_REGULAR_EV_TRIG_TIMER3_CC1_EV
//          ADC_REGULAR_EV_TRIG_TIMER3_TRGO_EV
//          ADC_REGULAR_EV_TRIG_TIMER4_CC4_EV
//          ADC_REGULAR_EV_TRIG_TIMER5_CC1_EV
//          ADC_REGULAR_EV_TRIG_TIMER5_CC2_EV
//          ADC_REGULAR_EV_TRIG_TIMER5_CC3_EV
//          ADC_REGULAR_EV_TRIG_TIMER8_CC1_EV
//          ADC_REGULAR_EV_TRIG_TIMER8_TRGO_EV
//          ADC_REGULAR_EV_TRIG_EXTI_LINE_NUM_11
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_set_regular_conversion_trig(adc_reg_def *const p_adcx, adc_external_trigger_e const trigger,
                                     adc_regular_conversion_ev_trigger_e const event_trigger)
{
    assert_adc_peri_param(p_adcx);
    assert_trigger_param(trigger);
    assert_regular_ev_trig_param(event_trigger);
    is_adc_init_status(p_adcx);

    p_adcx->CR2 &= ~(ADC_CR2_EXTEN_MASK << ADC_CR2_EXTEN_POS);
    p_adcx->CR2 |= trigger << ADC_CR2_EXTEN_POS;

    p_adcx->CR2 &= ~(ADC_CR2_EXTSEL_MASK << ADC_CR2_EXTSEL_POS);
    p_adcx->CR2 |= event_trigger << ADC_CR2_EXTSEL_POS;
}

//============================================================================//{
//  Function: adc_set_injected_conversion_trig
//  Overview: Set injected conversion external trigger for specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      trigger:
//          ADC_EXTERNAL_TRIGGER_DISABLED
//          ADC_EXTERNAL_TRIGGER_RISING
//          ADC_EXTERNAL_TRIGGER_FALLING
//          ADC_EXTERNAL_TRIGGER_RISING_FALLING
//      event_trigger:
//          ADC_INJECTED_EV_TRIG_TIMER1_CC4_EV
//          ADC_INJECTED_EV_TRIG_TIMER1_TRGO_EV
//          ADC_INJECTED_EV_TRIG_TIMER2_CC1_EV
//          ADC_INJECTED_EV_TRIG_TIMER2_TRGO_EV
//          ADC_INJECTED_EV_TRIG_TIMER3_CC2_EV
//          ADC_INJECTED_EV_TRIG_TIMER3_CC4_EV
//          ADC_INJECTED_EV_TRIG_TIMER4_CC1_EV
//          ADC_INJECTED_EV_TRIG_TIMER4_CC2_EV
//          ADC_INJECTED_EV_TRIG_TIMER4_CC3_EV
//          ADC_INJECTED_EV_TRIG_TIMER4_TRGO_EV
//          ADC_INJECTED_EV_TRIG_TIMER5_CC4_EV
//          ADC_INJECTED_EV_TRIG_TIMER5_TRGO_EV
//          ADC_INJECTED_EV_TRIG_TIMER8_CC2_EV
//          ADC_INJECTED_EV_TRIG_TIMER8_CC3_EV
//          ADC_INJECTED_EV_TRIG_TIMER8_CC4_EV
//          ADC_INJECTED_EV_TRIG_EXTI_LINE_NUM_15
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_set_injected_conversion_trig(adc_reg_def *const p_adcx, adc_external_trigger_e const trigger,
                                      adc_injected_conversion_ev_trigger_e const event_trigger)
{
    assert_adc_peri_param(p_adcx);
    assert_trigger_param(trigger);
    assert_injected_ev_trig_param(event_trigger);
    is_adc_init_status(p_adcx);

    p_adcx->CR2 &= ~(ADC_CR2_JEXTEN_MASK << ADC_CR2_JEXTEN_POS);
    p_adcx->CR2 |= trigger << ADC_CR2_JEXTEN_POS;

    p_adcx->CR2 &= ~(ADC_CR2_JEXTSEL_MASK << ADC_CR2_JEXTSEL_POS);
    p_adcx->CR2 |= event_trigger << ADC_CR2_JEXTSEL_POS;
}

//============================================================================//{
//  Function: adc_set_resolution
//  Overview: Set bit resolution for specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      resolution: Lower resolution = higher speed, higher resolution = lower speed
//          ADC_RESOLUTION_12_BIT
//          ADC_RESOLUTION_10_BIT
//          ADC_RESOLUTION_8_BIT
//          ADC_RESOLUTION_6_BIT
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_set_resolution(adc_reg_def *const p_adcx, adc_resolution_e const resolution)
{
    assert_adc_peri_param(p_adcx);
    assert_resolution_param(resolution);
    is_adc_init_status(p_adcx);

    p_adcx->CR1 &= ~(ADC_CR1_RES_MASK << ADC_CR1_RES_POS);
    p_adcx->CR1 |= resolution << ADC_CR1_RES_POS;
}

//============================================================================//{
//  Function: adc_set_end_of_conversion
//  Overview: Set end of conversion trigger for specified ADC peripheral.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//      eoc_sel: Where the EOC flag is triggered.
//          ADC_EOC_SEL_SEQUENCE: Flag is set at end of sequence.
//          ADC_EOC_SEL_EACH: Flag is set at end of each conversion.
//  Return:
//      None
//  Note: None
//============================================================================//}
void adc_set_end_of_conversion(adc_reg_def *const p_adcx, adc_end_of_conversion_sel_e const eoc_sel)
{
    assert_adc_peri_param(p_adcx);
    assert_eoc_sel_param(eoc_sel);
    is_adc_init_status(p_adcx);

    p_adcx->CR2 &= ~ADC_CR2_EOCS;
    p_adcx->CR2 |= eoc_sel << ADC_CR2_EOCS_POS;
}

//============================================================================//{
//  Function: adc_it_handler
//  Overview: Handle the specified ADC's interrupts.
//  Parameters:
//      p_adcx: ADC register structure macro.
//          ADCx (1-3)
//  Return:
//      None
//  Note: This function should be called by the applications IT handler.
//============================================================================//}
void adc_it_handler(adc_reg_def *const p_adcx)
{
    uint32_t const adc_specific_status_reg = ADC_COMMON->CSR;

    uint32_t const overrun_flag     = (1 << (ADC_COMMON_ADC_WIDTH * map_adc_port_to_num(p_adcx))) << ADC_CSR_OVR1_POS;
    bool const is_overrun_triggered = adc_specific_status_reg & overrun_flag;
    if (is_overrun_triggered)
    {
        adc_callback(p_adcx, ADC_CALLBACK_EV_OVERRUN);
        p_adcx->SR &= ~ADC_SR_OVR;
    }

    uint32_t const regular_eoc_flag = (1 << (ADC_COMMON_ADC_WIDTH * map_adc_port_to_num(p_adcx))) << ADC_CSR_EOC1_POS;
    bool const is_regular_eoc_triggered = adc_specific_status_reg & regular_eoc_flag;
    if (is_regular_eoc_triggered)
    {
        adc_callback(p_adcx, ADC_CALLBACK_EV_REGULAR_EOC);
        p_adcx->SR &= ~ADC_SR_EOC;
    }

    uint32_t const injected_eoc_flag = (1 << (ADC_COMMON_ADC_WIDTH * map_adc_port_to_num(p_adcx))) << ADC_CSR_JEOC1_POS;
    bool const is_injected_eoc_triggered = adc_specific_status_reg & injected_eoc_flag;
    if (is_injected_eoc_triggered)
    {
        adc_callback(p_adcx, ADC_CALLBACK_EV_INJECTED_EOC);
        p_adcx->SR &= ~ADC_SR_JEOC;
    }
}

//======================================================================================//}
//                  Private Function Implementation
//======================================================================================//{

static inline void assert_adc_peri_param(adc_reg_def const *const p_adcx)
{
    ASSERT((ADC1 == p_adcx) || (ADC2 == p_adcx) || (ADC3 == p_adcx));
}

static inline void assert_clk_pre_param(adc_clk_prescaler_e const clk_prescaler)
{
    ASSERT((ADC_CLK_PRE_DIV2 == clk_prescaler) || (ADC_CLK_PRE_DIV4 == clk_prescaler)
           || (ADC_CLK_PRE_DIV6 == clk_prescaler) || (ADC_CLK_PRE_DIV8 == clk_prescaler));
}

static inline void assert_channel_num_param(adc_channels_e const channel_num)
{
    ASSERT((ADC_IN0 <= channel_num) || (ADC_IN18 >= channel_num));
}

static inline void assert_seq_num_param(adc_seq_nums_e const seq_num)
{
    ASSERT((ADC_SEQ_NUM_1 <= seq_num) || (ADC_SEQ_NUM_16 >= seq_num));
}

static inline void assert_sampling_time_param(adc_sampling_time_e const sampling_time)
{
    ASSERT((ADC_SAMPLING_TIME_3_CYCLES == sampling_time) || (ADC_SAMPLING_TIME_15_CYCLES == sampling_time)
           || (ADC_SAMPLING_TIME_28_CYCLES == sampling_time) || (ADC_SAMPLING_TIME_56_CYCLES == sampling_time)
           || (ADC_SAMPLING_TIME_84_CYCLES == sampling_time) || (ADC_SAMPLING_TIME_112_CYCLES == sampling_time)
           || (ADC_SAMPLING_TIME_144_CYCLES == sampling_time) || (ADC_SAMPLING_TIME_480_CYCLES == sampling_time));
}

static inline void assert_resolution_param(adc_resolution_e const resolution)
{
    ASSERT((ADC_RESOLUTION_12_BIT == resolution) || (ADC_RESOLUTION_10_BIT == resolution)
           || (ADC_RESOLUTION_8_BIT == resolution) || (ADC_RESOLUTION_6_BIT == resolution)

    );
}

static inline void assert_trigger_param(adc_external_trigger_e const trigger)
{
    ASSERT((ADC_EXTERNAL_TRIGGER_DISABLED == trigger) || (ADC_EXTERNAL_TRIGGER_RISING == trigger)
           || (ADC_EXTERNAL_TRIGGER_FALLING == trigger) || (ADC_EXTERNAL_TRIGGER_RISING_FALLING == trigger));
}

static inline void assert_regular_ev_trig_param(adc_regular_conversion_ev_trigger_e const event_trigger)
{
    ASSERT(
        (ADC_REGULAR_EV_TRIG_TIMER1_CC1_EV == event_trigger) || (ADC_REGULAR_EV_TRIG_TIMER1_CC2_EV == event_trigger)
        || (ADC_REGULAR_EV_TRIG_TIMER1_CC3_EV == event_trigger) || (ADC_REGULAR_EV_TRIG_TIMER2_CC2_EV == event_trigger)
        || (ADC_REGULAR_EV_TRIG_TIMER2_CC3_EV == event_trigger) || (ADC_REGULAR_EV_TRIG_TIMER2_CC4_EV == event_trigger)
        || (ADC_REGULAR_EV_TRIG_TIMER2_TRGO_EV == event_trigger) || (ADC_REGULAR_EV_TRIG_TIMER3_CC1_EV == event_trigger)
        || (ADC_REGULAR_EV_TRIG_TIMER3_TRGO_EV == event_trigger) || (ADC_REGULAR_EV_TRIG_TIMER4_CC4_EV == event_trigger)
        || (ADC_REGULAR_EV_TRIG_TIMER5_CC1_EV == event_trigger) || (ADC_REGULAR_EV_TRIG_TIMER5_CC2_EV == event_trigger)
        || (ADC_REGULAR_EV_TRIG_TIMER5_CC3_EV == event_trigger) || (ADC_REGULAR_EV_TRIG_TIMER8_CC1_EV == event_trigger)
        || (ADC_REGULAR_EV_TRIG_TIMER8_TRGO_EV == event_trigger)
        || (ADC_REGULAR_EV_TRIG_EXTI_LINE_NUM_11 == event_trigger)

    );
}

static inline void assert_injected_ev_trig_param(adc_injected_conversion_ev_trigger_e const injected_trigger)
{
    ASSERT((ADC_INJECTED_EV_TRIG_TIMER1_CC4_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER1_TRGO_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER2_CC1_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER2_TRGO_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER3_CC2_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER3_CC4_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER4_CC1_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER4_CC2_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER4_CC3_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER4_TRGO_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER5_CC4_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER5_TRGO_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER8_CC2_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER8_CC3_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_TIMER8_CC4_EV == injected_trigger)
           || (ADC_INJECTED_EV_TRIG_EXTI_LINE_NUM_15 == injected_trigger));
}

static inline void assert_eoc_sel_param(adc_end_of_conversion_sel_e const eoc_sel)
{
    ASSERT((ADC_EOC_SEL_SEQUENCE == eoc_sel) || (ADC_EOC_SEL_EACH == eoc_sel));
}

static inline void assert_regular_seq_length_param(uint8_t const length)
{
    ASSERT(ADC_MAX_REGULAR_SEQ_LENGTH >= length);
}

static inline void assert_injected_seq_length_param(uint8_t const length)
{
    ASSERT(ADC_MAX_INJECTED_SEQ_LENGTH >= length);
}

static inline void assert_conversion_mode_param(adc_conversion_mode_e const conversion_mode)
{
    ASSERT((ADC_CONVERSION_MODE_SINGLE == conversion_mode) || (ADC_CONVERSION_MODE_CONTINUOUS == conversion_mode));
}

static inline void assert_data_alignment_param(adc_data_alginment_e const data_alignment)
{
    ASSERT((ADC_DATA_ALIGNMENT_RIGHT == data_alignment) || (ADC_DATA_ALIGNMENT_LEFT == data_alignment));
}

static inline void assert_discont_channel_cnt_param(adc_discont_mode_channel_count_e discont_channel_cnt)
{
    ASSERT(
        (ADC_DISCONT_CHANNEL_COUNT_1 == discont_channel_cnt) || (ADC_DISCONT_CHANNEL_COUNT_2 == discont_channel_cnt)
        || (ADC_DISCONT_CHANNEL_COUNT_3 == discont_channel_cnt) || (ADC_DISCONT_CHANNEL_COUNT_4 == discont_channel_cnt)
        || (ADC_DISCONT_CHANNEL_COUNT_5 == discont_channel_cnt) || (ADC_DISCONT_CHANNEL_COUNT_6 == discont_channel_cnt)
        || (ADC_DISCONT_CHANNEL_COUNT_7 == discont_channel_cnt)
        || (ADC_DISCONT_CHANNEL_COUNT_8 == discont_channel_cnt));
}

static inline void set_adc_init_status(adc_reg_def const *const p_adcx)
{
    g_adc_init_status |= (1 << map_adc_port_to_num(p_adcx));
}

static inline bool is_adc_init_status(adc_reg_def const *const p_adcx)
{
    return (1 & (g_adc_init_status >> map_adc_port_to_num(p_adcx)));
}

static inline uint8_t map_adc_port_to_num(adc_reg_def const *const p_adcx)
{
    uint8_t mapped_num = 0;

    if (ADC1 == p_adcx)
    {
        mapped_num = ADC1_INIT_NUM;
    }
    else if (ADC2 == p_adcx)
    {
        mapped_num = ADC2_INIT_NUM;
    }
    else if (ADC3 == p_adcx)
    {
        mapped_num = ADC3_INIT_NUM;
    }
    return mapped_num;
}

static inline adc_seq_regs_e adc_get_seq_reg_num(adc_seq_nums_e const seq_num)
{
    assert_seq_num_param(seq_num);

    adc_seq_regs_e seq_reg_num = 0;

    if (seq_num >= ADC_SEQ_NUM_13)
    {
        seq_reg_num = ADC_SEQ_REG_NUM_1;
    }
    else if (seq_num >= ADC_SEQ_NUM_7)
    {
        seq_reg_num = ADC_SEQ_REG_NUM_2;
    }
    else
    {
        seq_reg_num = ADC_SEQ_REG_NUM_3;
    }
    return seq_reg_num;
}

static inline adc_sampling_time_regs_e adc_get_sampling_time_reg_num(adc_channels_e const channel_num)
{
    assert_channel_num_param(channel_num);

    adc_sampling_time_regs_e sampling_time_reg_num = 0;

    if (channel_num >= ADC_IN10)
    {
        sampling_time_reg_num = ADC_SAMPLING_TIME_REG_NUM_1;
    }
    else
    {
        sampling_time_reg_num = ADC_SAMPLING_TIME_REG_NUM_2;
    }
    return sampling_time_reg_num;
}

static inline void adc_configure_regular_group(adc_reg_def *const p_adcx, adc_regular_config const regular_conf)
{
    is_adc_init_status(p_adcx);

    if (regular_conf.regular_channel_length != 0)
    {
        adc_set_regular_channel_seq(p_adcx, regular_conf.regular_channel_seq, regular_conf.regular_channel_length);
    }

    adc_set_regular_discont(p_adcx, regular_conf.regular_discont, regular_conf.discont_mode);

    adc_set_regular_conversion_trig(p_adcx, regular_conf.regular_external_trig_en, regular_conf.regular_external_ev);
}

static inline void adc_configure_injected_group(adc_reg_def *const p_adcx, adc_injected_config const injected_conf)
{
    is_adc_init_status(p_adcx);

    if (injected_conf.injected_channel_length != 0)
    {
        adc_set_injected_channel_seq(p_adcx, injected_conf.injected_channel_seq, injected_conf.injected_channel_length);
    }

    adc_set_injected_discont(p_adcx, injected_conf.injected_discont, injected_conf.discont_mode);

    adc_set_injected_conversion_trig(p_adcx, injected_conf.injected_external_trig_en,
                                     injected_conf.injected_external_en);
}

static inline uint32_t get_conversion(adc_reg_def *const p_adcx, adc_groups_e const group)
{
    p_adcx->SR &= ~ADC_SR_OVR;

    uint32_t const adc_cr1 = p_adcx->CR1;
    uint32_t const adc_cr2 = p_adcx->CR2;

    adc_resolution_e resolution    = (adc_cr1 >> ADC_CR1_RES_POS) & ADC_CR1_RES_MASK;
    adc_data_alginment_e alignment = (adc_cr2 >> ADC_CR2_ALIGN_POS) & ADC_CR2_ALIGN_MASK;

    // Indicies correspond to [12-bit, 10-bit, 8-bit, 6-bit] resolution.
    uint32_t bit_mask_per_resolution[] = {0b111111111111, 0b1111111111, 0b11111111, 0b111111};
    // 6-bit resolution is shift by 2 because it is aligned on a byte basis instead of half-word basis
    // as others are.
    uint32_t left_bit_shift_per_resolution[] = {4, 6, 8, 2};

    uint32_t data = 0;
    switch (group)
    {
        case ADC_GROUP_REGULAR:
            data = p_adcx->DR;
            break;
        case ADC_GROUP_INJECTED_1:
            data = p_adcx->JDR[0];
            break;
        case ADC_GROUP_INJECTED_2:
            data = p_adcx->JDR[1];
            break;
        case ADC_GROUP_INJECTED_3:
            data = p_adcx->JDR[2];
            break;
        case ADC_GROUP_INJECTED_4:
            data = p_adcx->JDR[3];
            break;
    }

    switch (alignment)
    {
        case ADC_DATA_ALIGNMENT_RIGHT:
            data &= bit_mask_per_resolution[resolution];
            break;
        case ADC_DATA_ALIGNMENT_LEFT:
            data &= bit_mask_per_resolution[resolution] >> left_bit_shift_per_resolution[resolution];
            break;
    }
    return data;
}

// *End of file*
