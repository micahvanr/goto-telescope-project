//======================================================================================//{
//  File: adc.c
//  Overview: Provides functions for initializing, configuring, and using the ADC peripheral.
//  Features:
//      Initialize ADC
//  Notes: Additional notes that user might/should want to know. (None)
//======================================================================================//}

#ifndef ADC_H
#define ADC_H

//} Include Statements
//=========================================//{

#include "common.h"
#include "stm32f4xx.h"
#include <stdint.h>

//======================================================================================//}
//                  Public Constants
//======================================================================================//{

//} Address Definitions
//=========================================//{

typedef enum : uint32_t {
    ADC1_BASE_ADDR       = ((APB2_BASE_ADDR) + (0x2000U)),
    ADC2_BASE_ADDR       = ((APB2_BASE_ADDR) + (0x2100U)),
    ADC3_BASE_ADDR       = ((APB2_BASE_ADDR) + (0x2200U)),
    ADC_COMMON_BASE_ADDR = ((APB2_BASE_ADDR) + (0x2300U)),
} adc_base_addr_e;

//} Config Options (If multiple configs exist, name and separate them)
//=========================================//{

// TODO: Clean up and make some enums private.

typedef enum : uint32_t {
    ADC_CLK_PRE_DIV2 = 0b00,
    ADC_CLK_PRE_DIV4 = 0b01,
    ADC_CLK_PRE_DIV6 = 0b10,
    ADC_CLK_PRE_DIV8 = 0b11,
} adc_clk_prescaler_e;

typedef enum : uint32_t {
    ADC_RESOLUTION_12_BIT = 0b00, // 15 ADCCLK cycles
    ADC_RESOLUTION_10_BIT = 0b01, // 13 ADCCLK cycles
    ADC_RESOLUTION_8_BIT  = 0b10, // 11 ADCCLK cycles
    ADC_RESOLUTION_6_BIT  = 0b11, // 9 ADCCLK cycles
} adc_resolution_e;

typedef enum : uint32_t {
    ADC_SAMPLING_TIME_3_CYCLES   = 0b000,
    ADC_SAMPLING_TIME_15_CYCLES  = 0b001,
    ADC_SAMPLING_TIME_28_CYCLES  = 0b010,
    ADC_SAMPLING_TIME_56_CYCLES  = 0b011,
    ADC_SAMPLING_TIME_84_CYCLES  = 0b100,
    ADC_SAMPLING_TIME_112_CYCLES = 0b101,
    ADC_SAMPLING_TIME_144_CYCLES = 0b110,
    ADC_SAMPLING_TIME_480_CYCLES = 0b111,
} adc_sampling_time_e;

typedef enum : uint32_t {
    ADC_DATA_ALIGNMENT_RIGHT = 0b0,
    ADC_DATA_ALIGNMENT_LEFT  = 0b1,
} adc_data_alginment_e;

typedef enum : uint32_t {
    ADC_DISCONT_CHANNEL_COUNT_1 = 0b000,
    ADC_DISCONT_CHANNEL_COUNT_2 = 0b001,
    ADC_DISCONT_CHANNEL_COUNT_3 = 0b010,
    ADC_DISCONT_CHANNEL_COUNT_4 = 0b011,
    ADC_DISCONT_CHANNEL_COUNT_5 = 0b100,
    ADC_DISCONT_CHANNEL_COUNT_6 = 0b101,
    ADC_DISCONT_CHANNEL_COUNT_7 = 0b110,
    ADC_DISCONT_CHANNEL_COUNT_8 = 0b111,
} adc_discont_mode_channel_count_e;

typedef enum : uint32_t {
    ADC_CONVERSION_MODE_SINGLE     = 0b0,
    ADC_CONVERSION_MODE_CONTINUOUS = 0b1,
} adc_conversion_mode_e;

typedef enum : uint32_t {
    ADC_EOC_SEL_SEQUENCE = 0b0,
    ADC_EOC_SEL_EACH     = 0b1,
} adc_end_of_conversion_sel_e;

