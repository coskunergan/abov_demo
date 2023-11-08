/**
*******************************************************************************
* @file         UL60730_ram.c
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


//=========================================================================
//	define
//=========================================================================
#define	RAM_ADDR_START	    (0x20000000)
#define	RAM_ADDR_SIZE		(0x4000)	            // A31T21x = 16KB SRAM


/**
**********************************************************************************************************
* @ Function : UL60730_ram_post
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the ram setting
*
*
*
**********************************************************************************************************
*/
uint32_t UL60730_ram_post(void)
{
    uint32_t i;
    uint32_t ram_addr;

    /* Set ram start address */
    UL60730_g.ram_check_addr = RAM_ADDR_START;
    ram_addr = RAM_ADDR_START;

    /* Check with marchC algorithm */
    for(i = 0; i < (RAM_ADDR_SIZE / sizeof(uint32_t)); i++)
    {
        if(UL60730_ram_marchC_check(ram_addr) != UL60730_RAM_MARCH_OK)
        {
            return UL60730_RAM_POST_FAIL;
        }
        else
        {
            ram_addr += 4;	                        /* increase ram address */
        }
    }

    return UL60730_RAM_POST_OK;
}

/**
**********************************************************************************************************
* @ Function : UL60730_ram_bist
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the ram check
*
*
**********************************************************************************************************
*/
uint32_t UL60730_ram_bist(void)
{
    /* Check with marchC algorithm */
    if(UL60730_ram_marchC_check(UL60730_g.ram_check_addr) != UL60730_RAM_MARCH_OK)
    {
        return UL60730_RAM_BIST_FAIL;
    }
    else
    {
        /* increase ram address */
        UL60730_g.ram_check_addr += 4;

        /* ram address end */
        if(UL60730_g.ram_check_addr >= (RAM_ADDR_START + RAM_ADDR_SIZE))
        {
            UL60730_g.ram_check_addr = RAM_ADDR_START;
        }
    }

    return UL60730_RAM_BIST_OK;
}

