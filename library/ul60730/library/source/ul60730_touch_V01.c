/**
*******************************************************************************
* @file         ul60730_touch.c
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
//	Fixed
//=========================================================================
#define UL_TS_CH_MAX        24
#define UL_FREQ_A           0
#define UL_FREQ_B           1
#define UL_GCAP_OFF         0
#define UL_GCAP_ON          1
#define UL_TOUCH_CH_MODE    0
#define UL_TOUCH_IP_MODE    1

#define UL_SFR_TS_CON       0x00		//0x0120
#define UL_SFR_TS_MODE 		0x01		//0x0124
#define UL_SFR_TS_SUM_CNT	0x02		//0x0128
#define UL_SFR_TS_CH_SEL	0x03		//0x012C
#define UL_SFR_TS_S1_WIDTH 	0x04		//0x0130
#define UL_SFR_TS_SLP_CON	0x05		//0x0134
#define UL_SFR_TS_TRIM 		0x06		//0x0138
#define UL_SFR_TS_CLK_CFG	0x07		//0x013C
#define UL_SFR_TRIM_OSC		0x08		//0x0140
#define UL_SFR_DELTA_OSC	0x09		//0x0144
#define UL_SFR_TLED			0x0A		//0x0148
#define UL_SFR_TS_VHS		0x0B		//0x014C
#define UL_SFR_TS_VREF 		0x0C		//0x0150
#define UL_SFR_TS_RESERVE1 	0x0D		//0x0154
#define UL_SFR_TS_RESERVE2 	0x0E		//0x0158
#define UL_SFR_TS_RESERVE3 	0x0F		//0x015C
#define UL_SFR_SHLD_CON		0x10		//0x0160
#define UL_SFR_TS_MAX		0x11

#define UL_bSFR	            0x40003600UL
#define UL_tSFR		        ((UL_touch_T214*)UL_bSFR)
#define UL_TS(X)		    (UL_tSFR->TS[X])
#define UL_TS_SCO(X)	    (UL_tSFR->SCO[X])
#define UL_TSRAW(X)	        (UL_tSFR->RAW[X])

#define PCU_MOD_Msk			(0x03UL)
#define PCU_TYP_Msk			(0x01UL)
#define PCU_AFSR_Msk		(0x0FUL)
#define PCU_PUPD_Msk		(0x03UL)

#define Pn_MUX_AF0			(0)
#define Pn_MUX_AF1			(1)
#define Pn_MUX_AF2			(2)
#define Pn_MUX_AF3			(3)
#define Pn_MUX_AF4			(4)
#define Pn_MUX_AF5			(5)

#define GPIO_REG_OFFSET 				(0x100)

//=========================================================================
//	Spec Range
//=========================================================================
#define UL_TOUCH_IP_SENSING_SPEC_MIN    2600        // +50% Cap value, 38.4pF sensing data.TYP 4100
#define UL_TOUCH_IP_SENSING_SPEC_MAX    7900        // -50% Cap value, 12.8pF sensing data. TYP 4100
#define UL_TOUCH_IP_DELTA_SPEC_MIN      65          // +50% Cap value, 38.4pF Gain Cap (1pF) On/Off changes, TYP 155
#define UL_TOUCH_IP_DELTA_SPEC_MAX      300         // -50% Cap value, 12.8pF Gain Cap (1pF) On/Off changes

#define UL_TOUCH_CH_SENSING_SPEC_MIN    700         // Max. recommended Cap value available, 150pF sensing data
#define UL_TOUCH_CH_SENSING_SPEC_MAX    25000       // Cap value of IC, 3.2pF sensing data

#define UL_TOUCH_TIMEOUT_CNT            2000000     // about 3s Time_Out @32MHz, Max Sensing Time (364ms) = TS_CLK=125KHz(16MHz/128) & Internal Shunt Cap 0pF Sensing Time

//=========================================================================
//	Veriable
//=========================================================================

enum
{
    UL_CS_NONE = 0x000000,
    UL_CS00 = 0x000001,
    UL_CS01 = 0x000002,
    UL_CS02 = 0x000004,
    UL_CS03 = 0x000008,
    UL_CS04 = 0x000010,
    UL_CS05 = 0x000020,
    UL_CS06 = 0x000040,
    UL_CS07 = 0x000080,
    UL_CS08 = 0x000100,
    UL_CS09 = 0x000200,
    UL_CS10 = 0x000400,
    UL_CS11 = 0x000800,
    UL_CS12 = 0x001000,
    UL_CS13 = 0x002000,
    UL_CS14 = 0x004000,
    UL_CS15 = 0x008000,
    UL_CS16 = 0x010000,
    UL_CS17 = 0x020000,
    UL_CS18 = 0x040000,
    UL_CS19 = 0x080000,
    UL_CS20 = 0x100000,
    UL_CS21 = 0x200000,
    UL_CS22 = 0x400000,
    UL_CS23 = 0x800000,
    UL_CS_MAX,
};

/**
 * GPIO port number
 */
enum gpio_port
{
    PORTA       = 0,
    PORTB       = 1,
    PORTC       = 2,
    PORTD       = 3,
    PORTE       = 4,
    PORTF       = 5,
    PORT_MAX    = 6,
};

/**
 * GPIO pin number
 */
enum gpio_pin
{
    PIN0    = 0,
    PIN1    = 1,
    PIN2    = 2,
    PIN3    = 3,
    PIN4    = 4,
    PIN5    = 5,
    PIN6    = 6,
    PIN7    = 7,
    PIN8    = 8,
    PIN9    = 9,
    PIN10   = 10,
    PIN11   = 11,
    PIN12   = 12,
    PIN_MAX = 13,
};

enum gpio_mode
{
    GPIO_MODE_INPUT     = 0,                /** intput */
    GPIO_MODE_OUTPUT    = 1,                /** output */
    GPIO_MODE_FUNC      = 2,                /** alternative function */
    GPIO_MODE_MAX       = 3,                /** Mode Max */
};


typedef struct UL_touch_T214
{
    __IO uint32_t RAW[48];				    // 0x0000~0x00BC
    __IO uint32_t SCO[24];				    // 0x00C0~0x011C
    __IO uint32_t TS[UL_SFR_TS_MAX];        // 0x0120~0x0150
} UL_touch_T214;


typedef enum
{
    UL_TS_RUN = 0x01,
    UL_TS_IF = 0x04,                        // Touch Sensor Interrupt Flag
//	UL_BGR_EN = 0x08,                       // BGR enable
    UL_OSC_EN = 0x10,                       // Oscillator enable
} UL_TS_CON_TYPE;
#define UL_TS_START (UL_OSC_EN|UL_TS_RUN)

#define DRIVER_ASSERT(cond)     ((void)(cond))


/************************** Sub Function ****************************************************************/

static __INLINE PCU_Type *GPIO_REG(enum gpio_port port)
{
    return (PCU_Type *)(PA_BASE + (GPIO_REG_OFFSET * port));
}


void UL60730_TOUCH_ISR(void)
{
    UL60730_g.touch_isr_en = 0;

    UL60730_g.touch_isr_get_rawdata[UL_FREQ_A] = (UL_TSRAW(UL60730_g.touch_isr_get_idx_val * 2));
    UL60730_g.touch_isr_get_rawdata[UL_FREQ_B] = (UL_TSRAW((UL60730_g.touch_isr_get_idx_val * 2) + 1));

    UL_TS(UL_SFR_TS_CON) = 0x00;
}


