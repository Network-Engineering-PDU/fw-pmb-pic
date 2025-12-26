#include "timer.h"
#include <pic18fregs.h>
#include "interrupts.h"
#include "log.h"

/** Global variables **********************************************************/

volatile static uint32_t tmr2_counter = 0;
volatile static uint32_t sync_counter = 0;

extern void sync_cb(void);

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/

void tmr2_handler(void)
{
	tmr2_counter++;
	sync_counter++;
	/* Generates a pulse each 1s */
	if (sync_counter == 500) {
		sync_counter = 0;
		sync_cb();
	}
}

/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t timer2_init(void)
{
	/* TIMER 2 configured to 1ms, is used for sync and millis timer */
	/* Clock = Fosc/4 = 48M/4 = 12M */

	T2CONbits.TMR2ON = 0; // Disable timer and reset internal status

	/* Configure timer with 1 post/preescaler */
	T2CONbits.T2CKPS  = 0b11;   // Preescaler is 1:16
	T2CONbits.T2OUTPS = 0b0010; // Postscale is 1:3

	/* Configure interrupts */
	DISABLE_INT();
	IPR1bits.TMR2IP  = 1; // Set TMR2 MATCH as high prio
	PIE1bits.TMR2IE  = 1; // Enable TMR2 MATCH interrupt
	ENABLE_INT();

	PR2 = 249; // Timer2 Period Register

	T2CONbits.TMR2ON = 1; // Enable timer

	return SUCCESS;
}

err_t timer4_init(void)
{
	/* TIMER 4 configured to 500us, is used for sampling voltage and current */
	/* Clock = Fosc/4 = 48M/4 = 12M */

	T4CONbits.TMR4ON = 0; // Disable timer and reset internal status

	/* Configure timer with 1 post/preescaler */
	T4CONbits.T4CKPS  = 0b11;   // Preescaler is 1:16
	T4CONbits.T4OUTPS = 0b0010; // Postscale is 1:3

	/* Configure interrupts */
	DISABLE_INT();
	IPR3bits.TMR4IP  = 1; // Set TMR4 MATCH as high prio
	PIE3bits.TMR4IE  = 1; // Enable TMR4 MATCH interrupt
	ENABLE_INT();

	PR4 = 124; // Timer4 Period Register (125-1)
	// 1/(12MHz/16/3)*x = 0.5ms; x = 125; PR = x -1 = 124

	return SUCCESS;
}

err_t timer4_enable(void)
{
	TMR4 = 0; // Reset timer
	T4CONbits.TMR4ON = 1; // Enable timer

	return SUCCESS;
}

err_t timer4_disable(void)
{
	T4CONbits.TMR4ON = 0; // Disable timer

	return SUCCESS;
}

uint32_t millis(void)
{
	return tmr2_counter;
}

void delay(uint32_t time)
{
	uint32_t time_init = millis();
	while (time_init + time > millis());
}
