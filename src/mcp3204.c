

#include "mcp3204.h"

#include "log.h"
#include "boards.h"
#include "timer.h"

#include "gpio.h"
#include "spi.h"

/** Global variables **********************************************************/
/** Function prototypes *******************************************************/

static uint16_t sample(uint8_t channel);

/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/

static uint16_t sample(uint8_t channel)
{
	uint8_t tx_data[2];
	uint8_t rx_frame[3];

	tx_data[0] = 0;
	tx_data[0] |= (1 << 2);               // Start bit
	tx_data[0] |= (1 << 1);               // Single mode
	tx_data[0] |= (channel & 0b100) >> 2; // Channel selection
	tx_data[1] = 0;
	tx_data[1] |= (channel & 0b011) << 6; // Channel selection

	rx_frame[0] = spi_xfer(tx_data[0]);
	rx_frame[1] = spi_xfer(tx_data[1]);
	rx_frame[2] = spi_xfer(0);

	return ((rx_frame[1] & 0x0F) << 8) | rx_frame[2]; // TODO comentar;
}

/** Public functions **********************************************************/

err_t mcp3204_init(mcp3204_t* self, uint8_t ss, uint8_t oe)
{
	self->init = 1;

	self->ss = ss;
	self->oe = oe;

	gpio_config(oe, GPIO_OUTPUT);
	gpio_clear(oe);
	gpio_config(ss, GPIO_OUTPUT);
	gpio_set(ss);

	return SUCCESS;
}

uint16_t mcp3204_single(mcp3204_t* self, uint8_t channel)
{
	if (!self->init) {
		return 0;
	}

	gpio_set(self->oe);
	gpio_clear(self->ss);
	uint16_t sample1 = sample(channel);
	gpio_set(self->ss);
	gpio_clear(self->oe);

	return sample1;
}

err_t mcp3204_sample(mcp3204_t* self, uint16_t* samples, uint16_t len,
		uint8_t channel)
{
	if (!self->init) {
		return ERR_INVALID_STATE;
	}

	for (int i = 0; i < len; i++) {
		gpio_clear(self->ss);
		samples[i] = sample(channel);
		gpio_set(self->ss);
		delay(1);
	}

	return SUCCESS;
}


err_t mcp3204_sample12(uint16_t* v1, uint16_t* v2, uint16_t* v3,
		uint16_t* i1, uint16_t* i2, uint16_t* i3, uint16_t* s_v1,
		uint16_t* s_v2, uint16_t* s_v3, uint16_t* s_i1, uint16_t* s_i2,
		uint16_t* s_i3, uint16_t len)
{
	for (int i = 0; i < len; i++) {
		gpio_clear(PIN_OE_V_MAIN); // Needs to be disabled for no interference
		gpio_clear(VOLTAGE_MAIN_SS);
		v1[i] = sample(0);
		gpio_set(VOLTAGE_MAIN_SS);
		gpio_set(PIN_OE_V_MAIN);
		gpio_clear(CURRENT_MAIN_SS);
		i1[i] = sample(0);
		gpio_set(CURRENT_MAIN_SS);
		gpio_clear(PIN_OE_V_SEC);
		gpio_clear(VOLTAGE_SEC_SS);
		s_v1[i] = sample(0);
		gpio_set(VOLTAGE_SEC_SS);
		gpio_set(PIN_OE_V_SEC);
		gpio_clear(CURRENT_SEC_SS);
		s_i1[i] = sample(0);
		gpio_set(CURRENT_SEC_SS);
		gpio_clear(PIN_OE_V_MAIN);
		gpio_clear(VOLTAGE_MAIN_SS);
		v2[i] = sample(1);
		gpio_set(VOLTAGE_MAIN_SS);
		gpio_set(PIN_OE_V_MAIN);
		gpio_clear(CURRENT_MAIN_SS);
		i2[i] = sample(1);
		gpio_set(CURRENT_MAIN_SS);
		gpio_clear(PIN_OE_V_SEC);
		gpio_clear(VOLTAGE_SEC_SS);
		s_v2[i] = sample(1);
		gpio_set(VOLTAGE_SEC_SS);
		gpio_set(PIN_OE_V_SEC);
		gpio_clear(CURRENT_SEC_SS);
		s_i2[i] = sample(1);
		gpio_set(CURRENT_SEC_SS);
		gpio_clear(PIN_OE_V_MAIN);
		gpio_clear(VOLTAGE_MAIN_SS);
		v3[i] = sample(2);
		gpio_set(VOLTAGE_MAIN_SS);
		gpio_set(PIN_OE_V_MAIN);
		gpio_clear(CURRENT_MAIN_SS);
		i3[i] = sample(2);
		gpio_set(CURRENT_MAIN_SS);
		gpio_clear(PIN_OE_V_SEC);
		gpio_clear(VOLTAGE_SEC_SS);
		s_v3[i] = sample(2);
		gpio_set(VOLTAGE_SEC_SS);
		gpio_set(PIN_OE_V_SEC);
		gpio_clear(CURRENT_SEC_SS);
		s_i3[i] = sample(2);
		gpio_set(CURRENT_SEC_SS);
	}

	return SUCCESS;
}