int32_t UL60730_GPIO_SetFunction(enum gpio_port port, enum gpio_pin pin, uint32_t func)
{
    PCU_Type *pcu;
    uint8_t pin_offset;
    uint32_t reg_val;

    /* Get Register Name */
    pcu = GPIO_REG(port);

    /* Set Alternative function Register */
    if(pin > 7)
    {
        pin_offset = ((pin - 8) << 2);

        reg_val = pcu->AFSR2;
        reg_val &= ~(PCU_AFSR_Msk << pin_offset);
        reg_val |= (func << pin_offset);

        pcu->AFSR2 = reg_val;
    }
    else
    {
        pin_offset = (pin << 2);

        reg_val = pcu->AFSR1;
        reg_val &= ~(PCU_AFSR_Msk << pin_offset);
        reg_val |= (func << pin_offset);

        pcu->AFSR1 = reg_val;
    }

    return 0;
}


int32_t UL60730_GPIO_SetMode(enum gpio_port port, enum gpio_pin pin, enum gpio_mode mode)
{
    PCU_Type *pcu;
    uint32_t reg_val;

    DRIVER_ASSERT(port < PORT_MAX && pin < PIN_MAX && mode < GPIO_MODE_MAX);

    /* Get Register Name */
    pcu = GPIO_REG(port);

    /* Set Port Mode Register */
    reg_val = pcu->MOD;
    reg_val &= ~(PCU_MOD_Msk << (pin << 1));
    reg_val |= (mode << (pin << 1));
    pcu->MOD = reg_val;

    return 0;
}


void UL60730_Set_TS_IO(uint32_t ch, uint8_t mode)
{
    if(ch == UL_CS00)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTA, PIN8, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTA, PIN8, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTA, PIN8, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS01)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTA, PIN9, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTA, PIN9, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTA, PIN9, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS02)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTA, PIN10, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTA, PIN10, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTA, PIN10, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS03)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTA, PIN11, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTA, PIN11, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTA, PIN11, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS04)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTB, PIN0, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTB, PIN0, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTB, PIN0, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS05)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTB, PIN1, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTB, PIN1, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTB, PIN1, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS06)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTB, PIN2, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTB, PIN2, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTB, PIN2, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS07)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTB, PIN4, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTB, PIN4, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTB, PIN4, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS08)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTB, PIN5, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTB, PIN5, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTB, PIN5, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS09)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTB, PIN10, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTB, PIN10, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTB, PIN10, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS10)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTB, PIN11, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTB, PIN11, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTB, PIN11, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS11)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTC, PIN0, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTC, PIN0, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTC, PIN0, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS12)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTC, PIN1, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTC, PIN1, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTC, PIN1, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS13)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTC, PIN2, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTC, PIN2, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTC, PIN2, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS14)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTC, PIN3, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTC, PIN3, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTC, PIN3, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS15)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTC, PIN4, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTC, PIN4, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTC, PIN4, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS16)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTD, PIN0, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTD, PIN0, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTD, PIN0, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS17)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTD, PIN1, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTD, PIN1, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTD, PIN1, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS18)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTD, PIN2, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTD, PIN2, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTD, PIN2, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS19)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTD, PIN3, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTD, PIN3, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTD, PIN3, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS20)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTD, PIN4, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTD, PIN4, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTD, PIN4, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS21)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTD, PIN5, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTD, PIN5, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTD, PIN5, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS22)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTE, PIN0, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTE, PIN0, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTE, PIN0, GPIO_MODE_FUNC);
    }
    else if(ch == UL_CS23)
    {
        if(mode == UL_TOUCH_CH_MODE)
        {
            UL60730_GPIO_SetFunction(PORTE, PIN1, Pn_MUX_AF5);
        }
        else
        {
            UL60730_GPIO_SetFunction(PORTE, PIN1, Pn_MUX_AF0);
        }
        UL60730_GPIO_SetMode(PORTE, PIN1, GPIO_MODE_FUNC);
    }

    /* CAPN */
    UL60730_GPIO_SetFunction(PORTA, PIN0, Pn_MUX_AF5);
    UL60730_GPIO_SetMode(PORTA, PIN0, GPIO_MODE_FUNC);
}


void UL60730_backup_touch_setting(void)
{
    UL60730_g.backup_touch_reg[UL_SFR_TS_CLK_CFG]    = UL_TS(UL_SFR_TS_CLK_CFG);
    UL60730_g.backup_touch_reg[UL_SFR_TS_MODE]       = UL_TS(UL_SFR_TS_MODE);
    UL60730_g.backup_touch_reg[UL_SFR_TS_VHS]        = UL_TS(UL_SFR_TS_VHS);
    UL60730_g.backup_touch_reg[UL_SFR_TS_VREF]       = UL_TS(UL_SFR_TS_VREF);
    UL60730_g.backup_touch_reg[UL_SFR_TS_S1_WIDTH]   = UL_TS(UL_SFR_TS_S1_WIDTH);
    UL60730_g.backup_touch_reg[UL_SFR_TS_SLP_CON]    = UL_TS(UL_SFR_TS_SLP_CON);
    UL60730_g.backup_touch_reg[UL_SFR_TS_TRIM]       = UL_TS(UL_SFR_TS_TRIM);
    UL60730_g.backup_touch_reg[UL_SFR_TRIM_OSC]      = UL_TS(UL_SFR_TRIM_OSC);
    UL60730_g.backup_touch_reg[UL_SFR_DELTA_OSC]     = UL_TS(UL_SFR_DELTA_OSC);
    UL60730_g.backup_touch_reg[UL_SFR_TLED]          = UL_TS(UL_SFR_TLED);
    UL60730_g.backup_touch_reg[UL_SFR_TS_SUM_CNT]    = UL_TS(UL_SFR_TS_SUM_CNT);
    UL60730_g.backup_touch_reg[UL_SFR_TS_CH_SEL]     = UL_TS(UL_SFR_TS_CH_SEL);
    UL60730_g.backup_touch_reg[UL_SFR_SHLD_CON]      = UL_TS(UL_SFR_SHLD_CON);
    UL60730_g.backup_sco_reg[0] = UL_TS_SCO(0);
    UL60730_g.backup_sco_reg[1] = UL_TS_SCO(1);
    UL60730_g.backup_sco_reg[2] = UL_TS_SCO(2);
    UL60730_g.backup_sco_reg[3] = UL_TS_SCO(3);
    UL60730_g.backup_sco_reg[4] = UL_TS_SCO(4);
    UL60730_g.backup_sco_reg[5] = UL_TS_SCO(5);
    UL60730_g.backup_sco_reg[6] = UL_TS_SCO(6);
    UL60730_g.backup_sco_reg[7] = UL_TS_SCO(7);
    UL60730_g.backup_sco_reg[8] = UL_TS_SCO(8);
    UL60730_g.backup_sco_reg[9] = UL_TS_SCO(9);
    UL60730_g.backup_sco_reg[10] = UL_TS_SCO(10);
    UL60730_g.backup_sco_reg[11] = UL_TS_SCO(11);
    UL60730_g.backup_sco_reg[12] = UL_TS_SCO(12);
    UL60730_g.backup_sco_reg[13] = UL_TS_SCO(13);
    UL60730_g.backup_sco_reg[14] = UL_TS_SCO(14);
    UL60730_g.backup_sco_reg[15] = UL_TS_SCO(15);
    UL60730_g.backup_sco_reg[16] = UL_TS_SCO(16);
    UL60730_g.backup_sco_reg[17] = UL_TS_SCO(17);
    UL60730_g.backup_sco_reg[18] = UL_TS_SCO(18);
    UL60730_g.backup_sco_reg[19] = UL_TS_SCO(19);
    UL60730_g.backup_sco_reg[20] = UL_TS_SCO(20);
    UL60730_g.backup_sco_reg[21] = UL_TS_SCO(21);
    UL60730_g.backup_sco_reg[22] = UL_TS_SCO(22);
    UL60730_g.backup_sco_reg[23] = UL_TS_SCO(23);
}


