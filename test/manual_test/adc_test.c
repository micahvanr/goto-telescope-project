//======================================================================================//{
//  File: adc_test.c
//  Overview: Tests some of the ADC functionality.
//  Tests:
//      - Basic ADC conversion
//      - Interrupt triggered ADC conversion
//      - Scan mode
//      - Injected channel conversions
//  Notes: None
//======================================================================================//}

//} Includes
//=========================================//{

#include "adc.h"
#include "common.h"
#include "gpio.h"
#include "printf.h"
#include "stm32f4xx.h"
#include "tim.h"
#include <string.h>

//======================================================================================//}
//                  Private Constants
//======================================================================================//{

// WARNING: May need to change ISR depending on ADC port used.
#define TEST_ADC_PORT      ADC1
#define TEST_ADC_GPIO_PORT GPIOC

typedef enum {
    TEST_ADC_GPIO_PIN_LOW  = PIN_NUM_11,
    TEST_ADC_GPIO_PIN_HIGH = PIN_NUM_12,
    TEST_ADC_GPIO_PIN_POT  = PIN_NUM_13,
} test_adc_pins_e;

//======================================================================================//}
//                  Global Variables
//======================================================================================//{

adc_handle g_adc_handle = {0};

//======================================================================================//}
//                  Private Function Prototypes
//======================================================================================//{

void adc_in_gpio_setup(void);
void adc_extra_in_gpio_setup(void);

void setup_adc(void);
void setup_scan_adc(void);
void setup_injected_adc(void);

//======================================================================================//}
//                  Public Test Function Implementation
//======================================================================================//{

//============================================================================//{
//  Function: test_adc
//  Overview: Test ADC with logic analyzer and poteniometer.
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
//  Overview: Test ADC interrupts with logic analyzer and poteniometer.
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

//============================================================================//{
//  Function: test_adc_scan
//  Overview: Test ADC scan with logic analyzer and poteniometer.
//  Test goals:
//      - ADC value outputs data between 0 - 4096.
//      - Basic ADC setup
//      - ADC scan feature
//  Setup:
//      - PA2 -> logic analyzer: read printf
//      - PC3 -> logic analyzer: connect ADC pin to middle pin of potentiometer.
//      - PC2 -> 3.3V rail
//      - PC1 -> ground rail
//  Expectations: Use logic analyzer to read printf which contains ADC data. The data
//      should output the following sequence. First data should be from ground rail so it
//      should be close to the minimum (~0). Second should be from the potentiometer so it
//      will depend on potentiometer position. Thirdly should be from the 3.3V rail so
//      it should be close to the maximum (~4096).
//  Note: None
//============================================================================//}
void test_adc_scan(void)
{
    adc_extra_in_gpio_setup();

    setup_scan_adc();

    printf_("Start\n");
    tim_delay(5, TIM_UNIT_MS);
    for (;;)
    {
        printf_("Next\n");
        adc_start_regular_conversion(g_adc_handle.p_adcx);
        for (uint32_t conversion = 0; conversion < 1; conversion++)
        {
            while (!adc_is_ready_regular_conversion(g_adc_handle.p_adcx))
            {
                if (adc_is_overrun(g_adc_handle.p_adcx))
                {
                    printf_("Ovr\n");
                }
            }

            uint32_t conversion_data = adc_get_regular_conversion(g_adc_handle.p_adcx);
            printf_("OD%ld\n", conversion_data);
        }
        printf_("End\n");
    }
}

//============================================================================//{
//  Function: test_adc_injected
//  Overview: Test ADC injected functionality with logic analyzer and poteniometer.
//  Test goals:
//      - ADC value outputs data between 0 - 4096.
//      - Basic ADC setup
//      - ADC injected feature
//  Setup:
//      - PA2 -> logic analyzer: read printf
//      - PC3 -> logic analyzer: connect ADC pin to middle pin of potentiometer.
//      - PC2 -> 3.3V rail
//      - PC1 -> ground rail
//  Expectations: Use logic analyzer to read printf which contains ADC data. The data
//      should output the following sequence. First data should be from ground rail so it
//      should be close to the minimum (~0). Second should be from the potentiometer so it
//      will depend on potentiometer position. Thirdly should be from the 3.3V rail so
//      it should be close to the maximum (~4096).
//  Note: None
//============================================================================//}
void test_adc_injected(void)
{
    adc_extra_in_gpio_setup();

    setup_injected_adc();

    printf_("Start\n");
    tim_delay(5, TIM_UNIT_MS);
    for (;;)
    {
        printf_("Next\n");
        adc_start_injected_conversion(g_adc_handle.p_adcx);
        for (uint32_t conversion = 0; conversion < 4; conversion++)
        {
            while (!adc_is_ready_injected_conversion(g_adc_handle.p_adcx))
            {
                if (adc_is_overrun(g_adc_handle.p_adcx))
                {
                    printf_("Ovr\n");
                }
            }
            if (0 == conversion)
            {
                printf_("1st: %ld\n", adc_get_injected_1_conversion(g_adc_handle.p_adcx));
            }
            else if (1 == conversion)
            {
                printf_("2nd: %ld\n", adc_get_injected_2_conversion(g_adc_handle.p_adcx));
            }
            else if (2 == conversion)
            {
                printf_("3rd: %ld\n", adc_get_injected_3_conversion(g_adc_handle.p_adcx));
            }
        }
        printf_("End\n");
    }
}

//======================================================================================//}
//                  Private Function Implementation
//======================================================================================//{

