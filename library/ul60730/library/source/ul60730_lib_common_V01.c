/**
*******************************************************************************
* @file         UL60730_lib_common.c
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


//====================================================================================================

#define LIBRARY_VERSION     0x0001

#define A31T214_ID          0x0214
#define A31T216_ID          0x0216

#ifdef A31T214
#define MODEL_ID            A31T214_ID
#else
#define MODEL_ID            A31T216_ID
#endif

struct ul_global UL60730_g;

uint32_t UL60730_get_lib_version(void)
{
    return LIBRARY_VERSION;
}

uint32_t UL60730_get_model_id(void)
{
    return MODEL_ID;
}

//====================================================================================================

