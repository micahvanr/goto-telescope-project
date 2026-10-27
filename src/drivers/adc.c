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

//======================================================================================//}
//                  Private Constants
//======================================================================================//{

//} Initialization Handler Constants
//=========================================//{

//========================================================//}
//          Register Constants
//========================================================//{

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

// clang-format on

//======================================================================================//}
//                  Global Variables
//======================================================================================//{

//======================================================================================//}
//                  Private Function Prototypes
//======================================================================================//{

//======================================================================================//}
//                  Public Function Implementation
//======================================================================================//{

//============================================================================//{
//  Function: foo
//  Overview: Brief description of function
//  Parameters:
//      var name: brief overview
//          OPTIONS_x (x-x)
//  Return:
//      var type: brief overview
//          OPTIONS_x (x-x)
//  Note: None
//============================================================================//}

//======================================================================================//}
//                  Private Function Implementation
//======================================================================================//{

// *End of file*
