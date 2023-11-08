/**
*******************************************************************************
* @file         UL60730_pc.c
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


/**
**********************************************************************************************************
* @ Function : UL60730_pc_wdt_set
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the wdt set
*
*
*
**********************************************************************************************************
*/
void UL60730_pc_wdt_set(uint32_t wdt_period)
{
    uint32_t reg_cfg = 0;

    /* Enable System Reset Source for Watch-Dog Timer */
    SCU->RSER |= (1 << 3);

    /* To Use RingOSC for Watch-Dog Timer (500kHz) */
    reg_cfg = SCU->CSCR;
    reg_cfg &= ~(0x0F << 8);
    reg_cfg |= (0x08 << 8);
    SCU->CSCR = reg_cfg | (0xA507UL << 16);
    SCU->PPCLKSR |= (1 << 0);
    SCU->MCCR3 &= ~(0x7ff << 0);
    SCU->MCCR3 |= (1 << 0);

    /* Set Watch-Dog Timer */
    reg_cfg &= ~(0x3f << 10);
    reg_cfg &= ~(3 << 2);
    reg_cfg |= (0x3f << 10);						// Enable Reset
    WDT->CR = (0x5A69 << 16) | (0x1A << 4) | reg_cfg;

    /* Start Watch-Dog Timer */
    WDT->DR = wdt_period & 0x00FFFFFF;	            // Period = (wdt_period)/(500000/4) = 1/(5000000/4) = 8us
    WDT->WINDR = 0x00FFFFFF;

    reg_cfg = WDT->CR;
    reg_cfg &= ~(0x3f << 4);
    WDT->CR = (0x5A69 << 16) | reg_cfg;
}

/**
**********************************************************************************************************
* @ Function : UL60730_pc_wdt_stop
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the wdt stop
*
*
*
**********************************************************************************************************
*/
void UL60730_pc_wdt_stop(void)
{
    uint32_t reg_cfg = 0;

    reg_cfg = WDT->CR;
    reg_cfg &= ~(0x3f << 4);
    WDT->CR = (0x5A69 << 16) | (0x1A << 4) | reg_cfg;
}


/**
**********************************************************************************************************
* @ Function : UL60730_pc_post
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the pc check
*
*
*
**********************************************************************************************************
*/
uint32_t  UL60730_pc_post(void)
{
    uint32_t wdt_data_val;
    uint32_t wdt_control_val;

    uint32_t ui32valAA = 0xAAAAAAAAUL;
    uint32_t ui32val55 = 0x55555555UL;

    /* Save Watch-Dog Timer Register Prev-value */
    wdt_data_val = WDT->DR;				            /* Watch-dog Timer Data Register */
    wdt_control_val = WDT->CR;		                /* Watch-dog Timer Control Register */

    /* Set Watch-Dog Timer to 40us */
    UL60730_pc_wdt_set(5);

    /* PC count AAAAA */
    if(~ui32valAA != UL60730_pcAAAA(ui32valAA))
    {
        return	UL60730_PC_POST_FAIL;
    }

    /* PC count 55555 */
    if(~ui32val55 != UL60730_pc5555(ui32val55))
    {
        return UL60730_PC_POST_FAIL;
    }

    /* Disable Watch-Dog Timer */
    UL60730_pc_wdt_stop();

    /* Restore Watch-Dog Timer Register Prev-value */
    WDT->DR = wdt_data_val;				            /* Watch-dog Timer Data Register */
    WDT->CR = wdt_control_val;		                /* Watch-dog Timer Control Register */

    return  UL60730_PC_POST_OK;
}

/**
**********************************************************************************************************
* @ Function : UL60730_pc_bist
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the pc check
*
*
*
**********************************************************************************************************
*/
uint32_t  UL60730_pc_bist(void)
{
    uint32_t wdt_data_val;
    uint32_t wdt_control_val;

    uint32_t ui32valAA = 0xAAAAAAAAUL;
    uint32_t ui32val55 = 0x55555555UL;

    /* Save Watch-Dog Timer Register Prev-value */
    wdt_data_val = WDT->DR;			                /* Watch-dog Timer Data Register */
    wdt_control_val = WDT->CR;		                /* Watch-dog Timer Control Register */

    /* Set Watch-Dog Timer to 40us */
    UL60730_pc_wdt_set(5);

    /* PC count AAAAA */
    if(~ui32valAA != UL60730_pcAAAA(ui32valAA))
    {
        return	UL60730_PC_BIST_FAIL;
    }

    /* PC count 55555 */
    if(~ui32val55 != UL60730_pc5555(ui32val55))
    {
        return UL60730_PC_BIST_FAIL;
    }

    /* Disable Watch-Dog Timer */
    UL60730_pc_wdt_stop();

    /* Restore Watch-Dog Timer Register Prev-value */
    WDT->DR = wdt_data_val;				                /* Watch-dog Timer Data Register */
    WDT->CR = wdt_control_val;		                /* Watch-dog Timer Control Register */

    return  UL60730_PC_BIST_OK;
}


