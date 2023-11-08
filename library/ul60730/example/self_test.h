/**
*******************************************************************************
* @file         self_test.h
* @author       ABOV R&D Division
* @brief        Application for UL60730 Self Test
*
* Copyright 2023 ABOV Semiconductor Co.,Ltd. All rights reserved.
*
* This file is licensed under terms that are found in the LICENSE file
* located at Document directory.
* If this file is delivered or shared without applicable license terms,
* the terms of the BSD-3-Clause license shall be applied.
* Reference: https://opensource.org/licenses/BSD-3-Clause
******************************************************************************/


#ifndef __UL60730_SELFTEST_COMMON_H__
#define __UL60730_SELFTEST_COMMON_H__

#include "a31t21x.h"

//=========================================================================
//  constants
//=========================================================================

enum
{
    USE_UL60730_REGISTER_POST   = 0x0001,
    USE_UL60730_PC_POST         = 0x0002,
    USE_UL60730_STACK_POST      = 0x0004,
    USE_UL60730_CLOCK_POST      = 0x0008,
    USE_UL60730_ROM_POST        = 0x0010,
    USE_UL60730_RAM_POST        = 0x0020,
    USE_UL60730_INTR_POST       = 0x0040,
    USE_UL60730_TOUCH_IP_POST   = 0x0080,
    USE_UL60730_TOUCH_CH_POST   = 0x0100,
    USE_UL60730_TOUCH_REG_POST  = 0x0200,
    USE_UL60730_ALL_FUNC_POST   = 0x03FF,
};

enum
{
    USE_UL60730_REGISTER_BIST   = 0x0001,
    USE_UL60730_PC_BIST         = 0x0002,
    USE_UL60730_STACK_BIST      = 0x0004,
    USE_UL60730_CLOCK_BIST      = 0x0008,
    USE_UL60730_ROM_BIST        = 0x0010,
    USE_UL60730_RAM_BIST        = 0x0020,
    USE_UL60730_INTR_BIST       = 0x0040,
    USE_UL60730_TOUCH_IP_BIST   = 0x0080,
    USE_UL60730_TOUCH_CH_BIST   = 0x0100,
    USE_UL60730_TOUCH_REG_BIST  = 0x0200,
    USE_UL60730_ALL_FUNC_BIST   = 0x03FF,
};


//=========================================================================
//  define
//=========================================================================

#define UL60730_TOUCH_USE_ALL_PIN       (CS00|CS01|CS02|CS03|CS04|CS05|CS06|CS07|CS08|CS09|CS10|CS11|CS12|CS13|CS14|CS15|CS16|CS17|CS18|CS19|CS20|CS21|CS22|CS23)
#define TEST_TOUCH_PIN                  (/*CS01|CS04|CS07|CS10|CS13|CS16|CS19|CS22*/)

#define POST_TEST_FUNCTION  (USE_UL60730_ALL_FUNC_POST & ~USE_UL60730_ROM_POST & ~USE_UL60730_TOUCH_IP_POST & ~USE_UL60730_TOUCH_CH_POST & ~USE_UL60730_TOUCH_REG_POST)
#define BIST_TEST_FUNCTION  (USE_UL60730_ALL_FUNC_BIST & ~0x380)


//=========================================================================
//  function declarations
//=========================================================================
uint32_t UL60730_selfTest_POST(uint32_t function_sel, uint32_t ts_total_ch, uint8_t reset_en);
uint32_t UL60730_selfTest_BIST(uint32_t function_sel, uint32_t ts_total_ch, uint8_t reset_en);

void UL60730_selfTest_fail(uint8_t reset_en);

#endif
