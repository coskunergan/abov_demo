/**
 *******************************************************************************
 * @file        user_function.c
 * @author      ABOV R&D Division
 * @brief       A31T21x Timer Code for Application
 *
 * Copyright 2017 ABOV Semiconductor Co.,Ltd. All rights reserved.
 *
 * This file is licensed under terms that are found in the LICENSE file
 * located at Document directory.
 * If this file is delivered or shared without applicable license terms,
 * the terms of the BSD-3-Clause license shall be applied.
 * Reference: https://opensource.org/licenses/BSD-3-Clause
 ******************************************************************************/


#include "A31T21x.h"

#include "common.h"
#include "touch_lib.h"
#include "user_timer.h"
#include "user_function.h"
#if (UL60730_SELF_TEST_EN == 1)
#include "ul60730_lib_common_V01.h"
#endif

uint32_t ut_tick;

static uint16_t ut_set_flag;
static uint16_t ut_expire_flag;
static uint32_t ut_timer_1;
static uint32_t ut_timer_2;
static uint32_t ut_timer_3;
static uint32_t ut_timer_4;
static uint32_t ut_timer_5;
static uint32_t ut_timer_6;
static uint32_t ut_timer_7;
static uint32_t ut_timer_8;


void UT_Run_Timer(void)
{
    ut_timer_1 = 0;
    ut_timer_2 = 0;
    ut_timer_3 = 0;
    ut_timer_4 = 0;
    ut_timer_5 = 0;
    ut_timer_6 = 0;
    ut_timer_7 = 0;
    ut_timer_8 = 0;
    ut_set_flag = 0;
    ut_expire_flag = 0;
}

#if (0)
void Timer1_ISR(void)
{
    g_systick++;
}
#endif
#if (0)
/*************************************************************
  - FUNCTION & CLASS NAME
     void UT_Clear_Timer(u8 utimer)
     
  - DESCRIPTION
     
  - PARAMETER & RETURN
     return : 
     input1 : 
     input2 :
     
  - TRACEBILITY
     
*************************************************************/
void ut_InitParam(void)
{
    ut_timer_1 = 0;
    ut_timer_2 = 0;
    ut_timer_3 = 0;
    #if (0)
    ut_timer_4 = 0;
    ut_timer_5 = 0;
    ut_timer_6 = 0;
    ut_timer_7 = 0;
    ut_timer_8 = 0;
    #endif
    ut_set_flag = 0;
    ut_expire_flag = 0;
}
#endif


void SysTick_Handler(void)
{
#if (UL60730_SELF_TEST_EN == 1)
    if(UL60730_g.intr_post_en || UL60730_g.intr_bist_en)
    {
        UL60730_SYSTICK_ISR();
    }
    else
#endif
    {
        /* User Code */
        ut_tick++;
    }
}

/** *******************************************************************
 * @brief       set user-timer
 * @param[in]   utid : user-timer id
                timeout : timeout in milli second.
 * @return      void
 *
 *********************************************************************/
void UT_Set_Timer(uint16_t utid, uint32_t timeout)
{
    uint32_t ticks;

    ticks = ut_tick;
    
    switch (utid)
    {   
        case UT_INIT_DELAY : 
            ut_timer_1 = ticks + timeout;
            break;
        case UT_REVERSE : 
            ut_timer_2 = ticks + timeout;
            break;
        case UT_BASE_UPDATE: 
            ut_timer_3 = ticks + timeout;
            break;  
        case UT_HOLD_KEY_RELEASE: 
            ut_timer_4 = ticks + timeout;
            break;
        case UT_SLIDE_EVENT_HOLD: 
            ut_timer_5 = ticks + timeout;
            break;
        case UT_WHEEL_EVENT_HOLD: 
            ut_timer_6 = ticks + timeout;
            break;
        case UT_7: 
            ut_timer_7 = ticks + timeout;
            break;
        case UT_8: 
            ut_timer_8 = ticks + timeout;
            break;
        default: 
            break;
    }
    /* set timer-set flag and clear time-out flag */
    if(utid)
    {
        ut_set_flag |= utid;
        ut_expire_flag &= ~utid;
    }
}


#if (0)
/** *******************************************************************
 * @brief       get elapsed time
 * @param[in]   utid : user-timer id
 * @return      elap_ms : elapsed time
 *
 *********************************************************************/
