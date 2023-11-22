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
const uint32_t UL60730_checksum __attribute__((at(0x0003FFFC))) = 0x08E25451;
#define UL60730_checksum_addr  ((uint32_t *) 0x0003FFFC)
#elif defined(A31T214)  	/* A31T214 */
const uint32_t UL60730_checksum __attribute__((at(0x0001FFFC))) = 0x4897A11B;
#define UL60730_checksum_addr  ((uint32_t *) 0x0001FFFC)
#endif
#endif

#ifdef IAR_CC                                       /* IAR Compiler */
#if defined(A31T216) 		                        /* A31T216 */
const uint32_t UL60730_checksum @ 0x0003FFFC = 0xAD4CD400;
#define UL60730_checksum_addr  ((uint32_t *) 0x0003FFFC)
#elif defined(A31T214) 	                            /* A31T214 */
const uint32_t UL60730_checksum @ 0x0001FFFC = 0x1301FC7A;
#define UL60730_checksum_addr  ((uint32_t *) 0x0001FFFC)
#endif
#endif


/**
***************************************************************************************************************
*
*                                       USER FUNCTION
*
***************************************************************************************************************/

#ifdef A31T216
#define USER1_ROM_START         (0x00000000)        /* USER1 start address */
#define USER1_ROM_END           (0x00019FFF)        /* USER1 end address */
#define USER1_ROM_LEN           (0x0001A000)        /* USER1 length */

#define PCAAAA_ROM_START        (0x0001AAA8)        /* PCAAAA start address */
#define PCAAAA_ROM_END          (0x0001AAAF)        /* PCAAAA end address */
#define PCAAAA_ROM_LEN          (0x00000008)        /* PCAAAA length */

#define USER2_ROM_START         (0x0001B000)        /* USER2 start address */
#define USER2_ROM_END           (0x00024FFF)        /* USER2 end address */
#define USER2_ROM_LEN           (0x0000A000)        /* USER2 length */

#define PC5555_ROM_START        (0x00025554)        /* PC5555 start address */
#define PC5555_ROM_END          (0x0002555B)        /* PC5555 end address */
#define PC5555_ROM_LEN          (0x00000008)        /* PC5555 length */

#define USER3_ROM_START         (0x00026000)        /* USER3 start address */
#define USER3_ROM_END           (0x0003BFFF)        /* USER3 end address */
#define USER3_ROM_LEN           (0x00016000)        /* USER3 length */

#define CLASSB_ROM_START        (0x0003C000)        /* CLASSB start address */
#define CLASSB_ROM_END          (0x0003EFFF)        /* CLASSB end address */
#define CLASSB_ROM_LEN          (0x00003000)        /* CLASSB length */

#define CRC32_CHECK_LEN         (0x00000004)        /* ROM CRC len */

#else   // A31T214
#define USER1_ROM_START         (0x00000000)        /* USER1 start address */
#define USER1_ROM_END           (0x00009FFF)        /* USER1 end address */
#define USER1_ROM_LEN           (0x0000A000)        /* USER1 length */

#define PCAAAA_ROM_START        (0x0000AAA8)        /* PCAAAA start address */
#define PCAAAA_ROM_END          (0x0000AAAF)        /* PCAAAA end address */
#define PCAAAA_ROM_LEN          (0x00000008)        /* PCAAAA length */

#define USER2_ROM_START         (0x0000B000)        /* USER2 start address */
#define USER2_ROM_END           (0x00014FFF)        /* USER2 end address */
#define USER2_ROM_LEN           (0x0000A000)        /* USER2 length */

#define PC5555_ROM_START        (0x00015554)        /* PC5555 start address */
#define PC5555_ROM_END          (0x0001555B)        /* PC5555 end address */
#define PC5555_ROM_LEN          (0x00000008)        /* PC5555 length */

#define USER3_ROM_START         (0x00016000)        /* USER3 start address */
#define USER3_ROM_END           (0x0001BFFF)        /* USER3 end address */
#define USER3_ROM_LEN           (0x00006000)        /* USER3 length */

#define CLASSB_ROM_START        (0x0001C000)        /* CLASSB start address */
#define CLASSB_ROM_END          (0x0001EFFF)        /* CLASSB end address */
#define CLASSB_ROM_LEN          (0x00003000)        /* CLASSB length */

#define CRC32_CHECK_LEN         (0x00000004)        /* ROM CRC len */
#endif


