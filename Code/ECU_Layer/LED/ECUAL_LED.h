/* 
 * File:   ECUAL_LED.h
 * Author: Shaltout
 *
 * Created on May 26, 2023, 12:51 AM
 */

#ifndef ECUAL_LED_H
#define	ECUAL_LED_H

/* Section : Includes */
#include "../../MCAL_Layer/GPIO/HAL_GPIO.h"
#include "ECUAL_LED_CFG.h"

/* Section : Macros Declaration */
/* Section : Macro Functions Declaration */
/* Section : User Defined Data Types */

typedef enum
{
    LED_OFF = 0x00,
    LED_ON = 0x01,
} led_status;

typedef struct
{
    uint8 port : 3;
    uint8 pin : 3;
    uint8 led_status : 1;
} led_t;



/* Section : Functions Declaration */

Std_ReturnType led_check(const led_t * led);
Std_ReturnType  led_intialize(const led_t * led);
Std_ReturnType  led_turn_on(led_t  * led);
Std_ReturnType  led_turn_off(led_t  * led);
Std_ReturnType  led_toogle(led_t * led);


#endif	/* ECUAL_LED_H */