void adc_in_gpio_setup(void)
{
    // ADC_IN13
    gpio_handle pin_pc3       = {0};
    pin_pc3.p_gpiox           = TEST_ADC_GPIO_PORT;
    pin_pc3.gpio_conf.pin_num = (pin_number_e) TEST_ADC_GPIO_PIN_POT;
    pin_pc3.gpio_conf.mode    = GPIO_MODE_ANALOG;
    gpio_init(&pin_pc3);
}

void adc_extra_in_gpio_setup(void)
{
    // ADC_IN13
    gpio_handle pin_pc3       = {0};
    pin_pc3.p_gpiox           = TEST_ADC_GPIO_PORT;
    pin_pc3.gpio_conf.pin_num = (pin_number_e) TEST_ADC_GPIO_PIN_POT;
    pin_pc3.gpio_conf.mode    = GPIO_MODE_ANALOG;
    gpio_init(&pin_pc3);

    // ADC_IN12
    gpio_handle pin_pc2       = {0};
    pin_pc2.p_gpiox           = TEST_ADC_GPIO_PORT;
    pin_pc2.gpio_conf.pin_num = (pin_number_e) TEST_ADC_GPIO_PIN_HIGH;
    pin_pc2.gpio_conf.mode    = GPIO_MODE_ANALOG;
    gpio_init(&pin_pc2);

    // ADC_IN11
    gpio_handle pin_pc1       = {0};
    pin_pc1.p_gpiox           = TEST_ADC_GPIO_PORT;
    pin_pc1.gpio_conf.pin_num = (pin_number_e) TEST_ADC_GPIO_PIN_LOW;
    pin_pc1.gpio_conf.mode    = GPIO_MODE_ANALOG;
    gpio_init(&pin_pc1);
}

void setup_adc(void)
{
    adc_channels_e regular_channels_selected[]         = {ADC_IN13};
    g_adc_handle.regular_config.regular_channel_length = sizeof(regular_channels_selected) / sizeof(ADC_IN0);
    memcpy(g_adc_handle.regular_config.regular_channel_seq, regular_channels_selected,
           sizeof(regular_channels_selected));

    g_adc_handle.p_adcx                   = TEST_ADC_PORT;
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

void setup_scan_adc(void)
{
    adc_channels_e regular_channels_selected[]         = {ADC_IN11, ADC_IN13, ADC_IN12};
    g_adc_handle.regular_config.regular_channel_length = sizeof(regular_channels_selected) / sizeof(ADC_IN0);
    memcpy(g_adc_handle.regular_config.regular_channel_seq, regular_channels_selected,
           sizeof(regular_channels_selected));

    g_adc_handle.p_adcx                   = TEST_ADC_PORT;
    g_adc_handle.adc_conf.clk_pre         = ADC_CLK_PRE_DIV8;
    g_adc_handle.adc_conf.conversion_mode = ADC_CONVERSION_MODE_SINGLE;
    g_adc_handle.adc_conf.data_alignment  = ADC_DATA_ALIGNMENT_RIGHT;
    g_adc_handle.adc_conf.resolution      = ADC_RESOLUTION_12_BIT;
    g_adc_handle.adc_conf.scan            = ENABLE;
    g_adc_handle.adc_conf.eoc_sel         = ADC_EOC_SEL_EACH;

    adc_sampling_time_e sampling_times[ADC_NUM_OF_CHANNELS] = {0};
    sampling_times[ADC_IN13]                                = ADC_SAMPLING_TIME_480_CYCLES;
    sampling_times[ADC_IN12]                                = ADC_SAMPLING_TIME_480_CYCLES;
    sampling_times[ADC_IN11]                                = ADC_SAMPLING_TIME_480_CYCLES;
    sampling_times[ADC_IN10]                                = ADC_SAMPLING_TIME_480_CYCLES;
    memcpy(g_adc_handle.adc_conf.sampling_time, sampling_times, sizeof(sampling_times));

    adc_init(&g_adc_handle);
}

void setup_injected_adc(void)
{
    adc_channels_e regular_channels_selected[] = {ADC_IN11, ADC_IN13, ADC_IN12};

    g_adc_handle.injected_config.injected_channel_length = sizeof(regular_channels_selected) / sizeof(ADC_IN0);
    memcpy(g_adc_handle.injected_config.injected_channel_seq, regular_channels_selected,
           sizeof(regular_channels_selected));

    g_adc_handle.p_adcx                   = TEST_ADC_PORT;
    g_adc_handle.adc_conf.clk_pre         = ADC_CLK_PRE_DIV8;
    g_adc_handle.adc_conf.conversion_mode = ADC_CONVERSION_MODE_SINGLE;
    g_adc_handle.adc_conf.data_alignment  = ADC_DATA_ALIGNMENT_RIGHT;
    g_adc_handle.adc_conf.resolution      = ADC_RESOLUTION_12_BIT;
    g_adc_handle.adc_conf.scan            = ENABLE;
    g_adc_handle.adc_conf.eoc_sel         = ADC_EOC_SEL_EACH;

    adc_sampling_time_e sampling_times[ADC_NUM_OF_CHANNELS] = {0};
    sampling_times[ADC_IN13]                                = ADC_SAMPLING_TIME_480_CYCLES;
    sampling_times[ADC_IN12]                                = ADC_SAMPLING_TIME_480_CYCLES;
    sampling_times[ADC_IN11]                                = ADC_SAMPLING_TIME_480_CYCLES;
    memcpy(g_adc_handle.adc_conf.sampling_time, sampling_times, sizeof(sampling_times));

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