void UL60730_restore_touch_setting(void)
{
    UL_TS(UL_SFR_TS_CLK_CFG)    = UL60730_g.backup_touch_reg[UL_SFR_TS_CLK_CFG];
    UL_TS(UL_SFR_TS_MODE)       = UL60730_g.backup_touch_reg[UL_SFR_TS_MODE];
    UL_TS(UL_SFR_TS_VHS)        = UL60730_g.backup_touch_reg[UL_SFR_TS_VHS];
    UL_TS(UL_SFR_TS_VREF)       = UL60730_g.backup_touch_reg[UL_SFR_TS_VREF];
    UL_TS(UL_SFR_TS_S1_WIDTH)   = UL60730_g.backup_touch_reg[UL_SFR_TS_S1_WIDTH];
    UL_TS(UL_SFR_TS_SLP_CON)    = UL60730_g.backup_touch_reg[UL_SFR_TS_SLP_CON];
    UL_TS(UL_SFR_TS_TRIM)       = UL60730_g.backup_touch_reg[UL_SFR_TS_TRIM];
    UL_TS(UL_SFR_TRIM_OSC)      = UL60730_g.backup_touch_reg[UL_SFR_TRIM_OSC];
    UL_TS(UL_SFR_DELTA_OSC)     = UL60730_g.backup_touch_reg[UL_SFR_DELTA_OSC];
    UL_TS(UL_SFR_TLED)          = UL60730_g.backup_touch_reg[UL_SFR_TLED];
    UL_TS(UL_SFR_TS_SUM_CNT)    = UL60730_g.backup_touch_reg[UL_SFR_TS_SUM_CNT];
    UL_TS(UL_SFR_TS_CH_SEL)     = UL60730_g.backup_touch_reg[UL_SFR_TS_CH_SEL];
    UL_TS(UL_SFR_SHLD_CON)      = UL60730_g.backup_touch_reg[UL_SFR_SHLD_CON];
    UL_TS_SCO(0) = UL60730_g.backup_sco_reg[0];
    UL_TS_SCO(1) = UL60730_g.backup_sco_reg[1];
    UL_TS_SCO(2) = UL60730_g.backup_sco_reg[2];
    UL_TS_SCO(3) = UL60730_g.backup_sco_reg[3];
    UL_TS_SCO(4) = UL60730_g.backup_sco_reg[4];
    UL_TS_SCO(5) = UL60730_g.backup_sco_reg[5];
    UL_TS_SCO(6) = UL60730_g.backup_sco_reg[6];
    UL_TS_SCO(7) = UL60730_g.backup_sco_reg[7];
    UL_TS_SCO(8) = UL60730_g.backup_sco_reg[8];
    UL_TS_SCO(9) = UL60730_g.backup_sco_reg[9];
    UL_TS_SCO(10) = UL60730_g.backup_sco_reg[10];
    UL_TS_SCO(11) = UL60730_g.backup_sco_reg[11];
    UL_TS_SCO(12) = UL60730_g.backup_sco_reg[12];
    UL_TS_SCO(13) = UL60730_g.backup_sco_reg[13];
    UL_TS_SCO(14) = UL60730_g.backup_sco_reg[14];
    UL_TS_SCO(15) = UL60730_g.backup_sco_reg[15];
    UL_TS_SCO(16) = UL60730_g.backup_sco_reg[16];
    UL_TS_SCO(17) = UL60730_g.backup_sco_reg[17];
    UL_TS_SCO(18) = UL60730_g.backup_sco_reg[18];
    UL_TS_SCO(19) = UL60730_g.backup_sco_reg[19];
    UL_TS_SCO(20) = UL60730_g.backup_sco_reg[20];
    UL_TS_SCO(21) = UL60730_g.backup_sco_reg[21];
    UL_TS_SCO(22) = UL60730_g.backup_sco_reg[22];
    UL_TS_SCO(23) = UL60730_g.backup_sco_reg[23];
}


/************************** Touch IP Fault Check ****************************************************************/


