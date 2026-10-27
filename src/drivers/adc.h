//======================================================================================//{
//  File: adc.c
//  Overview: Provides functions for initializing, configuring, and using the ADC peripheral.
//  Features:
//      List of features (should describe important functions)
//  Notes: Additional notes that user might/should want to know. (None)
//======================================================================================//}

#ifndef ADC_H
#define ADC_H

//} Include Statements
//=========================================//{

#include <stdint.h>

//======================================================================================//}
//                  Public Constants
//======================================================================================//{

//} Address Definitions
//=========================================//{

//} Config Options (If multiple configs exist, name and separate them)
//=========================================//{

//} API Function Argument/Return Options
//=========================================//{

//} Callback Options
//=========================================//{

//} Interrupt Handler Constants
//=========================================//{

//} Misc. Constants
//=========================================//{

//======================================================================================//}
//                  Structure Definitions
//======================================================================================//{

typedef volatile struct {
    uint32_t SR;             // status register                              Offset: 0x0
    uint32_t CR1;            // control register 1                           Offset: 0x4
    uint32_t CR2;            // control register 2                           Offset: 0x8
    uint32_t SMPR1;          // sample time register 1                       Offset: 0xC
    uint32_t SMPR2;          // sample time register 2                       Offset: 0x10
    uint32_t JOFR[4];        // injected channel data offset register 1-4    Offset: 0x14
    uint32_t HTR;            // watchdog higher threshold register           Offset: 0x24
    uint32_t LTR;            // watchdog lower threshold register            Offset: 0x28
    uint32_t SQR[3];         // regular sequence register 1-3                Offset: 0x2C
    uint32_t JSQR;           // injected sequence register                   Offset: 0x38
    uint32_t JDR[4];         // injected data register 1-4                   Offset: 0x3C
    uint32_t DR;             // regular data register                        Offset: 0x4C
} adc_reg_def;

//======================================================================================//}
//                  Peripheral Structure Macros
//======================================================================================//{

//======================================================================================//}
//                  Public Function Prototypes
//======================================================================================//{

#endif // ADC_H

// *End of file*
