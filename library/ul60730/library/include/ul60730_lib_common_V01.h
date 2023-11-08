/**
*******************************************************************************
* @file         ul60730_lib_common.h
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


#ifndef __UL60730_SELFTEST_LIB_HEADERS_H__
#define __UL60730_SELFTEST_LIB_HEADERS_H__

#include <stdint.h>
#include "a31t21x.h"


//=========================================================================
//  Fault Check Result
//=========================================================================

/* Self-test Common */
#define USE_UL60730_FAULT_CHECK_POST_OK     ((uint32_t)0)
#define USE_UL60730_FAULT_CHECK_BIST_OK     ((uint32_t)1)

/* CPU Registers Self-test */
#define UL60730_REGISTER_POST_OK            ((uint32_t)2)
#define UL60730_REGISTER_POST_FAIL          ((uint32_t)3)
#define UL60730_REGISTER_BIST_OK            ((uint32_t)4)
#define UL60730_REGISTER_BIST_FAIL          ((uint32_t)5)

/* CPU PC Self-test */
#define UL60730_PC_POST_OK                  ((uint32_t)6)
#define UL60730_PC_POST_FAIL                ((uint32_t)7)
#define UL60730_PC_BIST_OK                  ((uint32_t)8)
#define UL60730_PC_BIST_FAIL                ((uint32_t)9)

/* Stack Self-test */
#define UL60730_STACK_POST_OK               ((uint32_t)10)
#define UL60730_STACK_POST_FAIL             ((uint32_t)11)
#define UL60730_STACK_BIST_OK               ((uint32_t)12)
#define UL60730_STACK_BIST_FAIL             ((uint32_t)13)

/* Clock Monitoring Self-test */
#define UL60730_CLOCK_POST_OK               ((uint32_t)14)
#define UL60730_CLOCK_POST_FAIL             ((uint32_t)15)
#define UL60730_CLOCK_BIST_OK               ((uint32_t)16)
#define UL60730_CLOCK_BIST_FAIL             ((uint32_t)17)

/* ROM Self-test */
#define UL60730_ROM_POST_OK                 ((uint32_t)18)
#define UL60730_ROM_POST_FAIL               ((uint32_t)19)
#define UL60730_ROM_BIST_OK                 ((uint32_t)20)
#define UL60730_ROM_BIST_FAIL               ((uint32_t)21)

/* RAM Self-test */
#define UL60730_RAM_POST_OK                 ((uint32_t)22)
#define UL60730_RAM_POST_FAIL               ((uint32_t)23)
#define UL60730_RAM_BIST_OK                 ((uint32_t)24)
#define UL60730_RAM_BIST_FAIL               ((uint32_t)25)
#define UL60730_RAM_MARCH_OK                ((uint32_t)0)

/* Interrupt Self Test */       
#define UL60730_INTR_POST_OK                ((uint32_t)26)
#define UL60730_INTR_POST_FAIL              ((uint32_t)27)
#define UL60730_INTR_BIST_OK                ((uint32_t)28)
#define UL60730_INTR_BIST_FAIL              ((uint32_t)29)
#define UL60730_INTR_CHECK_OK               ((uint32_t)30)
#define UL60730_INTR_CHECK_ERROR            ((uint32_t)31)

/* Touch Self-Test */
#define UL60730_TOUCH_IP_POST_OK            ((uint32_t)32)
#define UL60730_TOUCH_IP_POST_FAIL          ((uint32_t)33)
#define UL60730_TOUCH_IP_BIST_OK            ((uint32_t)34)
#define UL60730_TOUCH_IP_BIST_FAIL          ((uint32_t)35)

#define UL60730_TOUCH_CH_POST_OK            ((uint32_t)36)
#define UL60730_TOUCH_CH_POST_FAIL          ((uint32_t)37)
#define UL60730_TOUCH_CH_BIST_OK            ((uint32_t)38)
#define UL60730_TOUCH_CH_BIST_FAIL          ((uint32_t)39)