uint32_t UL60730_rom_post_user(void)
{
    uint32_t CRC32_rom = 0;

    /* Set rom crc value */
    UL60730_g.rom_cal_temp = 0UL;

    /* Set rom start addres */
    UL60730_g.rom_check_addr = USER1_ROM_START;

    /* Check rom-crc */
    CRC32_rom = UL60730_CRC32Gen(0x00000000, (uint8_t *)USER1_ROM_START, USER1_ROM_LEN);
    CRC32_rom = UL60730_CRC32Gen(CRC32_rom, (uint8_t *)USER2_ROM_START, USER2_ROM_LEN);
    CRC32_rom = UL60730_CRC32Gen(CRC32_rom, (uint8_t *)USER3_ROM_START, USER3_ROM_LEN);

    CRC32_rom = UL60730_CRC32Gen(CRC32_rom, (uint8_t *)CLASSB_ROM_START, CLASSB_ROM_LEN);
    CRC32_rom = UL60730_CRC32Gen(CRC32_rom, (uint8_t *)PC5555_ROM_START, PC5555_ROM_LEN);
    CRC32_rom = UL60730_CRC32Gen(CRC32_rom, (uint8_t *)PCAAAA_ROM_START, PCAAAA_ROM_LEN);

    UL60730_g.rom_check_target = *UL60730_checksum_addr;
    UL60730_g.rom_check_result = CRC32_rom;

    if(CRC32_rom != *UL60730_checksum_addr)
    {
        return UL60730_ROM_POST_FAIL;
    }
    else
    {
        return UL60730_ROM_POST_OK;
    }
}


