/* 
 * File   :   HAL_GPIO.h
 * Author : Essam Shaltout
 *
 * Created on May 26, 2023, 12:48 AM
 */

#ifndef HAL_GPIO_H
#define	HAL_GPIO_H

/* Section : Includes */

#include "../compiler.h"
#include "../device_config.h"
#include "../MCAL_std_types.h"
#include <pic18f4620.h>

/* Section : Macros Declaration */



/* Section : Macro Functions Declaration */

#define HWREG8(addr)                        ((*((volatile uint8 *) (addr))))
#define SET_BIT(REG, bit_position)          (REG |= (1 << bit_position))
#define CLEAR_BIT(REG, bit_position)        (REG &= ~(1 << bit_position))
#define TOOGLE_BIT(REG, bit_position)       (REG ^= (1 << bit_position))
#define READ_BIT(REG, bit_position)         ((REG>>bit_position) & 1)
#define direction_check(_pin)     (((_pin)->direction == INPUT) || (_pin)->direction == OUTPUT) // ?E_OK
#define logic_check(_pin)          (((_pin)->logic == HIGH) || ((_pin)->logic == LOW))
#define pin_check(_pin)            (((_pin)->pin >= PIN0) && ((_pin)->pin <= PIN7))
#define port_check(_pin)            (((_pin)->port >= PORTA_INDEX) && ((_pin)->port <= PORTE_INDEX))
#define pointer_check(ptr)          ptr != NULL




/* Section : User Defined Data Types */

typedef enum
{
    LOW = 0x00,
    HIGH = 0x01
} logic_t;

typedef enum
{
    OUTPUT = 0x00,
    INPUT = 0x01
} direction_t;

typedef enum
{
    PORTA_INDEX = 0x00,
    PORTB_INDEX,
    PORTC_INDEX,
    PORTD_INDEX,
    PORTE_INDEX,
} port_index_t;

typedef enum
{
    PIN0 = 0X00,
    PIN1,
    PIN2,
    PIN3,
    PIN4,
    PIN6,
    PIN7
} pin_index_t;

typedef struct
{
    unsigned logic      : 1;
    unsigned port       : 3;
    unsigned pin        : 3;
    unsigned direction  : 1;
} pin_config_t;





/* Section : Functions Declaration */

Std_ReturnType gpio_pin_check(pin_config_t * _pin);
Std_ReturnType gpio_pin_initialize_direction(pin_config_t * _pin);
Std_ReturnType gpio_pin_read_direction(pin_config_t * pin, direction_t * _direction);
Std_ReturnType gpio_pin_write_logic(pin_config_t * _pin);
Std_ReturnType gpio_pin_read_logic(pin_config_t * _pin, logic_t * _logic);
Std_ReturnType gpio_pin_toogle_logic(pin_config_t * _pin);


Std_ReturnType gpio_port_initialize_direction(port_index_t _port, uint8 _direction);
Std_ReturnType gpio_port_read_direction(port_index_t _port, uint8 * _direction);
Std_ReturnType gpio_port_write_logic(port_index_t _port, uint8 _logic);
Std_ReturnType gpio_port_read_logic(port_index_t _port, uint8 * _logic);
Std_ReturnType gpio_port_toggle_logic(port_index_t _port);


#endif	/* HAL_GPIO_H */