uint32_t UL60730_touch_ip_post(uint32_t all_ch)
{
    uint32_t ch_idx, ch_bit, i, time_out = 0;

    for(i = 0; i < UL_TS_CH_MAX; i++)
    {
        if(all_ch & ((uint32_t)1 << i))
        {
            ch_idx = i;
            ch_bit = (uint32_t)1 << i;

            UL60730_g.touch_isr_get_idx_val = ch_idx;
            break;
        }
    }

    UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] = 0;
    UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] = 0;
    UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_A] = 0;
    UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_B] = 0;
    UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] = 0;
    UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] = 0;

    /********** Back up Register & Set touch ip sensing **********/

    SCU->PER2 |= (1 << 25);                     /* TOUCH peripheral enable register2 */
    SCU->PCER2 |= (1 << 25);                    /* TOUCH peripheral clock register2 */

    UL60730_backup_touch_setting();             /* save orignal touch register & parameter */

    UL60730_Set_TS_IO(ch_bit, UL_TOUCH_IP_MODE);

    UL_TS(UL_SFR_TS_CON)        = 0x00;
    UL_TS(UL_SFR_TS_CLK_CFG)    = (0 << 7) |	  /* 0:TS_CLK, 1:MCLK */
                                  (0 << 4) |	  /* 0:Both FreqA and FreqB 1:FreqA Only, 2,3:FreqB Only */
                                  (0 << 3) |	  /* 0:Clock Output Disable, 1:Enable     */
                                  (3 << 0);	  /* 0:TS_CLK/1(16MHz), 1:8M, 2:4M, 3:2M, 4:1M, 5:0.5M, 6:0.254, 7:0.125M*/
    UL_TS(UL_SFR_TS_MODE)	    = (0 << 15) |	 /* 1:Channel adjust path enable 														*/
                                  (0 << 8) |	  /* 1:LED FLAG enable */
                                  (1 << 7) |	  /* 1:GPIO Mode Alternative, 0:TS_CH_SEL( TS_CH_SEL �������� �� ������ 0���� 			*/
                                  (0 << 6) |	  /* 1:Gain Calibration Capacitor Enable													*/
                                  (1 << 5) |	  /* 1:S1 Sweep Disable																	*/
                                  (3 << 2) |	  /* 0:normal,  1:high sense,  2:ch-adjust,  3:offset calib,	4:simultaneous sense(#GUN)	*/
                                  (1 << 0);	  /* 0:input, 1:output low, 2:output high 												*/
    UL_TS(UL_SFR_TS_VHS)        = 4000 / 5;
    UL_TS(UL_SFR_TS_VREF)		= 0x230;	    /* 0x230:2.73v@5V */
    UL_TS(UL_SFR_TS_S1_WIDTH)   = 0xff;
    UL_TS(UL_SFR_TS_SLP_CON)	= (7 << 4) |	  /* Cap 7:10.5pF, stpe:(+/-)1.5pF, 8:12.0pF,  6:9.0pF								*/
                                  (4 << 0);	  /* Res 0:open,	1:0,  2:5K,  4:100K,  8:200K,  6:33K,  12:67K,	10:40K,  14:28K 	*/
    UL_TS(UL_SFR_TS_TRIM)   = 0x08;
    UL_TS(UL_SFR_TRIM_OSC)	= 0x20; 	        /* FB: touch clock 16MHz, 0x20:16MHz, 0x21:+0.25%, 0x1f:-0.25% */
    UL_TS(UL_SFR_DELTA_OSC)	= 0x04; 	        /* FA: 0x01~0x1F->FB+, 0x3F~0x20->FB- */
    UL_TS(UL_SFR_TLED)		= 0xFF;
    UL_TS(UL_SFR_TS_SUM_CNT) = 1;
    UL_TS(UL_SFR_SHLD_CON)  = 0;
    UL_TS(UL_SFR_TS_CH_SEL) = ch_bit;
    UL_TS_SCO(ch_idx) = 0x0400;                 /* Internal Sensing Test Condition -> Offset Cap 25.6pF */

    /********** Sensing :: Gain Cap Off (Default) **********/

    NVIC_ClearPendingIRQ(TOUCH_IRQn);
    NVIC_EnableIRQ(TOUCH_IRQn);

    UL60730_g.touch_isr_get_rawdata[UL_FREQ_A] = 0;
    UL60730_g.touch_isr_get_rawdata[UL_FREQ_B] = 0;
    UL60730_g.touch_isr_en = 1;
    time_out = 0;

    UL_TS(UL_SFR_TS_CON) = UL_TS_START;

    while(UL60730_g.touch_isr_en == 1)
    {
        __NOP();
        __NOP();
        if(time_out++ > UL_TOUCH_TIMEOUT_CNT)
        {
            UL60730_g.touch_ip_check_time = time_out;
            UL60730_g.touch_isr_en = 0;
            NVIC_DisableIRQ(TOUCH_IRQn);
            UL60730_restore_touch_setting();
            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);            // set gpio for normal sensing
            return  UL60730_TOUCH_IP_POST_FAIL;
        }
    }

    UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_A];    /* UL_CS00 UL60730_FREQ_A */
    UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_B];    /* UL_CS00 UL_FREQ_B */
    UL60730_g.touch_ip_check_time = time_out;

    /********** Sesing :: Gain Cap On  **********/

    UL_TS(UL_SFR_TS_MODE) |= BIT(6);                                /* Gain Cap On  */

    UL60730_g.touch_isr_get_rawdata[UL_FREQ_A] = 0;
    UL60730_g.touch_isr_get_rawdata[UL_FREQ_B] = 0;
    UL60730_g.touch_isr_en = 1;
    time_out = 0;

    UL_TS(UL_SFR_TS_CON) = UL_TS_START;

    while(UL60730_g.touch_isr_en == 1)
    {
        __NOP();
        __NOP();
        if(time_out++ > UL_TOUCH_TIMEOUT_CNT)
        {
            UL60730_g.touch_ip_check_time = time_out;
            UL60730_g.touch_isr_en = 0;
            NVIC_DisableIRQ(TOUCH_IRQn);
            UL60730_restore_touch_setting();
            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);            // set gpio for normal sensing
            return  UL60730_TOUCH_IP_POST_FAIL;
        }
    }

    UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_A] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_A];    // UL_CS00 UL_FREQ_A
    UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_B] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_B];    // UL_CS00 UL_FREQ_B
    UL60730_g.touch_ip_check_time = time_out;

    /********** Data Process  **********/

    if(UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] > UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_A])     // FERQ_A
    {
        UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] = UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] - UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_A];
    }
    else
    {
        UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] = 0;
    }

    if(UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] > UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_B])     // FERQ_B
    {
        UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] = UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] - UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_B];
    }
    else
    {
        UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] = 0;
    }

    /********** Return Register **********/

    UL60730_g.touch_isr_en = 0;
    NVIC_DisableIRQ(TOUCH_IRQn);
    UL60730_restore_touch_setting();
    UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);                    // set gpio for normal sensing

    /********** Judgement **********/

    if(((UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] < UL_TOUCH_IP_SENSING_SPEC_MIN) && (UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] < UL_TOUCH_IP_SENSING_SPEC_MIN))
            || ((UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] > UL_TOUCH_IP_SENSING_SPEC_MAX) && (UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] > UL_TOUCH_IP_SENSING_SPEC_MAX))
            || ((UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] < UL_TOUCH_IP_DELTA_SPEC_MIN) && (UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] < UL_TOUCH_IP_DELTA_SPEC_MIN))
            || ((UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] > UL_TOUCH_IP_DELTA_SPEC_MAX) && (UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] > UL_TOUCH_IP_DELTA_SPEC_MAX))
      )
    {
        return  UL60730_TOUCH_IP_POST_FAIL;
    }

    return  UL60730_TOUCH_IP_POST_OK;
}