uint32_t UL60730_rom_bist_user(void)
{
    /* Check selfTest count */
    UL60730_g.rom_cal_temp = UL60730_CheckCRC32_run(UL60730_g.rom_cal_temp, UL60730_g.rom_check_addr, CRC32_CHECK_LEN);     /*crc32 rom */
    UL60730_g.rom_check_addr += CRC32_CHECK_LEN;

    if(UL60730_g.rom_check_addr >= CLASSB_ROM_END)
    {
        UL60730_g.rom_cal_temp = UL60730_CRC32Gen(UL60730_g.rom_cal_temp, (uint8_t *)PC5555_ROM_START, PC5555_ROM_LEN);   /*PC5555*/
        UL60730_g.rom_cal_temp = UL60730_CRC32Gen(UL60730_g.rom_cal_temp, (uint8_t *)PCAAAA_ROM_START, PCAAAA_ROM_LEN);   /*PCAAAA*/

        UL60730_g.rom_check_target = *UL60730_checksum_addr;
        UL60730_g.rom_check_result = UL60730_g.rom_cal_temp;

        if(UL60730_g.rom_cal_temp != *UL60730_checksum_addr)       /* crc32 value */
        {
            return UL60730_ROM_BIST_FAIL;
        }

        UL60730_g.rom_cal_temp = 0UL;                               /* rom crc value init */
        UL60730_g.rom_check_addr = USER1_ROM_START;                  /* rom crc address init */
    }
    else if((UL60730_g.rom_check_addr >= USER3_ROM_END) && (UL60730_g.rom_check_addr < (USER3_ROM_END + CRC32_CHECK_LEN)))
    {
        UL60730_g.rom_check_addr = CLASSB_ROM_START;
    }
    else if((UL60730_g.rom_check_addr >= USER2_ROM_END) && (UL60730_g.rom_check_addr < (USER2_ROM_END + CRC32_CHECK_LEN)))
    {
        UL60730_g.rom_check_addr = USER3_ROM_START;
    }
    else if((UL60730_g.rom_check_addr >= USER1_ROM_END) && (UL60730_g.rom_check_addr < (USER1_ROM_END + CRC32_CHECK_LEN)))
    {
        UL60730_g.rom_check_addr = USER2_ROM_START;
    }

    return UL60730_ROM_BIST_OK;
}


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
    if(function_sel & USE_UL60730_REGISTER_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_REGISTER_POST \t : ");
#endif

        __disable_irq();
        check_result = UL60730_register_post();
        __enable_irq();

        if(check_result != UL60730_REGISTER_POST_OK)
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
    if(function_sel & USE_UL60730_PC_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_PC_POST \t\t : ");
#endif

        check_result = UL60730_pc_post();

        if(check_result != UL60730_PC_POST_OK)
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
    if(function_sel & USE_UL60730_STACK_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_STACK_POST \t\t : ");
#endif
        check_result = UL60730_stack_post();

        if(check_result != UL60730_STACK_POST_OK)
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
    if(function_sel & USE_UL60730_CLOCK_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_CLOCK_POST \t\t : ");
#endif
        __disable_irq();
        check_result = UL60730_clock_monitor_post();
        __enable_irq();

        if(check_result != UL60730_CLOCK_POST_OK)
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
    if(function_sel & USE_UL60730_ROM_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_ROM_POST \t\t : ");
#endif

#if 0
        check_result = UL60730_rom_post((uint32_t *)UL60730_checksum_addr);
#else
        check_result = UL60730_rom_post_user();
#endif

        if(check_result != UL60730_ROM_POST_OK)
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
    if(function_sel & USE_UL60730_RAM_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_RAM_POST \t\t : ");
#endif

        check_result = UL60730_ram_post();

        if(check_result != UL60730_RAM_POST_OK)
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
    if(function_sel & USE_UL60730_INTR_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_INTR_POST \t\t : ");
#endif

        __enable_irq();
        check_result = UL60730_interrupt_post();

        if(check_result != UL60730_INTR_POST_OK)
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
    if(function_sel & USE_UL60730_TOUCH_IP_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_TOUCH_IP_POST \t : ");
#endif

        __enable_irq();
        check_result = UL60730_touch_ip_post(ts_total_ch);

        if(check_result != UL60730_TOUCH_IP_POST_OK)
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
    if(function_sel & USE_UL60730_TOUCH_CH_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_TOUCH_CH_POST \t : ");
#endif
        __enable_irq();
        check_result = UL60730_touch_ch_post(ts_total_ch);

        if(check_result != UL60730_TOUCH_CH_POST_OK)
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
    if(function_sel & USE_UL60730_TOUCH_REG_POST)
    {
#if ((CONFIG_DEBUG == 1) && (UL60730_DBG_MSG_EN == 1))
        LOG("USE_UL60730_TOUCH_REG_POST \t : ");
#endif
        __enable_irq();
        check_result = UL60730_touch_reg_post(ts_total_ch);

        if(check_result != UL60730_TOUCH_REG_POST_OK)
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

    if(function_sel & USE_UL60730_REGISTER_BIST)
    {
        __disable_irq();
        check_result = UL60730_register_bist();
        __enable_irq();

        if(check_result != UL60730_REGISTER_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if(function_sel & USE_UL60730_PC_BIST)
    {
        check_result = UL60730_pc_bist();

        if(check_result != UL60730_PC_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if(function_sel & USE_UL60730_STACK_BIST)
    {
        check_result = UL60730_stack_bist();

        if(check_result != UL60730_STACK_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if(function_sel & USE_UL60730_CLOCK_BIST)
    {
        __disable_irq();
        check_result = UL60730_clock_monitor_bist();
        __enable_irq();

        if(check_result != UL60730_CLOCK_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if(function_sel & USE_UL60730_ROM_BIST)
    {
#if 0
        check_result = UL60730_rom_bist(UL60730_checksum);
#else
        check_result = UL60730_rom_bist_user();
#endif
        if(check_result != UL60730_ROM_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if(function_sel & USE_UL60730_RAM_BIST)
    {
        check_result = UL60730_ram_bist();

        if(check_result != UL60730_RAM_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if(function_sel & USE_UL60730_INTR_BIST)
    {
        /* Interrupt ----------------------------------------------------*/

        __enable_irq();
        check_result = UL60730_interrupt_bist();

        if(check_result != UL60730_INTR_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if(function_sel & USE_UL60730_TOUCH_IP_BIST)
    {
        __enable_irq();
        check_result = UL60730_touch_ip_bist(ts_total_ch);

        if(check_result != UL60730_TOUCH_IP_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if(function_sel & USE_UL60730_TOUCH_CH_BIST)
    {
        __enable_irq();
        check_result = UL60730_touch_ch_bist(ts_total_ch);

        if(check_result != UL60730_TOUCH_CH_BIST_OK)
        {
            UL60730_selfTest_fail(reset_en);

            return check_result;
        }
    }

    if(function_sel & USE_UL60730_TOUCH_REG_BIST)
    {
        __enable_irq();
        check_result = UL60730_touch_reg_bist(ts_total_ch);

        if(check_result != UL60730_TOUCH_REG_BIST_OK)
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