u16 ut_GetElaps(u16 m_utid)
{
    u16 elap_ms;
    u32 dwCapt_ms;
    u32 dwTicks;

    dwTicks = g_systick;
    
    switch (m_utid)
    {   
        case UT_INIT_DELAY : 
            dwCapt_ms = s32_Capture_1;
            break;
        case UT_REVERSE : 
            dwCapt_ms = s32_Capture_2;
            break;
        case UT_BASE_HOLD: 
            dwCapt_ms = s32_Capture_3;
            break;              
        case UT_KEY_RELEASE: 
            dwCapt_ms = s32_Capture_4;
            break;
        case UT_5: 
            dwCapt_ms = s32_Capture_5;
            break;
        case UT_6: 
            dwCapt_ms = s32_Capture_6;
            break;
        case UT_7: 
            dwCapt_ms = s32_Capture_7;
            break;
        case UT_INIT_DELAY: 
            dwCapt_ms = s32_Capture_8;
            break;
        case UT_9: 
            dwCapt_ms = s32_Capture_9;
            break;
        default: 
            break;
    }
    
    if (dwTicks > dwCapt_ms)
    {
        if (dwTicks - dwCapt_ms > 65535)
        {
            elap_ms = 0xffff;
        }
        else
        {
            elap_ms = (u16)(dwTicks - dwCapt_ms);
        }
    }
    else
    {
        if (dwCapt_ms - dwTicks > 65535)
        {
            elap_ms = 0xffff;
        }
        else
        {
            elap_ms = (u16)(dwCapt_ms - dwTicks);
        }
    }

    return elap_ms;
}
#endif


#if (1)
/** *******************************************************************
 * @brief       get user-timer set infomation
 * @param[in]   none
 * @return      ut_set_flag
 *
 *********************************************************************/
uint16_t UT_Get_Status(void)
{
    return ut_set_flag;
}
#endif


/** *******************************************************************
 * @brief       clear user-timer set information & count
 * @param[in]   utid
 * @return      void
 *
 *********************************************************************/
void UT_Clear_Timer(uint16_t utid)
{
    /* clear user-timer */
    switch (utid)
    {       
        case UT_INIT_DELAY : 
            ut_timer_1 = 0;
            break;  
        case UT_REVERSE : 
            ut_timer_2 = 0;
            break;      
        case UT_BASE_UPDATE : 
            ut_timer_3 = 0;
            break;      
        case UT_HOLD_KEY_RELEASE : 
            ut_timer_4 = 0;
            break;
        case UT_SLIDE_EVENT_HOLD : 
            ut_timer_5 = 0;
            break;  
        case UT_WHEEL_EVENT_HOLD : 
            ut_timer_6 = 0;
            break;      
        case UT_7 : 
            ut_timer_7 = 0;
            break;             
        case UT_8 : 
            ut_timer_8 = 0;
            break;
        default: 
            break;
    }

    /* clear timer-set flag and time-out flag */
    if (utid)
    {
        ut_set_flag &= ~utid;
        ut_expire_flag &= ~utid;
    }
}


/** *******************************************************************
 * @brief       update user-timer expiration flag
 * @param[in]   none
 * @return      void
 *
 *********************************************************************/
static void UT_Check_Expire(void)
{
    uint16_t wFlag = 0;
    uint32_t systick;

    systick = ut_tick;

    if (ut_set_flag)
    {
        if (ut_set_flag & UT_INIT_DELAY)
        {
            if((ut_timer_1 <= systick) && ((systick-ut_timer_1) < 0x80000000))
            {
                ut_timer_1 = 0;
                wFlag |= UT_INIT_DELAY;
            }
        }
        if (ut_set_flag & UT_REVERSE)
        {
            if((ut_timer_2 <= systick) && ((systick-ut_timer_2) < 0x80000000))
            {
                ut_timer_2 = 0;
                wFlag |= UT_REVERSE;
            }
        }
        if (ut_set_flag & UT_BASE_UPDATE)
        {
            if((ut_timer_3 <= systick) && ((systick-ut_timer_3) < 0x80000000))
            {
                ut_timer_3 = 0;
                wFlag |= UT_BASE_UPDATE;
            }
        }
        if (ut_set_flag & UT_HOLD_KEY_RELEASE)
        {
            
            if((ut_timer_4 <= systick) && ((systick-ut_timer_4) < 0x80000000))
            {
                ut_timer_4 = 0;
                wFlag |= UT_HOLD_KEY_RELEASE;
            }
        }
        if (ut_set_flag & UT_SLIDE_EVENT_HOLD)
        {
            if((ut_timer_5 <= systick) && ((systick-ut_timer_5) < 0x80000000))
            {
                ut_timer_5 = 0;
                wFlag |= UT_SLIDE_EVENT_HOLD;
            }
        }
        if (ut_set_flag & UT_WHEEL_EVENT_HOLD)
        {
            if((ut_timer_6 <= systick) && ((systick-ut_timer_6) < 0x80000000))
            {
                ut_timer_6 = 0;
                wFlag |= UT_WHEEL_EVENT_HOLD;
            }
        }
        if (ut_set_flag & UT_7)
        {
            if((ut_timer_7 <= systick) && ((systick-ut_timer_7) < 0x80000000))
            {
                ut_timer_7 = 0;
                wFlag |= UT_7;
            }
        }
        if (ut_set_flag & UT_8)
        {
            if((ut_timer_8 <= systick) && ((systick-ut_timer_8) < 0x80000000))
            {
                ut_timer_8 = 0;
                wFlag |= UT_8;
            }
        }
        /* user-timer-out-flag set */
        if (wFlag)
        {
            ut_expire_flag |= wFlag;
        }
    }
}