uint32_t UL60730_touch_ip_bist(uint32_t all_ch)
{
    uint32_t ch_idx, ch_bit, i, time_out = 0;

    for(i = 0; i < UL_TS_CH_MAX; i++)
    {
        if(all_ch & ((uint32_t)1 << i))
        {
            ch_idx = i;
            ch_bit = (uint32_t)1 << i;

            UL60730_g.touch_isr_get_idx_val = ch_idx;
            break;
        }
    }

    UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] = 0;
    UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] = 0;
    UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_A] = 0;
    UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_B] = 0;
    UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] = 0;
    UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] = 0;

    /********** Back up Register & Set touch ip sensing **********/

    SCU->PER2 |= (1 << 25);                     // TOUCH peripheral enable register2
    SCU->PCER2 |= (1 << 25);                    // TOUCH peripheral clock register2

    UL60730_backup_touch_setting();             // save orignal touch register & parameter

    UL60730_Set_TS_IO(ch_bit, UL_TOUCH_IP_MODE);

    UL_TS(UL_SFR_TS_CON)        = 0x00;
    UL_TS(UL_SFR_TS_CLK_CFG)    = (0 << 7) |    /* 0:TS_CLK, 1:MCLK */
                                  (0 << 4) |	  /* 0:Both FreqA and FreqB 1:FreqA Only, 2,3:FreqB Only */
                                  (0 << 3) |	  /* 0:Clock Output Disable, 1:Enable     */
                                  (3 << 0);	  /* 0:TS_CLK/1(16MHz), 1:8M, 2:4M, 3:2M, 4:1M, 5:0.5M, 6:0.254, 7:0.125M*/
    UL_TS(UL_SFR_TS_MODE)	    = (0 << 15) |	 /* 1:Channel adjust path enable 														*/
                                  (0 << 8) |	  /* 1:LED FLAG enable */
                                  (1 << 7) |	  /* 1:GPIO Mode Alternative, 0:TS_CH_SEL( TS_CH_SEL �������� �� ������ 0���� 			*/
                                  (0 << 6) |	  /* 1:Gain Calibration Capacitor Enable													*/
                                  (1 << 5) |	  /* 1:S1 Sweep Disable																	*/
                                  (3 << 2) |	  /* 0:normal,  1:high sense,  2:ch-adjust,  3:offset calib,	4:simultaneous sense(#GUN)	*/
                                  (1 << 0);	  /* 0:input, 1:output low, 2:output high 												*/
    UL_TS(UL_SFR_TS_VHS)        = 4000 / 5;
    UL_TS(UL_SFR_TS_VREF)		= 0x230;	    // 0x230:2.73v@5V
    UL_TS(UL_SFR_TS_S1_WIDTH)   = 0xff;
    UL_TS(UL_SFR_TS_SLP_CON)	= (7 << 4) |	  /* Cap 7:10.5pF, stpe:(+/-)1.5pF, 8:12.0pF,  6:9.0pF								*/
                                  (4 << 0);	  /* Res 0:open,	1:0,  2:5K,  4:100K,  8:200K,  6:33K,  12:67K,	10:40K,  14:28K 	*/
    UL_TS(UL_SFR_TS_TRIM) 	    = 0x08;
    UL_TS(UL_SFR_TRIM_OSC)	    = 0x20; 	    /* FB: touch clock 16MHz, 0x20:16MHz, 0x21:+0.25%, 0x1f:-0.25% */
    UL_TS(UL_SFR_DELTA_OSC)	    = 0x04; 	    /* FA: 0x01~0x1F->FB+, 0x3F~0x20->FB- */
    UL_TS(UL_SFR_TLED)		    = 0xFF;
    UL_TS(UL_SFR_TS_SUM_CNT)    = 1;
    UL_TS(UL_SFR_SHLD_CON)      = 0;
    UL_TS(UL_SFR_TS_CH_SEL)     = ch_bit;
    UL_TS_SCO(ch_idx)           = 0x0400;       /* Internal Sensing Test Condition -> Offset Cap 25.6pF */

    /********** Sensing :: Gain Cap Off (Default) **********/

    NVIC_ClearPendingIRQ(TOUCH_IRQn);
    NVIC_EnableIRQ(TOUCH_IRQn);

    UL60730_g.touch_isr_get_rawdata[UL_FREQ_A] = 0;
    UL60730_g.touch_isr_get_rawdata[UL_FREQ_B] = 0;
    UL60730_g.touch_isr_en = 1;
    time_out = 0;

    UL_TS(UL_SFR_TS_CON) = UL_TS_START;

    while(UL60730_g.touch_isr_en == 1)
    {
        __NOP();
        __NOP();
        if(time_out++ > UL_TOUCH_TIMEOUT_CNT)
        {
            UL60730_g.touch_ip_check_time = time_out;
            UL60730_g.touch_isr_en = 0;
            NVIC_DisableIRQ(TOUCH_IRQn);
            UL60730_restore_touch_setting();
            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);            /* set gpio for normal sensing */
            return  UL60730_TOUCH_IP_BIST_FAIL;
        }
    }

    UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_A];
    UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_B];
    UL60730_g.touch_ip_check_time = time_out;

    /********** Sensing :: Gain Cap On  **********/

    UL_TS(UL_SFR_TS_MODE) |= BIT(6);                                /* Gain Cap On */

    UL60730_g.touch_isr_get_rawdata[UL_FREQ_A] = 0;
    UL60730_g.touch_isr_get_rawdata[UL_FREQ_B] = 0;
    UL60730_g.touch_isr_en = 1;
    time_out = 0;

    UL_TS(UL_SFR_TS_CON) = UL_TS_START;

    while(UL60730_g.touch_isr_en == 1)
    {
        __NOP();
        __NOP();
        if(time_out++ > UL_TOUCH_TIMEOUT_CNT)
        {
            UL60730_g.touch_ip_check_time = time_out;
            UL60730_g.touch_isr_en = 0;
            NVIC_DisableIRQ(TOUCH_IRQn);
            UL60730_restore_touch_setting();
            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);            /* set gpio for normal sensing */
            return  UL60730_TOUCH_IP_BIST_FAIL;
        }
    }

    UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_A] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_A];
    UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_B] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_B];
    UL60730_g.touch_ip_check_time = time_out;

    /********** Data Process  **********/

    if(UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] > UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_A])
    {
        UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] = UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] - UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_A];
    }
    else
    {
        UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] = 0;
    }

    if(UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] > UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_B])
    {
        UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] = UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] - UL60730_g.touch_ip_rawdata[UL_GCAP_ON][UL_FREQ_B];
    }
    else
    {
        UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] = 0;
    }

    /********** Return Register **********/
    UL60730_g.touch_isr_en = 0;
    NVIC_DisableIRQ(TOUCH_IRQn);
    UL60730_restore_touch_setting();
    UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);                    /* set gpio for normal sensing */

    /********** Judgement **********/

    if(((UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] < UL_TOUCH_IP_SENSING_SPEC_MIN) && (UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] < UL_TOUCH_IP_SENSING_SPEC_MIN))
            || ((UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_A] > UL_TOUCH_IP_SENSING_SPEC_MAX) && (UL60730_g.touch_ip_rawdata[UL_GCAP_OFF][UL_FREQ_B] > UL_TOUCH_IP_SENSING_SPEC_MAX))
            || ((UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] < UL_TOUCH_IP_DELTA_SPEC_MIN) && (UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] < UL_TOUCH_IP_DELTA_SPEC_MIN))
            || ((UL60730_g.touch_ip_1pf_delta[UL_FREQ_A] > UL_TOUCH_IP_DELTA_SPEC_MAX) && (UL60730_g.touch_ip_1pf_delta[UL_FREQ_B] > UL_TOUCH_IP_DELTA_SPEC_MAX))
      )
    {
        return  UL60730_TOUCH_IP_BIST_FAIL;
    }

    return  UL60730_TOUCH_IP_BIST_OK;
}


/************************** Touch CH Fault Check ****************************************************************/


uint32_t UL60730_touch_ch_post(uint32_t all_ch)
{
    uint32_t ch_idx, ch_bit, i, time_out = 0;

    UL60730_g.touch_ch_idx_bit = 0x800000;                          /* for touch ch bist function */

    /********** Back up Register & Set touch ip sensing **********/

    SCU->PER2 |= (1 << 25);
    SCU->PCER2 |= (1 << 25);

    UL60730_backup_touch_setting();

    for(i = 0; i < UL_TS_CH_MAX; i++)
    {
        UL60730_g.touch_ch_rawdata[i][UL_FREQ_A] = 0;
        UL60730_g.touch_ch_rawdata[i][UL_FREQ_B] = 0;

        ch_bit = (uint32_t)1 << i;

        if(all_ch & ch_bit)
        {
            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);
        }
    }

    UL_TS(UL_SFR_TS_CON)        = 0x00;
    UL_TS(UL_SFR_TS_CLK_CFG)    = (0 << 7) |	      /* 0:TS_CLK, 1:MCLK */
                                  (0 << 4) |	      /* 0:Both FreqA and FreqB 1:FreqA Only, 2,3:FreqB Only */
                                  (0 << 3) |	      /* 0:Clock Output Disable, 1:Enable     */
                                  (3 << 0);	      /* 0:TS_CLK/1(16MHz), 1:8M, 2:4M, 3:2M, 4:1M, 5:0.5M, 6:0.254, 7:0.125M*/
    UL_TS(UL_SFR_TS_MODE)	    = (0 << 15) |	     /* 1:Channel adjust path enable 														*/
                                  (0 << 8) |	      /* 1:LED FLAG enable */
                                  (1 << 7) |	      /* 1:GPIO Mode Alternative, 0:TS_CH_SEL( TS_CH_SEL �������� �� ������ 0���� 			*/
                                  (0 << 6) |	      /* 1:Gain Calibration Capacitor Enable													*/
                                  (1 << 5) |	      /* 1:S1 Sweep Disable																	*/
                                  (0 << 2) |	      /* 0:normal,  1:high sense,  2:ch-adjust,  3:offset calib,	4:simultaneous sense(#GUN)	*/
                                  (1 << 0);	      /* 0:input, 1:output low, 2:output high 												*/
    UL_TS(UL_SFR_TS_VHS)        = 4000 / 5;
    UL_TS(UL_SFR_TS_VREF)		= 0x230;	        /* 0x230:2.73v@5V */
    UL_TS(UL_SFR_TS_S1_WIDTH)   = 0xff;
    UL_TS(UL_SFR_TS_SLP_CON)	= (7 << 4) |	      /* Cap 7:10.5pF, stpe:(+/-)1.5pF, 8:12.0pF,  6:9.0pF								*/
                                  (4 << 0);	      /* Res 0:open,	1:0,  2:5K,  4:100K,  8:200K,  6:33K,  12:67K,	10:40K,  14:28K 	*/
    UL_TS(UL_SFR_TS_TRIM) 	    = 0x08;
    UL_TS(UL_SFR_TRIM_OSC)	    = 0x20; 	        /* FB: touch clock 16MHz, 0x20:16MHz, 0x21:+0.25%, 0x1f:-0.25% */
    UL_TS(UL_SFR_DELTA_OSC)	    = 0x04; 	        /* FA: 0x01~0x1F->FB+, 0x3F~0x20->FB- */
    UL_TS(UL_SFR_TLED)		    = 0xFF;
    UL_TS(UL_SFR_TS_SUM_CNT)    = 1;
    UL_TS(UL_SFR_SHLD_CON)      = 0;

    NVIC_ClearPendingIRQ(TOUCH_IRQn);
    NVIC_EnableIRQ(TOUCH_IRQn);

    /********** Sensing **********/

    for(ch_idx = 0; ch_idx < UL_TS_CH_MAX; ch_idx++)
    {
        ch_bit = (uint32_t)1 << ch_idx;

        if(all_ch & ch_bit)
        {
            UL_TS(UL_SFR_TS_CH_SEL) = ch_bit;
            UL_TS_SCO(ch_idx) = 0;

            UL60730_g.touch_isr_get_rawdata[UL_FREQ_A] = 0;
            UL60730_g.touch_isr_get_rawdata[UL_FREQ_B] = 0;
            UL60730_g.touch_isr_get_idx_val = ch_idx;
            UL60730_g.touch_isr_en = 1;
            time_out = 0;

            UL_TS(UL_SFR_TS_CON) = UL_TS_START;

            while(UL60730_g.touch_isr_en == 1)
            {
                __NOP();
                __NOP();
                if(time_out++ > UL_TOUCH_TIMEOUT_CNT)
                {
                    UL60730_g.touch_ch_check_time = time_out;
                    UL60730_g.touch_isr_en = 0;
                    NVIC_DisableIRQ(TOUCH_IRQn);
                    UL60730_restore_touch_setting();
                    return  UL60730_TOUCH_CH_POST_FAIL;
                }
            }

            UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_A] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_A];
            UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_B] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_B];
            UL60730_g.touch_ch_check_time = time_out;

            /********** Judgement **********/

            if(((UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_A] < UL_TOUCH_CH_SENSING_SPEC_MIN) && (UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_B] < UL_TOUCH_CH_SENSING_SPEC_MIN))
                    || ((UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_A] > UL_TOUCH_CH_SENSING_SPEC_MAX) && (UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_B] > UL_TOUCH_CH_SENSING_SPEC_MAX))
              )
            {
                UL60730_g.touch_isr_en = 0;
                NVIC_DisableIRQ(TOUCH_IRQn);
                UL60730_restore_touch_setting();
                return  UL60730_TOUCH_CH_POST_FAIL;
            }
        }
    }

    /********** Return Register **********/

    UL60730_g.touch_isr_en = 0;
    NVIC_DisableIRQ(TOUCH_IRQn);
    UL60730_restore_touch_setting();

    return  UL60730_TOUCH_CH_POST_OK;
}


