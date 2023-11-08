/**
*******************************************************************************
* @file         UL60730_clock.c
* @author       ABOV R&D Division
* @brief        UL60730 Library
*
* Copyright 2023 ABOV Semiconductor Co.,Ltd. All rights reserved.
*
* This file is licensed under terms that are found in the LICENSE file
* located at Document directory.
* If this file is delivered or shared without applicable license terms,
* the terms of the BSD-3-Clause license shall be applied.
* Reference: https://opensource.org/licenses/BSD-3-Clause
******************************************************************************/


#include "ul60730_lib_common_V01.h"

#define UL_CLOCK_SPEC_MIN       (0x00004800UL)          // Clock cnt min = typical 32000 - 42.4% = 18432 = 0x4800
#define UL_CLOCK_SPEC_MAX       (0x0000AF00UL)          // Clock cnt max = typical 32000 + 40% = 44800 = 0xAF00

#define UL_CLOCK_TIMEOUT_CNT    2000000                 // about 3s Time_Out @32MHz 

void UL60730_clock_check_back_up(void)
{
    /* clock source */
    UL60730_g.backup_scu_reg[0] = SCU->CSCR;
    UL60730_g.backup_scu_reg[1] = SCU->PPCLKSR;
    UL60730_g.backup_scu_reg[2] = SCU->MCCR1;
    UL60730_g.backup_scu_reg[3] = SCU->PER1;
    UL60730_g.backup_scu_reg[4] = SCU->PCER1;

    /* systick */
    UL60730_g.backup_systick_reg[0] = SysTick->LOAD;
    UL60730_g.backup_systick_reg[1] = SysTick->VAL;
    UL60730_g.backup_systick_reg[2] = SysTick->CTRL;

    /* timer 10 */
    UL60730_g.backup_timer10_reg[0] = TIMER10->CR;
    UL60730_g.backup_timer10_reg[1] = TIMER10->PREDR;
    UL60730_g.backup_timer10_reg[2] = TIMER10->ADR;
    UL60730_g.backup_timer10_reg[3] = TIMER10->BDR;

    UL60730_g.backup_nvic_reg[0] = NVIC_GetPriority(TIMER10_IRQn);
    UL60730_g.backup_nvic_reg[1] = NVIC->ISER[0U];
}


void UL60730_clock_check_retore(void)
{
    // clock source
    SCU->CSCR       = UL60730_g.backup_scu_reg[0];
    SCU->PPCLKSR    = UL60730_g.backup_scu_reg[1];
    SCU->MCCR1      = UL60730_g.backup_scu_reg[2];

    // systick
    SysTick->LOAD   = UL60730_g.backup_systick_reg[0];
    SysTick->VAL    = UL60730_g.backup_systick_reg[1];
    SysTick->CTRL   = UL60730_g.backup_systick_reg[2];

    // timer 10
    SCU->PER1       &= ~(1 << 16);
    SCU->PCER1      &= ~(1 << 16);
    SCU->PER1       |= (UL60730_g.backup_scu_reg[3] & BIT(16));             // Timet10 Function Enable Set
    SCU->PCER1      |= (UL60730_g.backup_scu_reg[4] & BIT(16));             // Timet10 Clock Enable Set

    NVIC_DisableIRQ(TIMER10_IRQn);                                          // Before set, disable
    NVIC_SetPriority(TIMER10_IRQn, UL60730_g.backup_nvic_reg[0]);           // Timer10 Priority

    if(UL60730_g.backup_nvic_reg[1] & BIT(TIMER10_IRQn))
    {
        NVIC_EnableIRQ(TIMER10_IRQn);
    }
    else
    {
        NVIC_DisableIRQ(TIMER10_IRQn);
    }

    TIMER10->PREDR  = UL60730_g.backup_timer10_reg[1];
    TIMER10->ADR    = UL60730_g.backup_timer10_reg[2];
    TIMER10->BDR    = UL60730_g.backup_timer10_reg[3];
    TIMER10->CR     = UL60730_g.backup_timer10_reg[0];
}


