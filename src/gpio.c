#include "gpio.h"

/** Global variables **********************************************************/

static uint8_t flag_init = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t gpio_init(void)
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	ANCON0 = 0xFF;
	ANCON1 = 0x9F;

	// For use RC4 and RC5 pins
	UCFGbits.UTRDIS = 1;
	UCONbits.USBEN = 0;

	return SUCCESS;
}

err_t gpio_config(uint8_t pin, gpio_mode_t mode)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;

	switch (port) {
	case (0x00):
		if (mode) {
			TRISA |= (1 << n);
		} else {
			TRISA &= ~(1 << n);
		}
		break;
	case (0x01):
		if (mode) {
			TRISB |= (1 << n);
		} else {
			TRISB &= ~(1 << n);
		}
		break;
	case (0x02):
		if (mode) {
			TRISC |= (1 << n);
		} else {
			TRISC &= ~(1 << n);
		}
		break;
	case (0x03):
		if (mode) {
			TRISD |= (1 << n);
		} else {
			TRISD &= ~(1 << n);
		}
		break;
	}

	return SUCCESS;
}

err_t gpio_set(uint8_t pin)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;

	switch (port) {
	case (0x00):
		LATA |= (1 << n);
		break;
	case (0x01):
		LATB |= (1 << n);
		break;
	case (0x02):
		LATC |= (1 << n);
		break;
	case (0x03):
		LATD |= (1 << n);
		break;
	}

	return SUCCESS;
}

err_t gpio_clear(uint8_t pin)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;

	switch (port) {
	case (0x00):
		LATA &= ~(1 << n);
		break;
	case (0x01):
		LATB &= ~(1 << n);
		break;
	case (0x02):
		LATC &= ~(1 << n);
		break;
	case (0x03):
		LATD &= ~(1 << n);
		break;
	}

	return SUCCESS;
}

err_t gpio_toggle(uint8_t pin)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;

	switch (port) {
	case (0x00):
		if ((LATA >> n) & 0x01) {
			gpio_set(pin);
		} else {
			gpio_clear(pin);
		}
		break;
	case (0x01):
		if ((LATB >> n) & 0x01) {
			gpio_set(pin);
		} else {
			gpio_clear(pin);
		}
		break;
	case (0x02):
		if ((LATC >> n) & 0x01) {
			gpio_set(pin);
		} else {
			gpio_clear(pin);
		}
		break;
	case (0x03):
		if ((LATD >> n) & 0x01) {
			gpio_set(pin);
		} else {
			gpio_clear(pin);
		}
		break;
	}

	return SUCCESS;
}

uint8_t gpio_read(uint8_t pin)
{
	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;
	uint8_t value = 0;

	switch (port) {
	case (0x00):
		value = (PORTA >> n) & 0x01;
		break;
	case (0x01):
		value = (PORTB >> n) & 0x01;
		break;
	case (0x02):
		value = (PORTC >> n) & 0x01;
		break;
	case (0x03):
		value = (PORTD >> n) & 0x01;
		break;
	}
	return value;
}

// err_t gpio_int_config(uint8_t pin, uint8_t n, uint8_t edge)
// {
// 	/* Configure interrupts */
// 	DISABLE_INT();
//
// 	RPINR1 = 11;             // RP11 (RC0) // TODO: change pin name
// 	INTCON2bits.INTEDG1 = 0; // Set INT1 falling edge
// 	INTCON3bits.INT1P  = 1;  // Set INT1 as high prio
// 	INTCON3bits.INT1E  = 1;  // Enable INT1 interrupt
//
// 	ENABLE_INT();
//
// 	return SUCCESS;
// }
