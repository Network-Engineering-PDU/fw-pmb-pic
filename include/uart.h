#ifndef __UART_H
#define __UART_H

#include <pic18fregs.h>
#include <stdint.h>

#include "app_utils.h"

err_t uart_init(uint32_t baud);
void uart_fire(void);
err_t uart_tx(uint8_t txd);
char uart_rx(void);

#endif // __UART_H