void UL60730_clock_timer10_reg_set(uint32_t frt_period)
{
    uint32_t reg_val;

    /* Set count value */
    UL60730_g.intr_timer10_cnt_temp = 0x0UL;
    UL60730_g.intr_systick_cnt_temp = 0x0UL;

    /* Set frt clock source : IOSC */
    reg_val = SCU->CSCR;
    reg_val &= ~(0x0F << 8);
    reg_val |= (0x08 << 8);                                     // LSI Enable
    SCU->CSCR = reg_val | (0xA507UL << 16);

    reg_val = SCU->PPCLKSR;
    reg_val &= ~UL_SCU_PPCLKSR_TIMER_POS;                       // Use SCU_MCCR1 Clock
    SCU->PPCLKSR = reg_val;
    reg_val = SCU->MCCR1;
    reg_val &= ~(0x7FF << 16);
    reg_val |= (0x00 << 24) | (0x01 << 16);                     // LSI (500kHz)
    SCU->MCCR1 = reg_val;

    /* Enable frt function */
    SCU->PER1 &= ~(1 << 16);
    SCU->PCER1 &= ~(1 << 16);
    SCU->PER1 |= (1 << 16);
    SCU->PCER1 |= (1 << 16);

    /* Check count value */
    reg_val = UL_TIMER1n_CR_CLK | UL_TIMER1n_CR_MS | UL_TIMER1n_CR_ECE | UL_TIMER1n_CR_OPOL /*| UL_TIMER1n_CR_MIEN*/;
    TIMER10->CR = reg_val;
    TIMER10->PREDR = 4;
    TIMER10->ADR = (frt_period - 1) & 0xFFFF;
    TIMER10->CR |= (1 << 0);

    /* Set NVIC */
    NVIC_DisableIRQ(TIMER10_IRQn);                              // Before set reg, need disable
    NVIC_ClearPendingIRQ(TIMER10_IRQn);
    NVIC_SetPriority(TIMER10_IRQn, 3);
}

void UL60730_clock_systick_start(void)
{
    uint32_t reg_val;

    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    SysTick->CTRL &= ~SysTick_CTRL_CLKSOURCE_Msk;
    SysTick_Config(32000000 / 10);                              // SysTick Interrupt Period 100ms

    /* Set frt clock source : IOSC */
    reg_val = SCU->CSCR;
    reg_val &= ~(0x0F << 4);
    reg_val |= (0x08 << 4);
    SCU->CSCR = reg_val | (0xA507UL << 16);

    reg_val = SCU->MCCR1;
    reg_val &= ~(0x7FF << 0);
    reg_val |= (0x05 << 8) | (0x01 << 0);                       // Clock Source HSI
    SCU->MCCR1 = reg_val;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
}

void UL60730_clock_systick_stop(void)
{
    SysTick->CTRL = 0;
}


/**
*****************************************************************************************************
* @ Name : UL60730_timer10_start
*
* @ parameter
*
* @ Remarks
*           This function FRT start
*
*
*****************************************************************************************************
*/
void UL60730_clock_timer10_start(void)
{
    uint32_t reg_val;

    reg_val = TIMER10->CR;
    reg_val |= (0x1UL << 15);
    TIMER10->CR = reg_val;
}

/**
*****************************************************************************************************
* @ Name : UL60730_timer10_stop
*
* @ parameter
*
* @ Remarks
*           This function FRT stop
*
*
*****************************************************************************************************
*/
void UL60730_clock_timer10_stop(void)
{
    uint32_t reg_val;

    reg_val = TIMER10->CR;
    reg_val &= ~(0x1UL << 15);
    TIMER10->CR = reg_val;
}

/**
*****************************************************************************************************
* @ Name : UL60730_clock_monitor_post
*
* @ parameter
*
*		var
*		addr			clock Monitoring
*
* @ Remarks
*
*		The clock-check function is called before initialization of global variables.
*		If clock-check function uses global variables, they are cleared after initialization of global variables.
*		It is needed to save the value for the global variable temporarily.
*
*
*****************************************************************************************************
**/

