/**
 *******************************************************************************
 * @file        user_led.h
 * @author      Coskun ERGAN
 * @brief       A31T21x LED Function Headers
 *
 ******************************************************************************/


#include "common.h"

#ifndef __USER_LED_H__
#define __USER_LED_H__

typedef enum
{
    USER_LED_STATE_INIT_IO = 0x00,
    USER_LED_STATE_LED_RENEW,
} User_LED_state;

void User_Led_Do_Task(void);


#endif  // __USER_LED_H__



