/**
*******************************************************************************
* @file         self_test.c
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

 
#include "self_test.h"
#include "ul60730_lib_common_V01.h"
//#include "debug_log.h"
#include "a31t21x_gpio.h"

#ifdef KEIL_CC          	                        /* KEIL Compiler */
#if defined(A31T216)    	                        /* A31T216 */          
    const uint32_t UL60730_checksum __attribute__((at(0x0003FFFC))) = 0xF0AC2BF3; 
#elif defined(A31T214)  	/* A31T214 */
    const uint32_t UL60730_checksum __attribute__((at(0x0001FFFC))) = 0xBBF88890; 
#endif 
#endif

#ifdef IAR_CC                                       /* IAR Compiler */
#if defined(A31T216) 		                        /* A31T216 */
    const uint32_t UL60730_checksum @ 0x0003FFFC = 0xAD4CD400;
#elif defined(A31T214) 	                            /* A31T214 */
    const uint32_t UL60730_checksum @ 0x0001FFFC = 0x1301FC7A;
#endif
#endif

/**********************************************************************
 * @brief       UL60730 Power on Self Test
 * @param[in]   None
 * @return      None
 *
 **********************************************************************/
uint32_t UL60730_selfTest_POST(uint32_t function_sel, uint32_t ts_total_ch, uint8_t reset_en)
{
    uint32_t check_result;

    check_result = USE_UL60730_FAULT_CHECK_POST_OK;
    
    /* CPU Registers ------------------------------------------------------*/    
    if (function_sel & USE_UL60730_REGISTER_POST)
    {
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("USE_UL60730_REGISTER_POST \t : ");
        #endif

        __disable_irq();
        check_result = UL60730_register_post();
        __enable_irq();
            
        if (check_result != UL60730_REGISTER_POST_OK)
        {
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
        #endif
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
        #endif
    }

    /* CPU PC -------------------------------------------------------*/
    if (function_sel & USE_UL60730_PC_POST)
    {
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_PC_POST \t\t : ");
    #endif
        
        check_result = UL60730_pc_post();
            
        if (check_result != UL60730_PC_POST_OK)
        {
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
        #endif
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
        #endif
    }

    /* Stack ----------------------------------------------------*/
    if (function_sel & USE_UL60730_STACK_POST)
    {
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_STACK_POST \t\t : ");
    #endif
        check_result = UL60730_stack_post();
            
        if (check_result != UL60730_STACK_POST_OK)
        {
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
        #endif
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
        #endif
    }

    /* Clock Monitoring ----------------------------------------------------*/
    if (function_sel & USE_UL60730_CLOCK_POST)
    {
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_CLOCK_POST \t\t : ");
    #endif
        __disable_irq();
        check_result = UL60730_clock_monitor_post();
        __enable_irq();
      
        if (check_result != UL60730_CLOCK_POST_OK)
        {
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
        #endif
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
        #endif
    }


    /* ROM --------------------------------------------------*/
    if (function_sel & USE_UL60730_ROM_POST)
    {
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_ROM_POST \t\t : ");
    #endif

        check_result = UL60730_rom_post(UL60730_checksum);
             
        if (check_result != UL60730_ROM_POST_OK)
        {
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
        #endif
            UL60730_selfTest_fail(reset_en);

           return check_result;
        }
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
        #endif
    }

    /* RAM  ----------------------------------------------------------*/
    if (function_sel & USE_UL60730_RAM_POST)
    {
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_RAM_POST \t\t : ");
    #endif

        check_result = UL60730_ram_post();
        
        if (check_result != UL60730_RAM_POST_OK)
        {
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
        #endif
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
        #endif
    }

    /* Interrupt ----------------------------------------------------*/
    if (function_sel & USE_UL60730_INTR_POST)
    {
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_INTR_POST \t\t : ");
    #endif

        __enable_irq();
        check_result = UL60730_interrupt_post();
        
        if (check_result != UL60730_INTR_POST_OK)
        {
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
    #endif
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
    #endif
    }

    /* touch IP ----------------------------------------------------*/
    if (function_sel & USE_UL60730_TOUCH_IP_POST)
    {
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_TOUCH_IP_POST \t : ");
    #endif

        __enable_irq();
        check_result = UL60730_touch_ip_post(ts_total_ch);
        
        if (check_result != UL60730_TOUCH_IP_POST_OK)
        {
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
        #endif
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
        #endif
    }

    /* touch CH ----------------------------------------------------*/
    if (function_sel & USE_UL60730_TOUCH_CH_POST)
    {
    #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_TOUCH_CH_POST \t : ");
    #endif
        __enable_irq();
        check_result = UL60730_touch_ch_post(ts_total_ch);
    
        if (check_result != UL60730_TOUCH_CH_POST_OK)
        {
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
        #endif
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
        #if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
        #endif
    }

    /* touch REG ----------------------------------------------------*/
    if (function_sel & USE_UL60730_TOUCH_REG_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_TOUCH_REG_POST \t : ");
#endif
        __enable_irq();
        check_result = UL60730_touch_reg_post(ts_total_ch);
    
        if (check_result != UL60730_TOUCH_REG_POST_OK)
        {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
            LOG("FAIL\n\r");
#endif
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        else
        {
            LOG("PASS\n\r");
        }
#endif
    }

    check_result = USE_UL60730_FAULT_CHECK_POST_OK;
    
    return check_result;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/**********************************************************************
 * @brief       UL60730 Built In Self Test
 * @param[in]   None
 * @return      None
 *
 **********************************************************************/
uint32_t UL60730_selfTest_BIST(uint32_t function_sel, uint32_t ts_total_ch, uint8_t reset_en)
{
    uint32_t check_result;

    check_result = USE_UL60730_FAULT_CHECK_BIST_OK;
    
    if (function_sel & USE_UL60730_REGISTER_BIST)
    {
        __disable_irq();
        check_result = UL60730_register_bist();
        __enable_irq();
        
        if (check_result != UL60730_REGISTER_BIST_OK)
        {        
            UL60730_selfTest_fail(reset_en);            
            
            return check_result;
        }
    }

    if (function_sel & USE_UL60730_PC_BIST)
    {
        check_result = UL60730_pc_bist();
            
        if (check_result != UL60730_PC_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if (function_sel & USE_UL60730_STACK_BIST)
    {
        check_result = UL60730_stack_bist();
            
        if (check_result != UL60730_STACK_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }
    
    if (function_sel & USE_UL60730_CLOCK_BIST)
    {
        __disable_irq();
        check_result = UL60730_clock_monitor_bist();
        __enable_irq();
       
        if (check_result != UL60730_CLOCK_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
    }

    if (function_sel & USE_UL60730_ROM_BIST)
    {
        check_result = UL60730_rom_bist(UL60730_checksum);        
        if (check_result != UL60730_ROM_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if (function_sel & USE_UL60730_RAM_BIST)
    {
        check_result = UL60730_ram_bist();

        if (check_result != UL60730_RAM_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);
            
            return check_result;
        }
    }

    if (function_sel & USE_UL60730_INTR_BIST)
    {
        /* Interrupt ----------------------------------------------------*/

        __enable_irq();
        check_result = UL60730_interrupt_bist();
        
        if (check_result != UL60730_INTR_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if (function_sel & USE_UL60730_TOUCH_IP_BIST)
    {
        __enable_irq();
        check_result = UL60730_touch_ip_bist(ts_total_ch);
        
        if (check_result != UL60730_TOUCH_IP_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if (function_sel & USE_UL60730_TOUCH_CH_BIST)
    {
        __enable_irq();
        check_result = UL60730_touch_ch_bist(ts_total_ch);
        
        if (check_result != UL60730_TOUCH_CH_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if (function_sel & USE_UL60730_TOUCH_REG_BIST)
    {
        __enable_irq();
        check_result = UL60730_touch_reg_bist(ts_total_ch);
        
        if (check_result != UL60730_TOUCH_REG_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    check_result = USE_UL60730_FAULT_CHECK_BIST_OK;
    
    return check_result;
}


//////////////////////////////////////////////////////////////////////////////////////
void UL60730_selfTest_fail(uint8_t reset_en)
{
    if(reset_en)
    {
        NVIC_SystemReset();
    }
}

