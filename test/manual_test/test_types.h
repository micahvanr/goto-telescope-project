#ifndef TEST_TYPES_H
#define TEST_TYPES_H

#include <stdint.h>

typedef enum : uint8_t {
    // GPIO tests options
    GPIO_TEST_BLINK_LED,
    GPIO_TEST_READ_WRITE,
    GPIO_TEST_IT,
    // USART tests options
    USART_TEST_RXTX,
    USART_TEST_RXTX_IT,
    // I2C test options
    I2C_TEST_REG,
    I2C_TEST_IT,
    // Timer test options
    TIMER_TEST_AUTO,
    TIMER_TEST_MANUAL,
    TIMER_TEST_FREQ,
    TIMER_TEST_DELAY,
    TIMER_TEST_OC_PWM,
    TIMER_TEST_IC_IT,
    TIMER_TEST_BASIC_IT,

    // RTC test options
    RTC_TEST_BASE,
    RTC_TEST_ALARM,
    RTC_TEST_TIMESTAMP,
    RTC_TEST_WAKEUP,

    // ADC test options
    ADC_TEST_BASE,
    ADC_TEST_IT,
    ADC_TEST_SCAN,
    ADC_TEST_EXT_TRIG,

    // Misc tests options
    MISC_TEST_ASSERT,
    MISC_TEST_GET_CLOCK,
    MISC_TEST_PRINTF,
} test_type_e;

#endif // TEST_TYPES_H

// *End of file*