typedef enum : uint32_t {
    ADC_IN0  = 0b00000,
    ADC_IN1  = 0b00001,
    ADC_IN2  = 0b00010,
    ADC_IN3  = 0b00011,
    ADC_IN4  = 0b00100,
    ADC_IN5  = 0b00101,
    ADC_IN6  = 0b00110,
    ADC_IN7  = 0b00111,
    ADC_IN8  = 0b01000,
    ADC_IN9  = 0b01001,
    ADC_IN10 = 0b01010,
    ADC_IN11 = 0b01011,
    ADC_IN12 = 0b01100,
    ADC_IN13 = 0b01101,
    ADC_IN14 = 0b01110,
    ADC_IN15 = 0b01111,
    ADC_IN16 = 0b10000,
    ADC_IN17 = 0b10001,
    ADC_IN18 = 0b10010,
} adc_channels_e;

typedef enum : uint32_t {
    ADC_EXTERNAL_TRIGGER_DISABLED       = 0b00,
    ADC_EXTERNAL_TRIGGER_RISING         = 0b01,
    ADC_EXTERNAL_TRIGGER_FALLING        = 0b10,
    ADC_EXTERNAL_TRIGGER_RISING_FALLING = 0b11,
} adc_external_trigger_e;

typedef enum : uint32_t {
    ADC_REGULAR_EV_TRIG_TIMER1_CC1_EV    = 0b0000,
    ADC_REGULAR_EV_TRIG_TIMER1_CC2_EV    = 0b0001,
    ADC_REGULAR_EV_TRIG_TIMER1_CC3_EV    = 0b0010,
    ADC_REGULAR_EV_TRIG_TIMER2_CC2_EV    = 0b0011,
    ADC_REGULAR_EV_TRIG_TIMER2_CC3_EV    = 0b0100,
    ADC_REGULAR_EV_TRIG_TIMER2_CC4_EV    = 0b0101,
    ADC_REGULAR_EV_TRIG_TIMER2_TRGO_EV   = 0b0110,
    ADC_REGULAR_EV_TRIG_TIMER3_CC1_EV    = 0b0111,
    ADC_REGULAR_EV_TRIG_TIMER3_TRGO_EV   = 0b1000,
    ADC_REGULAR_EV_TRIG_TIMER4_CC4_EV    = 0b1001,
    ADC_REGULAR_EV_TRIG_TIMER5_CC1_EV    = 0b1010,
    ADC_REGULAR_EV_TRIG_TIMER5_CC2_EV    = 0b1011,
    ADC_REGULAR_EV_TRIG_TIMER5_CC3_EV    = 0b1100,
    ADC_REGULAR_EV_TRIG_TIMER8_CC1_EV    = 0b1101,
    ADC_REGULAR_EV_TRIG_TIMER8_TRGO_EV   = 0b1110,
    ADC_REGULAR_EV_TRIG_EXTI_LINE_NUM_11 = 0b1111,
} adc_regular_conversion_ev_trigger_e;

typedef enum : uint32_t {
    ADC_INJECTED_EV_TRIG_TIMER1_CC4_EV    = 0b0000,
    ADC_INJECTED_EV_TRIG_TIMER1_TRGO_EV   = 0b0001,
    ADC_INJECTED_EV_TRIG_TIMER2_CC1_EV    = 0b0010,
    ADC_INJECTED_EV_TRIG_TIMER2_TRGO_EV   = 0b0011,
    ADC_INJECTED_EV_TRIG_TIMER3_CC2_EV    = 0b0100,
    ADC_INJECTED_EV_TRIG_TIMER3_CC4_EV    = 0b0101,
    ADC_INJECTED_EV_TRIG_TIMER4_CC1_EV    = 0b0110,
    ADC_INJECTED_EV_TRIG_TIMER4_CC2_EV    = 0b0111,
    ADC_INJECTED_EV_TRIG_TIMER4_CC3_EV    = 0b1000,
    ADC_INJECTED_EV_TRIG_TIMER4_TRGO_EV   = 0b1001,
    ADC_INJECTED_EV_TRIG_TIMER5_CC4_EV    = 0b1010,
    ADC_INJECTED_EV_TRIG_TIMER5_TRGO_EV   = 0b1011,
    ADC_INJECTED_EV_TRIG_TIMER8_CC2_EV    = 0b1100,
    ADC_INJECTED_EV_TRIG_TIMER8_CC3_EV    = 0b1101,
    ADC_INJECTED_EV_TRIG_TIMER8_CC4_EV    = 0b1110,
    ADC_INJECTED_EV_TRIG_EXTI_LINE_NUM_15 = 0b1111,
} adc_injected_conversion_ev_trigger_e;

