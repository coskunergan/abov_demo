/**
*******************************************************************************
* @file         UL60730_pcAAAA.c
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
* @ Function : UL60730_pcAAAA
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the pcAAAA
*
*
*
**********************************************************************************************************
*/
#ifdef KEIL_CC        			 /* KEIL Compiler */
#pragma arm section code = "PCAAAA"
#endif

#ifdef IAR_CC         			 /* IAR Compiler */
#pragma location =  "PCAAAA"
#endif
uint32_t UL60730_pcAAAA(uint32_t ui32ValAA)
{
    ui32ValAA = (~ui32ValAA);

    return ui32ValAA;
}
#ifdef __KEIL_CC__              /* KEIL Compiler */
#pragma arm section code
#endif

