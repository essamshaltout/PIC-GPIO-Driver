#include "HAL_GPIO.h"


volatile uint8 * TRIS[]   = {&TRISA, &TRISB, &TRISC, &TRISD, &TRISE};
volatile uint8 * PORT[]   = {&PORTA, &PORTB, &PORTC, &PORTE, &PORTD};
volatile uint8 *LAT[]     = {&LATA, &LATB, &LATC, &LATD, &LATE};


Std_ReturnType gpio_pin_check(pin_config_t * _pin)
{
    if(direction_check(_pin) && logic_check(_pin) && pin_check(_pin) && port_check(_pin))
        return E_OK;
    return E_NOT_OK;
}

Std_ReturnType gpio_pin_initialize_direction(pin_config_t * _pin)
{
    if(gpio_pin_check(_pin) == E_NOT_OK || pointer_check(_pin) == E_NOT_OK)
    {
        return E_NOT_OK;
    }
    
    if(_pin->direction == INPUT)
    {
        SET_BIT(*(TRIS[_pin->port]), _pin->pin);
    }
    else
    {
        CLEAR_BIT(*(TRIS[_pin->port]), _pin->pin);
    }
    return E_OK;
}

Std_ReturnType gpio_pin_read_direction(pin_config_t * _pin, direction_t * _direction)
{
    if(pointer_check(_pin) == E_NOT_OK || pointer_check(_direction) == E_NOT_OK || gpio_pin_check(_pin) == E_NOT_OK)
    {
        return E_NOT_OK;
    }
    *_direction = READ_BIT(HWREG8(TRIS[_pin->port]) , _pin->pin);
    return E_OK;
}

Std_ReturnType gpio_pin_write_logic(pin_config_t * _pin)
{
    if(pointer_check(_pin) == E_NOT_OK || gpio_pin_check(_pin) == E_NOT_OK)
    {
        return E_NOT_OK;
    }
    switch(_pin->logic)
    {
        case STD_HIGH :
            SET_BIT(HWREG8(LAT[_pin->port]), _pin->pin);
            break;
        case STD_LOW :
            CLEAR_BIT(HWREG8(LAT[_pin->port]), _pin->pin);
            break;       
    }
    return E_OK;
}

Std_ReturnType gpio_pin_read_logic(pin_config_t * _pin, logic_t * _logic)
{
    if(pointer_check(_pin) == E_NOT_OK || pointer_check(_logic) == E_NOT_OK || gpio_pin_check(_pin) == E_NOT_OK)
    {
        return E_NOT_OK;
    }
    *_logic = READ_BIT(HWREG8(LAT[_pin->port]), _pin->pin);
    return E_OK;
}

Std_ReturnType gpio_pin_toogle_logic(pin_config_t * _pin)
{
    if(pointer_check(_pin) == E_NOT_OK || gpio_pin_check(_pin) == E_NOT_OK)
    {
        return E_NOT_OK;
    }
    if(_pin->logic == STD_HIGH)
    {
        _pin->logic = STD_LOW;
        CLEAR_BIT(HWREG8(LAT[_pin->port]), _pin->pin);
    }
    else
    {
        _pin->logic = STD_HIGH;
        SET_BIT(HWREG8(LAT[_pin->port]), _pin->pin);
    }
    return E_OK;
}




Std_ReturnType gpio_port_initialize_direction(port_index_t _port, uint8 _direction)
{
    if(_port > PORTE_INDEX || _port < PORTA_INDEX)
    {
        return E_NOT_OK;
    }
    *TRIS[_port] = _direction;
    return E_OK;
}

Std_ReturnType gpio_port_read_direction(port_index_t _port, uint8 * _direction)
{
    if(_port > PORTE_INDEX || _port < PORTA_INDEX)
    {
        return E_NOT_OK;
    }
    
    *_direction = *TRIS[_port];
    return E_OK;
}

Std_ReturnType gpio_port_write_logic(port_index_t _port, uint8 _logic)
{
    if(_port > PORTE_INDEX || _port < PORTA_INDEX)
    {
        return E_NOT_OK;
    }
    *LAT[_port] = _logic;
    return E_OK;
}

Std_ReturnType gpio_port_read_logic(port_index_t _port, uint8 * _logic)
{
    if(_port > PORTE_INDEX || _port < PORTA_INDEX)
    {
        return E_NOT_OK;
    }
    
    *_logic = *PORT[_port];
    return E_OK;
}

Std_ReturnType gpio_port_toggle_logic(port_index_t _port)
{
    if(_port > PORTE_INDEX || _port < PORTA_INDEX)
    {
        return E_NOT_OK;
    }
    for(int i = 0; i < 8; i++)
    {
        *LAT[_port] ^= (1 << i);
    }
    return E_OK;
}