uint32_t UL60730_touch_ch_bist(uint32_t all_ch)
{
    uint32_t ch_idx, ch_bit, i, time_out = 0;

    UL60730_g.touch_ch_check_time = 0;

    if(UL60730_g.touch_ch_idx_bit == 0)
    {
        ch_bit = 0x800000;
    }
    else
    {
        ch_bit = UL60730_g.touch_ch_idx_bit;
    }

    do
    {
        ch_bit <<= 1;
        if(ch_bit > 0x800000)
        {
            ch_bit = 0x000001;
        }
    }
    while((all_ch & ch_bit) == 0);

    UL60730_g.touch_ch_idx_bit = ch_bit;

    /********** Back up Register & Set touch ip sensing **********/

    SCU->PER2 |= (1 << 25);                         /* TOUCH peripheral enable register2 */
    SCU->PCER2 |= (1 << 25);                        /* TOUCH peripheral clock register2 */

    UL60730_backup_touch_setting();                 /* save orignal touch register & parameter */

    for(i = 0; i < UL_TS_CH_MAX; i++)
    {
        UL60730_g.touch_ch_rawdata[i][UL_FREQ_A] = 0;
        UL60730_g.touch_ch_rawdata[i][UL_FREQ_B] = 0;

        ch_bit = (uint32_t)1 << i;

        if(UL60730_g.touch_ch_idx_bit & ch_bit)
        {
            ch_idx = i;
            UL60730_g.touch_isr_get_idx_val = ch_idx;
            UL60730_g.touch_ch_idx_val = ch_idx;
        }

        if(all_ch & ch_bit)
        {
            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);
        }
    }

    ch_bit = UL60730_g.touch_ch_idx_bit;

    UL_TS(UL_SFR_TS_CON)        = 0x00;
    UL_TS(UL_SFR_TS_CLK_CFG)    = (0 << 7) |	      /* 0:TS_CLK, 1:MCLK */
                                  (0 << 4) |	      /* 0:Both FreqA and FreqB 1:FreqA Only, 2,3:FreqB Only */
                                  (0 << 3) |	      /* 0:Clock Output Disable, 1:Enable     */
                                  (3 << 0);	      /* 0:TS_CLK/1(16MHz), 1:8M, 2:4M, 3:2M, 4:1M, 5:0.5M, 6:0.254, 7:0.125M*/
    UL_TS(UL_SFR_TS_MODE)	    = (0 << 15) |	     /* 1:Channel adjust path enable 														*/
                                  (0 << 8) |	      /* 1:LED FLAG enable */
                                  (1 << 7) |	      /* 1:GPIO Mode Alternative, 0:TS_CH_SEL( TS_CH_SEL �������� �� ������ 0���� 			*/
                                  (0 << 6) |	      /* 1:Gain Calibration Capacitor Enable													*/
                                  (1 << 5) |	      /* 1:S1 Sweep Disable																	*/
                                  (0 << 2) |	      /* 0:normal,  1:high sense,  2:ch-adjust,  3:offset calib,	4:simultaneous sense(#GUN)	*/
                                  (1 << 0);	      /* 0:input, 1:output low, 2:output high 												*/
    UL_TS(UL_SFR_TS_VHS)        = 4000 / 5;
    UL_TS(UL_SFR_TS_VREF)		= 0x230;	        /* 0x230:2.73v@5V */
    UL_TS(UL_SFR_TS_S1_WIDTH)   = 0xff;
    UL_TS(UL_SFR_TS_SLP_CON)	= (7 << 4) |	      /* Cap 7:10.5pF, stpe:(+/-)1.5pF, 8:12.0pF,  6:9.0pF								*/
                                  (4 << 0);	      /* Res 0:open,	1:0,  2:5K,  4:100K,  8:200K,  6:33K,  12:67K,	10:40K,  14:28K 	*/
    UL_TS(UL_SFR_TS_TRIM) 	    = 0x08;
    UL_TS(UL_SFR_TRIM_OSC)	    = 0x20; 	        /* FB: touch clock 16MHz, 0x20:16MHz, 0x21:+0.25%, 0x1f:-0.25% */
    UL_TS(UL_SFR_DELTA_OSC)	    = 0x04; 	        /* FA: 0x01~0x1F->FB+, 0x3F~0x20->FB- */
    UL_TS(UL_SFR_TLED)		    = 0xFF;
    UL_TS(UL_SFR_TS_SUM_CNT)    = 1;
    UL_TS(UL_SFR_SHLD_CON)      = 0;
    UL_TS(UL_SFR_TS_CH_SEL)     = ch_bit;
    UL_TS_SCO(ch_idx)           = 0;

    NVIC_ClearPendingIRQ(TOUCH_IRQn);
    NVIC_EnableIRQ(TOUCH_IRQn);

    /********** Sensing **********/

    UL60730_g.touch_isr_get_rawdata[UL_FREQ_A] = 0;
    UL60730_g.touch_isr_get_rawdata[UL_FREQ_B] = 0;
    UL60730_g.touch_isr_en = 1;
    time_out = 0;

    UL_TS(UL_SFR_TS_CON) = UL_TS_START;

    while(UL60730_g.touch_isr_en == 1)
    {
        __NOP();
        __NOP();
        if(time_out++ > UL_TOUCH_TIMEOUT_CNT)
        {
            UL60730_g.touch_ch_check_time = time_out;
            UL60730_g.touch_isr_en = 0;
            NVIC_DisableIRQ(TOUCH_IRQn);
            UL60730_restore_touch_setting();
            return  UL60730_TOUCH_CH_BIST_FAIL;
        }
    }

    UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_A] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_A];    /* UL_FREQ_A */
    UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_B] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_B];    /* UL_FREQ_B */
    UL60730_g.touch_ch_check_time = time_out;

    /********** Return Register **********/

    UL60730_g.touch_isr_en = 0;
    NVIC_DisableIRQ(TOUCH_IRQn);
    UL60730_restore_touch_setting();

    /********** Judgement **********/

    if(((UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_A] < UL_TOUCH_CH_SENSING_SPEC_MIN) && (UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_B] < UL_TOUCH_CH_SENSING_SPEC_MIN))
            || ((UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_A] > UL_TOUCH_CH_SENSING_SPEC_MAX) && (UL60730_g.touch_ch_rawdata[ch_idx][UL_FREQ_B] > UL_TOUCH_CH_SENSING_SPEC_MAX))
      )
    {
        return  UL60730_TOUCH_CH_BIST_FAIL;
    }

    return  UL60730_TOUCH_CH_BIST_OK;
}