//} API Function Argument/Return Options
//=========================================//{

//} Callback Options
//=========================================//{

typedef enum : uint32_t {
    ADC_CALLBACK_EV_REGULAR_EOC,
    ADC_CALLBACK_EV_INJECTED_EOC,
    ADC_CALLBACK_EV_OVERRUN,
} adc_callback_ev_e;

//} Interrupt Handler Constants
//=========================================//{

//} Misc. Constants
//=========================================//{

typedef enum : uint8_t {
    ADC_NUM_SEQS_IN_EA_REG      = 6,
    ADC_NUM_OF_CHANNELS         = 19,
    ADC_SEQ_BIT_WIDTH           = 5,
    ADC_SAMPLING_TIME_BIT_WIDTH = 3,
    ADC_MAX_REGULAR_SEQ_LENGTH  = 16,
    ADC_MAX_INJECTED_SEQ_LENGTH = 4,
} adc_additional_info_e;

//======================================================================================//}
//                  Structure Definitions
//======================================================================================//{

typedef volatile struct {
    uint32_t SR;      // status register                              Offset: 0x0
    uint32_t CR1;     // control register 1                           Offset: 0x4
    uint32_t CR2;     // control register 2                           Offset: 0x8
    uint32_t SMPR[2]; // sample time register 1 & 2                   Offset: 0xC
    uint32_t JOFR[4]; // injected channel data offset register 1-4    Offset: 0x14
    uint32_t HTR;     // watchdog higher threshold register           Offset: 0x24
    uint32_t LTR;     // watchdog lower threshold register            Offset: 0x28
    uint32_t SQR[3];  // regular sequence register 1-3                Offset: 0x2C
    uint32_t JSQR;    // injected sequence register                   Offset: 0x38
    uint32_t JDR[4];  // injected data register 1-4                   Offset: 0x3C
    uint32_t DR;      // regular data register                        Offset: 0x4C
} adc_reg_def;

typedef volatile struct {
    uint32_t CSR; // ADC Common status register                                      Offset: 0x0
    uint32_t CCR; // ADC common control register                                     Offset: 0x4
    uint32_t CDR; // ADC common regular data register for dual and triple modes      Offset: 0x8
} adc_common_reg_def;

typedef struct {
    adc_clk_prescaler_e clk_pre;                            // Default: ADC_CLK_PRE_DIV2
    adc_resolution_e resolution;                            // Default: ADC_RESOLUTION_12_BIT
    togglable_e scan;                                       // Default: DISABLE
    adc_sampling_time_e sampling_time[ADC_NUM_OF_CHANNELS]; // Default: ADC_SAMPLING_TIME_3_CYCLES
    adc_data_alginment_e data_alignment;                    // Default: ADC_DATA_ALIGNMENT_RIGHT
    adc_conversion_mode_e conversion_mode;                  // Default: ADC_CONVERSION_MODE_SINGLE
    adc_end_of_conversion_sel_e eoc_sel;                    // Default: ADC_EOC_SEL_SEQUENCE
} adc_config;

typedef struct {
    adc_channels_e regular_channel_seq[ADC_MAX_REGULAR_SEQ_LENGTH]; // Default: NA
    uint8_t regular_channel_length;                                 // Default: 0
    adc_discont_mode_channel_count_e regular_discont;               // Default: ADC_DISCONT_CHANNEL_COUNT_1
    togglable_e discont_mode;                                       // DISABLE
    adc_external_trigger_e regular_external_trig_en;                // Default: ADC_EXTERNAL_TRIGGER_DISABLED
    adc_regular_conversion_ev_trigger_e regular_external_ev;        // Default: ADC_REGULAR_EV_TRIG_TIMER1_CC1_EV
} adc_regular_config;

typedef struct {
    adc_channels_e injected_channel_seq[ADC_MAX_INJECTED_SEQ_LENGTH]; // Default: NA
    uint8_t injected_channel_length;                                  // Default: 0
    adc_discont_mode_channel_count_e injected_discont;                // Default: ADC_DISCONT_CHANNEL_COUNT_1
    togglable_e discont_mode;                                         // DISABLE
    adc_external_trigger_e injected_external_trig_en;                 // Default: ADC_EXTERNAL_TRIGGER_DISABLED
    adc_injected_conversion_ev_trigger_e injected_external_en;        // Default: ADC_INJECTED_EV_TRIG_TIMER1_CC4_EV
} adc_injected_config;