#define UL60730_TOUCH_REG_POST_OK           ((uint32_t)40)
#define UL60730_TOUCH_REG_POST_FAIL         ((uint32_t)41)
#define UL60730_TOUCH_REG_BIST_OK           ((uint32_t)42)
#define UL60730_TOUCH_REG_BIST_FAIL         ((uint32_t)43)


//=========================================================================
//  define
//=========================================================================

#if !defined(BIT)
#define BIT(n)                  (1 << (n))
#endif

#define UL_SCU_PPCLKSR_TIMER_POS            (0x0001UL<<22)      /* SCU_PPCLKSR<T1xCLK> */
#define UL_SCU_TARGET                       (0x00000000UL)      /* Target SCU register value */
#define UL_TIMER10_CNT_TARGET               (0x00000120UL)      /* Target timer10 register value */
#define UL_TIMER11_CNT_1ms_MAX              (0x0000000AUL)      /* timer11 interrupt 10 max */
#define UL_TIMER1n_CR_CLK                   (0x0UL<<14)         /* Timer1n Clock Selection bit */
#define UL_TIMER1n_CR_MS                    (0x0UL<<12)         /* Timer1n Operation Mode Selection bit */
#define UL_TIMER1n_CR_ECE                   (0x0UL<<11)         /* Timer1n External Clock Edge Selection bit */
#define UL_TIMER1n_CR_OPOL                  (0x1UL<<8)          /* Timer1n Polarity Selection bit */
#define UL_TIMER1n_CR_MIEN                  (0x1UL<<5)          /* Timer1n Match Interrupt Enable bit */
#define UL_TIMER1n_CR_MIFLAG                (0x1UL<<3)          /* Timer1n Match Interrupt Flag bit */




//=========================================================================
//  UL60730_library_common
//=========================================================================

extern uint32_t UL60730_get_lib_version(void);
extern uint32_t UL60730_get_model_id(void);

//=========================================================================
//  UL60730_clock function
//=========================================================================

extern uint32_t UL60730_clock_monitor_post(void);
extern uint32_t UL60730_clock_monitor_bist(void);

extern void UL60730_clock_check_back_up(void);
extern void UL60730_clock_check_retore(void);
extern void UL60730_clock_systick_start(void);
extern void UL60730_clock_systick_stop(void);
extern void UL60730_clock_timer10_start(void);
extern void UL60730_clock_timer10_stop(void);
extern void UL60730_clock_timer10_reg_set(uint32_t frt_period);

//=========================================================================
//  UL60730_pc function
//=========================================================================

extern uint32_t UL60730_pc_post(void);
extern uint32_t UL60730_pc_bist(void);
extern uint32_t UL60730_pcAAAA(uint32_t ui32ValAA);
extern uint32_t UL60730_pc5555(uint32_t ui32Val55);

extern void UL60730_pc_wdt_set(uint32_t wdt_period);
extern void UL60730_pc_wdt_stop(void);

//=========================================================================
//  UL60730_ram function
//=========================================================================

extern uint32_t UL60730_ram_post(void);
extern uint32_t UL60730_ram_bist(void);
extern uint32_t UL60730_ram_marchC_check(uint32_t addr); 

//=========================================================================
//  UL60730_rom function
//=========================================================================

extern uint32_t UL60730_rom_post(uint32_t target_checksum);
extern uint32_t UL60730_rom_bist(uint32_t target_checksum);

extern uint32_t UL60730_CRC32Gen(uint32_t seed, uint8_t *p_data, uint32_t size);
extern uint32_t UL60730_CheckCRC32_run(uint32_t crc_polynom, uint32_t crc_addr_start, uint32_t crc_size);

//=========================================================================
//  UL60730_register function
//=========================================================================

extern uint8_t UL60730_register_post(void); 
extern uint8_t UL60730_register_bist(void); 