/** *******************************************************************
 * @brief       update user-timer expiration information
 * @param[in]   utid : user-timer id
 * @return      rtn : if a user-timer is expired, return 1
                      else, return 0
 *
 *********************************************************************/
uint8_t UT_Is_Expired(uint16_t utid)
{
    uint8_t rtn;

    UT_Check_Expire();

    rtn = 0;
    /* if time-out flag is setted */
    if (ut_expire_flag)
    {
        if (utid)
        {
            if ((ut_expire_flag & utid) == utid)
            {
                rtn = 1;
                ut_expire_flag &= ~utid;    // clear time-out flag 
                ut_set_flag &= ~utid;
                UT_Clear_Timer(utid);           
            }
        }
    }
    
    return(rtn);
}


#if (0)
/** *******************************************************************
 * @brief       
 * @param[in]   
 * @return  
 *
 *********************************************************************/
void ut_SW_Start(u16 m_utid)    // SW: STOP WATCH
{
    u32 dwTicks;

    dwTicks = g_systick;
    
    switch (m_utid)
    {   
        case UT_INIT_DELAY : 
            ut_timer_1 = dwTicks;
            break;
        case UT_REVERSE : 
            ut_timer_2 = dwTicks;
            break;
        case UT_BASE_HOLD: 
            ut_timer_3 = dwTicks;
            break;              
        case UT_KEY_RELEASE: 
            ut_timer_4 = dwTicks;
            break;
        case UT_5: 
            ut_timer_5 = dwTicks;
            break;
        case UT_6: 
            ut_timer_6 = dwTicks;
            break;
        case UT_7: 
            ut_timer_7 = dwTicks;
            break;
        case UT_8: 
            ut_timer_8 = dwTicks;
            break;
        case UT_9: 
            s32_timer_9 = dwTicks;
            break;
        default: 
            break;
    }
    /* set timer-set flag and clear time-out flag */
    if(m_utid)
    {
        ut_set_flag |= m_utid;
        ut_expire_flag &= ~m_utid;
    }
}
/** *******************************************************************
 * @brief       
 * @param[in]   
 * @return  
 *
 *********************************************************************/
void ut_SW_GetLap(u16 m_utid)
{
    u32 dwTicks;

    dwTicks = g_systick;
    
    switch (m_utid)
    {   
        case UT_INIT_DELAY : 
            ut_timer_1 = dwTicks;            
            break;
        case UT_REVERSE : 
            ut_timer_2 = dwTicks;
            break;
        case UT_BASE_HOLD: 
            ut_timer_3 = dwTicks;
            break;              
        case UT_KEY_RELEASE: 
            ut_timer_4 = dwTicks;
            break;
        case UT_5: 
            ut_timer_5 = dwTicks;
            break;
        case UT_6: 
            ut_timer_6 = dwTicks;
            break;
        case UT_7: 
            ut_timer_7 = dwTicks;
            break;
        case UT_8: 
            ut_timer_8 = dwTicks;
            break;
        case UT_9: 
            s32_timer_9 = dwTicks;
            break;
        default: 
            break;
    }
    /* set timer-set flag and clear time-out flag */
    if(m_utid)
    {
        ut_set_flag |= m_utid;
        ut_expire_flag &= ~m_utid;
    }
}
#endif

