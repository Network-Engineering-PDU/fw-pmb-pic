#ifndef __TIMER_H
#define __TIMER_H

#include <pic18fregs.h>

#include "app_utils.h"

typedef void(*timer_cb_t)(void);

/* Initialize and enable timer 2 */
err_t timer2_init(void);
/* Initialize timer 4 */
err_t timer4_init(void);
/* Enable timer 4 */
err_t timer4_enable(void);
/* Disable timer 4 */
err_t timer4_disable(void);

/* Return the number of milliseconds since the program started */
uint32_t millis(void);
/* Delay time in ms */
void delay(uint32_t time);

#endif // __TIMER_H