/************************** Touch Regsiter Fault Check ****************************************************************/


uint32_t UL60730_touch_reg_post(uint32_t all_ch)
{
    uint32_t i, ch_idx, ch_bit, time_out = 0;

    UL60730_g.touch_reg_idx_bit = 0x800000;     /* for touch register bist function */

    /********** Back up Register & Set touch ip sensing **********/

    SCU->PER2 |= (1 << 25);                     /* TOUCH peripheral enable register2 */
    SCU->PCER2 |= (1 << 25);                    /* TOUCH peripheral clock register2 */

    UL60730_backup_touch_setting();             /* save orignal touch register & parameter */

    UL_TS(UL_SFR_TS_CON)        = 0x00;
    UL_TS(UL_SFR_TS_CLK_CFG)    = (0 << 7) |	  /* 0:TS_CLK, 1:MCLK */
                                  (0 << 4) |	  /* 0:Both FreqA and FreqB 1:FreqA Only, 2,3:FreqB Only */
                                  (0 << 3) |	  /* 0:Clock Output Disable, 1:Enable     */
                                  (3 << 0);	  /* 0:TS_CLK/1(16MHz), 1:8M, 2:4M, 3:2M, 4:1M, 5:0.5M, 6:0.254, 7:0.125M*/
    UL_TS(UL_SFR_TS_MODE)	    = (0 << 15) |	 /* 1:Channel adjust path enable 														*/
                                  (0 << 8) |	  /* 1:LED FLAG enable */
                                  (1 << 7) |	  /* 1:GPIO Mode Alternative, 0:TS_CH_SEL( TS_CH_SEL �������� �� ������ 0���� 			*/
                                  (0 << 6) |	  /* 1:Gain Calibration Capacitor Enable													*/
                                  (1 << 5) |	  /* 1:S1 Sweep Disable																	*/
                                  (3 << 2) |	  /* 0:normal,  1:high sense,  2:ch-adjust,  3:offset calib,	4:simultaneous sense(#GUN)	*/
                                  (1 << 0);	  /* 0:input, 1:output low, 2:output high 												*/
    UL_TS(UL_SFR_TS_VHS)        = 4000 / 5;
    UL_TS(UL_SFR_TS_VREF)	    = 0x230;	    /* 0x230:2.73v@5V */
    UL_TS(UL_SFR_TS_S1_WIDTH)   = 0xff;
    UL_TS(UL_SFR_TS_SLP_CON)    = (7 << 4) |	  /* Cap 7:10.5pF, stpe:(+/-)1.5pF, 8:12.0pF,  6:9.0pF								*/
                                  (4 << 0);	  /* Res 0:open,	1:0,  2:5K,  4:100K,  8:200K,  6:33K,  12:67K,	10:40K,  14:28K 	*/
    UL_TS(UL_SFR_TS_TRIM)   = 0x08;
    UL_TS(UL_SFR_TRIM_OSC)	= 0x20; 	        /* FB: touch clock 16MHz, 0x20:16MHz, 0x21:+0.25%, 0x1f:-0.25% */
    UL_TS(UL_SFR_DELTA_OSC)	= 0x04; 	        /* FA: 0x01~0x1F->FB+, 0x3F~0x20->FB- */
    UL_TS(UL_SFR_TLED)		= 0xFF;
    UL_TS(UL_SFR_SHLD_CON)  = 0;

    UL_TS(UL_SFR_TS_SUM_CNT) = 2;               /* Register Check Sensing Test Condition */

    NVIC_ClearPendingIRQ(TOUCH_IRQn);
    NVIC_EnableIRQ(TOUCH_IRQn);

    /********** Sensing **********/

    for(i = 0; i < UL_TS_CH_MAX; i++)
    {
        ch_bit = (uint32_t)1 << i;

        if(all_ch & ch_bit)
        {
            ch_idx = i;

            UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_A] = 0;
            UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_B] = 0;
            UL60730_g.touch_isr_get_idx_val = ch_idx;
            UL60730_g.touch_isr_en = 1;
            time_out = 0;

            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_IP_MODE);
            UL_TS(UL_SFR_TS_CH_SEL) = ch_bit;
            UL_TS_SCO(ch_idx) = 0;

            UL_TS(UL_SFR_TS_CON) = UL_TS_START;

            while(UL60730_g.touch_isr_en == 1)
            {
                __NOP();
                __NOP();
                if(time_out++ > UL_TOUCH_TIMEOUT_CNT)
                {
                    UL60730_g.touch_reg_check_time = time_out;
                    UL60730_g.touch_isr_en = 0;
                    NVIC_DisableIRQ(TOUCH_IRQn);
                    UL60730_restore_touch_setting();
                    for(i = 0; i < UL_TS_CH_MAX; i++)
                    {
                        if(all_ch & ((uint32_t)1 << i))
                        {
                            ch_bit = (uint32_t)1 << i;
                            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);        // set gpio for normal sensing
                        }
                    }
                    return  UL60730_TOUCH_REG_POST_FAIL;
                }
            }

            UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_A] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_A];
            UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_B] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_B];
            UL60730_g.touch_reg_rawdata_min[ch_idx][UL_FREQ_A] = (UL_TSRAW(UL60730_g.touch_isr_get_idx_val * 2));
            UL60730_g.touch_reg_rawdata_min[ch_idx][UL_FREQ_B] = (UL_TSRAW((UL60730_g.touch_isr_get_idx_val * 2) + 1));
            UL60730_g.touch_reg_check_time = time_out;

            /********** Judgement **********/

            if((UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_A] != 0xFFFF)
                    || (UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_B] != 0xFFFF)
                    || (UL60730_g.touch_reg_rawdata_min[ch_idx][UL_FREQ_A] != 0)
                    || (UL60730_g.touch_reg_rawdata_min[ch_idx][UL_FREQ_B] != 0)
              )
            {
                UL60730_g.touch_isr_en = 0;
                NVIC_DisableIRQ(TOUCH_IRQn);
                UL60730_restore_touch_setting();

                for(i = 0; i < UL_TS_CH_MAX; i++)
                {
                    if(all_ch & ((uint32_t)1 << i))
                    {
                        ch_bit = (uint32_t)1 << i;
                        UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);            // set gpio for normal sensing
                    }
                }
                return  UL60730_TOUCH_REG_POST_FAIL;
            }

        }
    }

    /********** Return Register **********/

    UL60730_g.touch_isr_en = 0;
    NVIC_DisableIRQ(TOUCH_IRQn);
    UL60730_restore_touch_setting();

    for(i = 0; i < UL_TS_CH_MAX; i++)
    {
        if(all_ch & ((uint32_t)1 << i))
        {
            ch_bit = (uint32_t)1 << i;
            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);                        // set gpio for normal sensing
        }
    }

    return  UL60730_TOUCH_REG_POST_OK;
}


