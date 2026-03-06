/*
 * File:   ECUAL_BUTTON.h
 * Author: Shaltout
 *
 * Created on August 2, 2023, 8:33 PM
 */

/* Section : Includes */

#include "ECUAL_BUTTON.h"

Std_ReturnType ECUAL_button_initalize(const button_t * btn)
{
    if(pointer_check(btn) == E_NOT_OK    || gpio_pin_check(&(btn->button_pin)) == E_NOT_OK)      return E_NOT_OK;
    return gpio_pin_initialize_direction(&(btn->button_pin));
    
}
Std_ReturnType ECUAL_button_read(const button_t * btn, button_state_t * btn_state)
{
    if(pointer_check(btn) == E_NOT_OK  || pointer_check(btn_state)  || gpio_pin_check(&(btn->button_pin)) == E_NOT_OK)      return E_NOT_OK;
    logic_t _logic = LOW;
    if(gpio_pin_read_logic(&(btn->button_pin), &_logic) == E_OK)
    {
        if(btn->button_active == BUTTON_ACTIVE_HIGH)
        {
            if(_logic == STD_HIGH)
            {
                *btn_state = BUTTON_PRESSED;
            }
            else
            {
                *btn_state = BUTTON_RELEASED;
            }
        }
        else
        {
            if(_logic == STD_HIGH)
            {
                *btn_state = BUTTON_RELEASED;
            }
            else
            {
                *btn_state = BUTTON_PRESSED;
            }
        }
    }
    else
    {
        return E_NOT_OK;
    }
    
    return E_OK;
    
}

