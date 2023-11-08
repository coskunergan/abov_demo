/**
*******************************************************************************
* @file           ul60730_stack.c
* @author         ABOV R&D Division
* @brief          UL60730 Library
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

//=========================================================================
//	define
//=========================================================================
#define STACK_END				(0x20003C00)	    // RAM 16KB(0x4000) - 0x400(Stack Size)
#define STACK_PATTERN_AA		(0xAAAAAAAA)
#define STACK_PATTERN_55		(0x55555555)


/**
**********************************************************************************************************
* @ Function : UL60730_stack_post
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the stack setting
*
*
*
**********************************************************************************************************
*/
uint32_t UL60730_stack_post(void)
{
    uint32_t *stack = (uint32_t *)STACK_END;	       /* Pointer Last Stack */

    *stack++ = STACK_PATTERN_AA;				    /* Stack 0xAAAAAAAA Check */
    *stack++ = STACK_PATTERN_55;				    /* Stack 0x55555555 Check */

    return	UL60730_STACK_POST_OK;
}

/**
**********************************************************************************************************
* @ Function : UL60730_stack_bist
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the stack check
*
*
**********************************************************************************************************
*/
uint32_t UL60730_stack_bist(void)
{
    uint32_t *stack = (uint32_t *)STACK_END;	/* Pointer Last Stack */

    if(*stack++ != STACK_PATTERN_AA)				/* Stack 0xAAAAAAAA Check */
    {
        return	UL60730_STACK_BIST_FAIL;
    }
    if(*stack++ != STACK_PATTERN_55)				/* Stack 0x55555555 Check */
    {
        return	UL60730_STACK_BIST_FAIL;
    }

    return	UL60730_STACK_BIST_OK;
}

