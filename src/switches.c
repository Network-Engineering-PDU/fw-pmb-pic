#include "switches.h"

#include "gpio.h"

#include "boards.h"

/** Global variables **********************************************************/

static uint8_t flag_init = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t sw_init(void)
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	uint8_t sw_list[] = SW_LIST;

	for (int i = 0; i < SWITCHES_NUMBER; i++) {
		gpio_config(sw_list[i], GPIO_INPUT);
	}

	return SUCCESS;
}

uint8_t sw_get(void)
{
	uint8_t value = 0;
	value |= ((gpio_read(SW1) ? 0 : 1) << 0);
	value |= ((gpio_read(SW2) ? 0 : 1) << 1);
	value |= ((gpio_read(SW3) ? 0 : 1) << 2);
	value |= ((gpio_read(SW4) ? 0 : 1) << 3);
	return value;
}

uint8_t sw_get_branch(void)
{
	return sw_get() & 0b1;
}

uint8_t sw_get_sys_type(void)
{
	return (sw_get() >> 1) & 0b11;
}

uint8_t sw_get_curr_type(void)
{
	return (sw_get() >> 3) & 0b1;
}
