#include "ECUAL_LED.h"


Std_ReturnType led_check(const led_t * led)
{
    if(port_check(led) == E_NOT_OK  || pin_check(led) == E_NOT_OK || (led->led_status != LED_ON && led->led_status != LED_OFF) )
    {
        return E_NOT_OK;
    }
    
    return E_OK;
}


Std_ReturnType  led_intialize(const led_t * led)
{
    if(pointer_check(led) == E_NOT_OK || led_check(led) == E_NOT_OK)
    {
        return E_NOT_OK;
    }
    
    pin_config_t led_pin = {.port = led->port, .pin = led->pin, .direction = OUTPUT, .logic = led->led_status};
    gpio_pin_initialize_direction(&led_pin);
    gpio_pin_write_logic(&led_pin);
    return E_OK;
}


Std_ReturnType  led_turn_on(led_t * led)
{
    if(pointer_check(led) == E_NOT_OK || led_check(led) == E_NOT_OK)
    {
        return E_NOT_OK;
    }
    led->led_status = STD_HIGH;
    pin_config_t led_pin = {.port = led->port, .pin = led->pin, .direction = OUTPUT, .logic = led->led_status};
    gpio_pin_write_logic(&led_pin);

    return E_OK;
}

Std_ReturnType  led_turn_off(led_t * led)
{
    if(pointer_check(led) == E_NOT_OK || led_check(led) == E_NOT_OK)
    {
        return E_NOT_OK;
    }
    
    led->led_status = STD_LOW;
    pin_config_t led_pin = {.port = led->port, .pin = led->pin, .direction = OUTPUT, .logic = led->led_status};
    gpio_pin_write_logic(&led_pin);

    return E_OK;
}

Std_ReturnType  led_toogle(led_t * led)
{
    if(pointer_check(led) == E_NOT_OK || led_check(led) == E_NOT_OK)
    {
        return E_NOT_OK;
    }
    
    if(led->led_status == STD_HIGH)
    {
        led->led_status = STD_LOW;
    }
    else
    {
        led->led_status = STD_HIGH;
    }
    
    pin_config_t led_pin = {.port = led->port, .pin = led->pin, .direction = OUTPUT, .logic = led->led_status};
    gpio_pin_write_logic(&led_pin);
    return E_OK;
}