uint32_t UL60730_touch_reg_bist(uint32_t all_ch)
{
    uint32_t i, ch_idx, ch_bit, time_out = 0;

    if(UL60730_g.touch_reg_idx_bit == 0)
    {
        ch_bit = 0x800000;
    }
    else
    {
        ch_bit = UL60730_g.touch_reg_idx_bit;
    }

    do
    {
        ch_bit <<= 1;
        if(ch_bit > 0x800000)
        {
            ch_bit = 0x000001;
        }
    }
    while((all_ch & ch_bit) == 0);

    UL60730_g.touch_reg_idx_bit = ch_bit;

    for(i = 0; i < UL_TS_CH_MAX; i++)
    {

        ch_bit = (uint32_t)1 << i;

        if(UL60730_g.touch_reg_idx_bit & ch_bit)
        {
            ch_idx = i;
            UL60730_g.touch_reg_idx_val = ch_idx;
        }
    }

    ch_bit = UL60730_g.touch_reg_idx_bit;

    /********** Back up Register & Set touch ip sensing **********/

    SCU->PER2 |= (1 << 25);                     /* TOUCH peripheral enable register2 */
    SCU->PCER2 |= (1 << 25);                    /* TOUCH peripheral clock register2 */

    UL60730_backup_touch_setting();             /* save orignal touch register & parameter */

    UL_TS(UL_SFR_TS_CON)        = 0x00;
    UL_TS(UL_SFR_TS_CLK_CFG)    = (0 << 7) |	  /* 0:TS_CLK, 1:MCLK */
                                  (0 << 4) |	  /* 0:Both FreqA and FreqB 1:FreqA Only, 2,3:FreqB Only */
                                  (0 << 3) |	  /* 0:Clock Output Disable, 1:Enable     */
                                  (3 << 0);	  /* 0:TS_CLK/1(16MHz), 1:8M, 2:4M, 3:2M, 4:1M, 5:0.5M, 6:0.254, 7:0.125M*/
    UL_TS(UL_SFR_TS_MODE)	    = (0 << 15) |	 /* 1:Channel adjust path enable 														*/
                                  (0 << 8) |	  /* 1:LED FLAG enable */
                                  (1 << 7) |	  /* 1:GPIO Mode Alternative, 0:TS_CH_SEL( TS_CH_SEL �������� �� ������ 0���� 			*/
                                  (0 << 6) |	  /* 1:Gain Calibration Capacitor Enable													*/
                                  (1 << 5) |	  /* 1:S1 Sweep Disable																	*/
                                  (3 << 2) |	  /* 0:normal,  1:high sense,  2:ch-adjust,  3:offset calib,	4:simultaneous sense(#GUN)	*/
                                  (1 << 0);	  /* 0:input, 1:output low, 2:output high 												*/
    UL_TS(UL_SFR_TS_VHS)        = 4000 / 5;
    UL_TS(UL_SFR_TS_VREF)	    = 0x230;	    /* 0x230:2.73v@5V */
    UL_TS(UL_SFR_TS_S1_WIDTH)   = 0xff;
    UL_TS(UL_SFR_TS_SLP_CON)    = (7 << 4) |	  /* Cap 7:10.5pF, stpe:(+/-)1.5pF, 8:12.0pF,  6:9.0pF								*/
                                  (4 << 0);	  /* Res 0:open,	1:0,  2:5K,  4:100K,  8:200K,  6:33K,  12:67K,	10:40K,  14:28K 	*/
    UL_TS(UL_SFR_TS_TRIM)   = 0x08;
    UL_TS(UL_SFR_TRIM_OSC)	= 0x20; 	        /* FB: touch clock 16MHz, 0x20:16MHz, 0x21:+0.25%, 0x1f:-0.25% */
    UL_TS(UL_SFR_DELTA_OSC)	= 0x04; 	        /* FA: 0x01~0x1F->FB+, 0x3F~0x20->FB- */
    UL_TS(UL_SFR_TLED)		= 0xFF;
    UL_TS(UL_SFR_SHLD_CON)  = 0;

    UL_TS(UL_SFR_TS_SUM_CNT) = 2;               /* Register Check Sensing Test Condition */

    NVIC_ClearPendingIRQ(TOUCH_IRQn);
    NVIC_EnableIRQ(TOUCH_IRQn);

    /********** Sensing **********/

    UL60730_g.touch_isr_get_idx_val = ch_idx;
    UL60730_g.touch_isr_en = 1;
    time_out = 0;

    UL60730_Set_TS_IO(ch_bit, UL_TOUCH_IP_MODE);
    UL_TS(UL_SFR_TS_CH_SEL) = ch_bit;
    UL_TS_SCO(ch_idx) = 0;

    UL_TS(UL_SFR_TS_CON) = UL_TS_START;

    while(UL60730_g.touch_isr_en == 1)
    {
        __NOP();
        __NOP();
        if(time_out++ > UL_TOUCH_TIMEOUT_CNT)
        {
            UL60730_g.touch_reg_check_time = time_out;
            UL60730_g.touch_isr_en = 0;
            NVIC_DisableIRQ(TOUCH_IRQn);
            UL60730_restore_touch_setting();
            UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);                        // set gpio for normal sensing
            return  UL60730_TOUCH_REG_BIST_FAIL;
        }
    }

    UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_A] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_A];    /* UL_CS00 UL60730_FREQ_A */
    UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_B] = UL60730_g.touch_isr_get_rawdata[UL_FREQ_B];    /* UL_CS00 UL_FREQ_B */
    UL60730_g.touch_reg_rawdata_min[ch_idx][UL_FREQ_A] = (UL_TSRAW(UL60730_g.touch_isr_get_idx_val * 2));
    UL60730_g.touch_reg_rawdata_min[ch_idx][UL_FREQ_B] = (UL_TSRAW((UL60730_g.touch_isr_get_idx_val * 2) + 1));
    UL60730_g.touch_reg_check_time = time_out;

    /********** Judgement **********/

    if((UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_A] != 0xFFFF)
            || (UL60730_g.touch_reg_rawdata_max[ch_idx][UL_FREQ_B] != 0xFFFF)
            || (UL60730_g.touch_reg_rawdata_min[ch_idx][UL_FREQ_A] != 0)
            || (UL60730_g.touch_reg_rawdata_min[ch_idx][UL_FREQ_B] != 0)
      )
    {
        UL60730_g.touch_isr_en = 0;
        NVIC_DisableIRQ(TOUCH_IRQn);
        UL60730_restore_touch_setting();
        UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);                            // set gpio for normal sensing
        return  UL60730_TOUCH_REG_BIST_FAIL;
    }

    /********** Return Register **********/
    UL60730_g.touch_isr_en = 0;
    NVIC_DisableIRQ(TOUCH_IRQn);
    UL60730_restore_touch_setting();
    UL60730_Set_TS_IO(ch_bit, UL_TOUCH_CH_MODE);                                // set gpio for normal sensing

    return  UL60730_TOUCH_REG_BIST_OK;
}

