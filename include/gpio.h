#ifndef __GPIO_H
#define __GPIO_H

#include <pic18fregs.h>
#include <stdint.h>

#include "app_utils.h"

#define RA7 0x07
#define RA6 0x06
#define RA5 0x05
#define RA3 0x03
#define RA2 0x02
#define RA1 0x01
#define RA0 0x00

#define RB7 0x17
#define RB6 0x16
#define RB5 0x15
#define RB4 0x14
#define RB3 0x13
#define RB2 0x12
#define RB1 0x11
#define RB0 0x10

#define RC7 0x27
#define RC6 0x26
#define RC5 0x25
#define RC4 0x24
#define RC2 0x22
#define RC1 0x21
#define RC0 0x20

#define RD7 0x37
#define RD6 0x36
#define RD5 0x35
#define RD4 0x34
#define RD3 0x33
#define RD2 0x32
#define RD1 0x31
#define RD0 0x30

#define AN0  0x00
#define AN1  0x01
#define AN2  0x02
#define AN3  0x03
#define AN4  0x04
#define AN8  0x08
#define AN9  0x09
#define AN10 0x0A
#define AN11 0x0B
#define AN12 0x0C

typedef enum {
	GPIO_OUTPUT = 0,
	GPIO_INPUT  = 1,
} gpio_mode_t;

err_t gpio_init(void);
err_t gpio_config(uint8_t pin, gpio_mode_t mode);
err_t gpio_set(uint8_t pin);
err_t gpio_clear(uint8_t pin);
err_t gpio_toggle(uint8_t pin);
uint8_t gpio_read(uint8_t pin);

#endif // __GPIO_H