typedef struct {
    adc_reg_def *p_adcx;
    adc_config adc_conf;
    adc_regular_config regular_config;
    adc_injected_config injected_config;
} adc_handle;

//======================================================================================//}
//                  Peripheral Structure Macros
//======================================================================================//{

#define ADC1       ((adc_reg_def *) ADC1_BASE_ADDR)
#define ADC2       ((adc_reg_def *) ADC2_BASE_ADDR)
#define ADC3       ((adc_reg_def *) ADC3_BASE_ADDR)
#define ADC_COMMON ((adc_common_reg_def *) (ADC_COMMON_BASE_ADDR))

//======================================================================================//}
//                  Public Function Prototypes
//======================================================================================//{

void adc_init(adc_handle *const p_adc_handle);

void adc_start_regular_conversion(adc_reg_def *const p_adcx);
void adc_start_injected_conversion(adc_reg_def *const p_adcx);
void adc_start_regular_conversion_it(adc_reg_def *const p_adcx);
void adc_start_injected_conversion_it(adc_reg_def *const p_adcx);

uint32_t adc_get_regular_conversion(adc_reg_def *const p_adcx);
uint32_t adc_get_injected_1_conversion(adc_reg_def *const p_adcx);
uint32_t adc_get_injected_2_conversion(adc_reg_def *const p_adcx);
uint32_t adc_get_injected_3_conversion(adc_reg_def *const p_adcx);
uint32_t adc_get_injected_4_conversion(adc_reg_def *const p_adcx);
bool adc_is_ready_regular_conversion(adc_reg_def *const p_adcx);
bool adc_is_ready_injected_conversion(adc_reg_def *const p_adcx);
void adc_clear_overrun(adc_reg_def *const p_adcx);
bool adc_is_overrun(adc_reg_def *const p_adcx);

void adc_on_off(adc_reg_def *const p_adcx, togglable_e toggle);
void adc_set_clock_prescaler(adc_clk_prescaler_e const clk_prescaler);
void adc_set_regular_channel_seq(adc_reg_def *const p_adcx,
                                 adc_channels_e const channel_seq[ADC_MAX_REGULAR_SEQ_LENGTH],
                                 uint8_t const seq_length);
void adc_set_regular_seq_length(adc_reg_def *const p_adcx, uint8_t length);

void adc_set_injected_channel_seq(adc_reg_def *const p_adcx,
                                  adc_channels_e const channel_seq[ADC_MAX_INJECTED_SEQ_LENGTH],
                                  uint8_t const seq_length);
void adc_set_injected_seq_length(adc_reg_def *const p_adcx, uint8_t length);

void adc_set_conversion_mode(adc_reg_def *const p_adcx, adc_conversion_mode_e conversion_mode);

void adc_set_data_alignment(adc_reg_def *const p_adcx, adc_data_alginment_e data_alignment);

void adc_togglable_scan_mode(adc_reg_def *const p_adcx, togglable_e toggle);

void adc_set_regular_discont(adc_reg_def *const p_adcx, adc_discont_mode_channel_count_e discont_channel_cnt,
                             togglable_e toggle);
void adc_set_injected_discont(adc_reg_def *const p_adcx, adc_discont_mode_channel_count_e discont_channel_cnt,
                              togglable_e toggle);

void adc_set_channel_sampling_time(adc_reg_def *const p_adcx, adc_channels_e channel,
                                   adc_sampling_time_e sampling_time);

void adc_set_regular_conversion_trig(adc_reg_def *const p_adcx, adc_external_trigger_e trigger,
                                     adc_regular_conversion_ev_trigger_e event_trigger);
void adc_set_injected_conversion_trig(adc_reg_def *const p_adcx, adc_external_trigger_e trigger,
                                      adc_injected_conversion_ev_trigger_e event_trigger);

void adc_set_resolution(adc_reg_def *const p_adcx, adc_resolution_e resolution);

void adc_set_end_of_conversion(adc_reg_def *const p_adcx, adc_end_of_conversion_sel_e eoc_sel);

void adc_it_handler(adc_reg_def *const p_adcx);

// User implement callback function to handle.
__WEAK void adc_callback(adc_reg_def *const p_adcx, adc_callback_ev_e callback_ev);
#endif // ADC_H

// *End of file*
