//======================================================================================//{
//  File: adc_test.c
//  Overview: Tests some of the ADC functionality.
//  Tests:
//      - List of tests (should describe test functions)
//  Notes: Additional notes that user might/should want to know. (None)
//======================================================================================//}

//} Includes
//=========================================//{

#include "adc.h"
#include "common.h"
#include "gpio.h"
#include "printf.h"
#include "stm32f4xx.h"
#include <string.h>

//======================================================================================//}
//                  Private Constants
//======================================================================================//{

//======================================================================================//}
//                  Global Variables
//======================================================================================//{

adc_handle g_adc_handle = {0};

//======================================================================================//}
//                  Private Function Prototypes
//======================================================================================//{

void adc_in_gpio_setup(void);
void setup_adc(void);

//======================================================================================//}
//                  Public Test Function Implementation
//======================================================================================//{

//============================================================================//{
//  Function: test_adc
//  Overview: Test ADC with logic analyzer.
//  Test goals:
//      - ADC value outputs data between 0 - 4096.
//      - Basic ADC setup
//  Setup:
//      - PA2 -> logic analyzer: read printf
//      - PC3 -> logic analyzer: connect ADC pin to middle pin of potentiometer.
//  Expectations: Use logic analyzer to read printf which contains ADC data. This
//      data should be between 0 - 4096 and change accordingly as the potentiometer
//      changes position.
//  Note: None
//============================================================================//}
void test_adc(void)
{
    adc_in_gpio_setup();

    setup_adc();

    printf_("Start\n");
    for (;;)
    {
        adc_start_regular_conversion(g_adc_handle.p_adcx);
        while (!adc_is_ready_regular_conversion(g_adc_handle.p_adcx));
        uint32_t conversion_data = adc_get_regular_conversion(g_adc_handle.p_adcx);
        printf_("%ld\n", conversion_data);
    }
}

//============================================================================//{
//  Function: test_adc_it
//  Overview: Test ADC with logic analyzer.
//  Test goals:
//      - ADC value outputs data between 0 - 4096.
//      - Basic ADC setup
//      - ADC interrupts
//  Setup:
//      - PA2 -> logic analyzer: read printf
//      - PC3 -> logic analyzer: connect ADC pin to middle pin of potentiometer.
//  Expectations: Use logic analyzer to read printf which contains ADC data. This
//      data should be between 0 - 4096 and change accordingly as the potentiometer
//      changes position.
//  Note: None
//============================================================================//}
void test_adc_it(void)
{
    adc_in_gpio_setup();

    setup_adc();

    printf_("Start\n");
    for (;;)
    {
        adc_start_regular_conversion_it(g_adc_handle.p_adcx);
    }
}

//======================================================================================//}
//                  Private Function Implementation
//======================================================================================//{

void adc_in_gpio_setup(void)
{
    gpio_handle pin_pa3       = {0};
    pin_pa3.p_gpiox           = GPIOC;
    pin_pa3.gpio_conf.pin_num = PIN_NUM_3;
    pin_pa3.gpio_conf.mode    = GPIO_MODE_ANALOG;

    gpio_init(&pin_pa3);
    UNUSED(pin_pa3);
}

void setup_adc(void)
{
    adc_channels_e regular_channels_selected[]         = {ADC_IN13};
    g_adc_handle.regular_config.regular_channel_length = sizeof(regular_channels_selected) / sizeof(ADC_IN0);
    memcpy(g_adc_handle.regular_config.regular_channel_seq, regular_channels_selected,
           sizeof(regular_channels_selected));

    g_adc_handle.p_adcx                   = ADC1;
    g_adc_handle.adc_conf.clk_pre         = ADC_CLK_PRE_DIV8;
    g_adc_handle.adc_conf.conversion_mode = ADC_CONVERSION_MODE_SINGLE;
    g_adc_handle.adc_conf.data_alignment  = ADC_DATA_ALIGNMENT_RIGHT;
    g_adc_handle.adc_conf.resolution      = ADC_RESOLUTION_12_BIT;
    g_adc_handle.adc_conf.scan            = DISABLE;

    adc_sampling_time_e sampling_times[ADC_NUM_OF_CHANNELS] = {0};
    sampling_times[ADC_IN13]                                = ADC_SAMPLING_TIME_480_CYCLES;
    memcpy(g_adc_handle.adc_conf.sampling_time, sampling_times, sizeof(ADC_IN13));

    adc_init(&g_adc_handle);
}

//======================================================================================//}
//                  Interrupt Service Routines (ISRs)
//======================================================================================//{

__ISR void adc_isr(void)
{
    adc_it_handler(g_adc_handle.p_adcx);
}

void adc_callback(adc_reg_def *const p_adcx, adc_callback_ev_e callback_ev)
{
    if (ADC_CALLBACK_EV_REGULAR_EOC == callback_ev)
    {
        printf_("%ld\n", adc_get_regular_conversion(p_adcx));
    }
}

// *End of file*