//=========================================================================
//  UL60730_stack function
//=========================================================================

extern uint32_t UL60730_stack_post(void);
extern uint32_t UL60730_stack_bist(void);

//=========================================================================
//  UL60730_interrupt function
//=========================================================================

extern uint32_t UL60730_interrupt_post(void);
extern uint32_t UL60730_interrupt_bist(void);
extern void UL60730_SYSTICK_ISR(void);
extern void UL60730_TIMER10_ISR(void);

extern void UL60730_interrupt_check_back_up(void);
extern void UL60730_timer10_reg_set(uint32_t frt_period);
extern void UL60730_interrupt_check_retore(void);
extern uint32_t UL60730_systick_cnt_check(void);
extern uint32_t UL60730_timer10_cnt_check(void);
extern void UL60730_systick_start(void);
extern void UL60730_systick_stop(void);
extern void UL60730_timer10_start(void);
extern void UL60730_timer10_stop(void);

//=========================================================================
//  UL60730_touch function
//=========================================================================

extern void UL60730_TOUCH_ISR(void);
extern uint32_t UL60730_touch_ip_post(uint32_t all_ch);
extern uint32_t UL60730_touch_ip_bist(uint32_t all_ch);
extern uint32_t UL60730_touch_ch_post(uint32_t all_ch);
extern uint32_t UL60730_touch_ch_bist(uint32_t all_ch);
extern uint32_t UL60730_touch_reg_post(uint32_t all_ch);
extern uint32_t UL60730_touch_reg_bist(uint32_t all_ch);

extern void UL60730_Set_TS_IO(uint32_t ch, uint8_t mode);
extern void UL60730_backup_touch_setting(void);
extern void UL60730_restore_touch_setting(void);


//====================================================================================================

struct ul_global{
    uint32_t rom_cal_temp; 
    uint32_t rom_check_addr;
    uint32_t rom_check_result;
    uint32_t rom_check_target;
    uint32_t ram_check_addr;

    uint32_t intr_timer10_cnt_temp; 
    uint32_t intr_timer10_cnt_result;    
    uint32_t intr_systick_cnt_temp;    
    uint32_t intr_systick_cnt_result;    
    uint32_t intr_check_result;    
    uint32_t intr_check_time;    
    uint32_t intr_post_en;
    uint32_t intr_bist_en;

    uint32_t backup_scu_reg[5];
    uint32_t backup_timer10_reg[4];
    uint32_t backup_systick_reg[3];
    uint32_t backup_nvic_reg[2];   

    uint32_t clock_systick_start_cnt;    
    uint32_t clock_systick_end_cnt;    
    uint32_t clock_systick_delta_cnt;    
    uint32_t clock_check_time;    

    uint32_t touch_ip_rawdata[2][2];                // [CS_xx] [FREQ_x]
    uint32_t touch_ip_1pf_delta[2];                 // [FREQ_X]
    uint32_t touch_ip_check_time;

    uint32_t touch_ch_rawdata[24][2];               // [CS_xx] [FREQ_x]
    uint32_t touch_ch_check_time;
    uint32_t touch_ch_idx_bit;
    uint32_t touch_ch_idx_val;

    uint32_t touch_isr_get_idx_val;
    uint32_t touch_isr_get_rawdata[2];              // [FREQ_X]
    uint32_t touch_isr_en;
    uint32_t backup_touch_reg[0x11];                
    uint32_t backup_sco_reg[24];                    // [CS_xx]

    uint32_t touch_reg_rawdata_max[24][2];          // [CS_xx] [FREQ_x]
    uint32_t touch_reg_rawdata_min[24][2];          // [CS_xx] [FREQ_x]
    uint32_t touch_reg_idx_bit;                
    uint32_t touch_reg_idx_val;                
    uint32_t touch_reg_check_time;                
} ;

extern struct ul_global UL60730_g;

//====================================================================================================


#endif 
