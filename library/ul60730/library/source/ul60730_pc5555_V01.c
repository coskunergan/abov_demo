/**
*******************************************************************************
* @file         UL60730_pc5555.c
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
 *******************************************************************************
 * @file        UL60730_pc5555.c
 * @brief       UL60730 Library
 * @author      ABOV R&D Division
 * @version     V1.0
 * @date        Feb. 2023
 *
 * Copyright 2023 ABOV Semiconductor Co.,Ltd. All rights reserved.
 *
 * This file is licensed under terms that are found in the LICENSE file
 * located at Document directory.
 * If this file is delivered or shared without applicable license terms,
 * the terms of the BSD-3-Clause license shall be applied.
 * Reference: https://opensource.org/licenses/BSD-3-Clause
 ******************************************************************************/

/**
**********************************************************************************************************
* @ Function : UL60730_pc5555
*
* @ Parameters
*			none
*
* @ Remarks
*
*			This function examines the source of the pc5555
*
*
*
**********************************************************************************************************
*/
#ifdef KEIL_CC              /* KEIL Compiler */
#pragma arm section code = "PC5555"
#endif

#ifdef IAR_CC               /* IAR Compiler */
#pragma location = "PC5555"
#endif
uint32_t UL60730_pc5555(uint32_t ui32Val55)
{
    ui32Val55 = (~ui32Val55);
    return ui32Val55;
}
#ifdef __KEIL_CC__          /* KEIL Compiler */
#pragma arm section code
#endif