uint32_t UL60730_clock_monitor_post(void)
{
    uint32_t time_out = 0;

    UL60730_g.clock_systick_start_cnt = 0;
    UL60730_g.clock_systick_end_cnt = 0;
    UL60730_g.clock_systick_delta_cnt = 0;

    UL60730_clock_check_back_up();

    UL60730_clock_timer10_reg_set(100);                         // 1ms
    UL60730_clock_systick_start();
    UL60730_g.clock_systick_start_cnt = SysTick->VAL;
    UL60730_clock_timer10_start();

    while(!(TIMER10->CR & UL_TIMER1n_CR_MIFLAG))
    {
        __NOP();
        __NOP();

        if(time_out++ > UL_CLOCK_TIMEOUT_CNT)
        {
            UL60730_g.clock_check_time = time_out;

            UL60730_clock_systick_stop();
            UL60730_clock_timer10_stop();
            UL60730_clock_check_retore();

            return  UL60730_TOUCH_IP_POST_FAIL;
        }
    };

    UL60730_g.clock_systick_end_cnt = SysTick->VAL;
    UL60730_g.clock_check_time = time_out;

    UL60730_clock_systick_stop();
    UL60730_clock_timer10_stop();
    UL60730_clock_check_retore();

    UL60730_g.clock_systick_delta_cnt = UL60730_g.clock_systick_start_cnt - UL60730_g.clock_systick_end_cnt;

    if((UL60730_g.clock_systick_delta_cnt < UL_CLOCK_SPEC_MIN) || (UL60730_g.clock_systick_delta_cnt > UL_CLOCK_SPEC_MAX))
    {
        return UL60730_CLOCK_POST_FAIL;
    }

    return UL60730_CLOCK_POST_OK;

}

/**
*****************************************************************************************************
* @ Name : UL60730_clock_monitor_bist
*
* @ parameter
*
*		var
*		addr			clock Monitoring run to
*
* @ Remarks
*
*		The clock-check function is called before initialization of global variables.
*		If clock-check function uses global variables, they are cleared after initialization of global variables.
*		It is needed to save the value for the global variable temporarily.
*
*
*****************************************************************************************************
**/

uint32_t UL60730_clock_monitor_bist(void)
{
    uint32_t time_out = 0;

    UL60730_g.clock_systick_start_cnt = 0;
    UL60730_g.clock_systick_end_cnt = 0;
    UL60730_g.clock_systick_delta_cnt = 0;

    UL60730_clock_check_back_up();

    UL60730_clock_timer10_reg_set(100);                         // 1ms
    UL60730_clock_systick_start();
    UL60730_g.clock_systick_start_cnt = SysTick->VAL;
    UL60730_clock_timer10_start();

    while(!(TIMER10->CR & UL_TIMER1n_CR_MIFLAG))
    {
        __NOP();
        __NOP();

        if(time_out++ > UL_CLOCK_TIMEOUT_CNT)
        {
            UL60730_g.clock_check_time = time_out;

            UL60730_clock_systick_stop();
            UL60730_clock_timer10_stop();
            UL60730_clock_check_retore();

            return  UL60730_CLOCK_BIST_FAIL;
        }
    };

    UL60730_g.clock_systick_end_cnt = SysTick->VAL;
    UL60730_g.clock_check_time = time_out;

    UL60730_clock_systick_stop();
    UL60730_clock_timer10_stop();
    UL60730_clock_check_retore();

    UL60730_g.clock_systick_delta_cnt = UL60730_g.clock_systick_start_cnt - UL60730_g.clock_systick_end_cnt;

    if((UL60730_g.clock_systick_delta_cnt < UL_CLOCK_SPEC_MIN) || (UL60730_g.clock_systick_delta_cnt > UL_CLOCK_SPEC_MAX))
    {
        return UL60730_CLOCK_BIST_FAIL;
    }

    return UL60730_CLOCK_BIST_OK;
}

