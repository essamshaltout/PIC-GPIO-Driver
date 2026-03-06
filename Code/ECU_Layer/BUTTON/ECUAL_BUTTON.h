/* 
 * File:   ECUAL_BUTTON.h
 * Author: Shaltout
 *
 * Created on August 2, 2023, 8:33 PM
 */

#ifndef ECUAL_BUTTON_H
#define	ECUAL_BUTTON_H

/* Section : Includes */

#include "ECUAL_BUTTON_CFG.h"
#include "../../MCAL_Layer/GPIO/HAL_GPIO.h"

/* Section : Macros Declaration */
/* Section : Macro Functions Declaration */
/* Section : User Defined Data Types */

typedef enum
{
    BUTTON_PRESSED,
    BUTTON_RELEASED

}   button_state_t;

typedef enum
{
    BUTTON_ACTIVE_HIGH,
    BUTTON_ACTIVE_LOW
    
}   button_active_t;

typedef struct
{
    pin_config_t button_pin;
    button_state_t button_state;
    button_active_t button_active;
    
}   button_t;


/* Section : Functions Declaration */


Std_ReturnType ECUAL_button_initalize(const button_t * btn);
Std_ReturnType ECUAL_button_read(const button_t * btn, button_state_t * btn_state);

#endif	/* ECUAL_BUTTON_H */

