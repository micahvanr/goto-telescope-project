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

//======================================================================================//}
//                  Private Function Prototypes
//======================================================================================//{

void adc_in_gpio_setup(void);

//======================================================================================//}
//                  Public Test Function Implementation
//======================================================================================//{

//============================================================================//{
//  Function: foo
//  Overview: Brief description what is being tested and how/with what.
//  Test goals:
//      - Detailed list of test goals.
//  Setup:
//      - Detailed list of items that need to be set up and how they should be. (None)
//  Expectations: What should be expected from the test.
//  Note: None
//============================================================================//}
void test_adc(void)
{
    adc_in_gpio_setup();

    adc_handle adc1_handle = {.p_adcx = ADC1, .adc_conf = {0}};

    adc_channels_e regular_channels_selected[]        = {ADC_IN13};
    adc1_handle.regular_config.regular_channel_length = sizeof(regular_channels_selected) / sizeof(ADC_IN0);
    memcpy(adc1_handle.regular_config.regular_channel_seq, regular_channels_selected,
           sizeof(regular_channels_selected));

    adc1_handle.adc_conf.clk_pre         = ADC_CLK_PRE_DIV8;
    adc1_handle.adc_conf.conversion_mode = ADC_CONVERSION_MODE_SINGLE;
    adc1_handle.adc_conf.data_alignment  = ADC_DATA_ALIGNMENT_RIGHT;
    adc1_handle.adc_conf.resolution      = ADC_RESOLUTION_12_BIT;
    adc1_handle.adc_conf.scan            = DISABLE;

    adc_sampling_time_e sampling_times[ADC_NUM_OF_CHANNELS] = {0};
    sampling_times[ADC_IN13]                                = ADC_SAMPLING_TIME_480_CYCLES;
    memcpy(adc1_handle.adc_conf.sampling_time, sampling_times, sizeof(ADC_IN13));

    adc_init(&adc1_handle);

    printf_("Start\n");
    for (;;)
    {
        adc_start_regular_conversion(adc1_handle.p_adcx);
        while (!adc_is_ready_regular_conversion(adc1_handle.p_adcx));
        uint32_t conversion_data = adc_get_regular_conversion(adc1_handle.p_adcx);
        printf_("%ld\n", conversion_data);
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

//======================================================================================//}
//                  Interrupt Service Routines (ISRs)
//======================================================================================//{

// *End of file*
