#include <stdint.h>

#include "app_utils.h"

#include <pic18fregs.h>

/** Signal handlers ***********************************************************/

extern void tmr2_handler(void);
extern void tmr4_handler(void);
extern void rx2_handler(void);
// extern void ccp_handler();
// extern void i2c_handler();
// extern void int1_handler();
// extern void int2_handler();

/** Interrupt handler *********************************************************/

void high_int(void) __interrupt (1)
{
	/* TMR2 MATCH event */
	if (PIR1bits.TMR2IF) {
		PIR1bits.TMR2IF = 0;
		tmr2_handler();
	}

	/* TMR2 MATCH event */
	if (PIR3bits.TMR4IF) {
		PIR3bits.TMR4IF = 0;
		tmr4_handler();
	}

	// /* CCP2 event */
	// if (PIR2bits.CCP2IF) {
	// 	PIR2bits.CCP2IF = 0;
	// 	ccp_handler();
	// }

	// /* PEIE event */
	// if (PIR1bits.SSPIF) {
	// 	PIR1bits.SSPIF = 0;
	// 	i2c_handler();
	// }

	// /* INT1 event */
	// if (INTCON3bits.INT1IF) {
	// 	INTCON3bits.INT1IF = 0;
	// 	int1_handler();
	// }

	// /* INT2 event */
	// if (INTCON3bits.INT2IF) {
	// 	INTCON3bits.INT2IF = 0;
	// 	int2_handler();
	// }
}

void low_int(void) __interrupt (2)
{
	/* EUSART2 RX event */
	if (PIR3bits.RC2IF) {
		PIR3bits.RC2IF = 0;
		rx2_handler();
	}
}

err_t interrupts_init(void)
{
	INTCONbits.GIEH = 0; // First disable all interrupts
	RCONbits.IPEN   = 1; // Enable priorities
	INTCONbits.GIEL = 1; // Activate low priority interrpts
	INTCONbits.GIEH = 1; // Enable all interrupts

	return SUCCESS;
}
