/**
 *******************************************************************************
 * @file        User Led.c
 * @author      Coskun eRGAN
 * @brief       A31T21x LED Function Code
 *
 ******************************************************************************/


#include "A31T21x.h"
#include "A31T21x_gpio.h"
#include "user_timer.h"
#include "user_function.h"
#include "user_led.h"
#include "touch_lib.h"

/** *******************************************************************
 * @brief       When the LED is in the inactive state, it sets the SEG/
                COM I/O state.
 * @param[in]   none
 * @return      void
 *
 *********************************************************************/
void LED_Init_IO(void)
{
    HAL_GPIO_SetMode(PORTE, PIN4, GPIO_MODE_OUTPUT);
    HAL_GPIO_SetMode(PORTE, PIN5, GPIO_MODE_OUTPUT);
    HAL_GPIO_SetMode(PORTE, PIN6, GPIO_MODE_OUTPUT);
    HAL_GPIO_SetMode(PORTE, PIN7, GPIO_MODE_OUTPUT);
    HAL_GPIO_SetPin(PORTE, PIN4);
    HAL_GPIO_SetPin(PORTE, PIN5);
    HAL_GPIO_SetPin(PORTE, PIN6);
    HAL_GPIO_SetPin(PORTE, PIN7);
}


/** *******************************************************************
 * @brief       led process
 * @param[in]
 * @return
 *
 *********************************************************************/
void User_Led_Do_Task(void)
{
    static User_LED_state state = USER_LED_STATE_INIT_IO;

    switch(state)
    {
        case USER_LED_STATE_INIT_IO:
            LED_Init_IO();
            state = USER_LED_STATE_LED_RENEW;
            UT_Set_Timer(UT_7, 2000);
            break;
        case USER_LED_STATE_LED_RENEW:
            if(UT_Is_Expired(UT_7))
            {
                UT_Set_Timer(UT_7, 100);

                HAL_GPIO_ClearPin(PORTE, PIN7);

                HAL_GPIO_ClearPin(PORTE, PIN4);
            }
            else
            {
                HAL_GPIO_SetPin(PORTE, PIN7);
                HAL_GPIO_SetPin(PORTE, PIN4);
                if(ts.detect_key == CS01)
                {
                    HAL_GPIO_ClearPin(PORTE, PIN5);
                }
                else
                {
                    HAL_GPIO_SetPin(PORTE, PIN5);
                }
                if(ts.detect_key == CS00)
                {
                    HAL_GPIO_ClearPin(PORTE, PIN6);
                }
                else
                {
                    HAL_GPIO_SetPin(PORTE, PIN6);
                }

            }
            break;
        default:
            state = USER_LED_STATE_INIT_IO;
            break;
    }
}

