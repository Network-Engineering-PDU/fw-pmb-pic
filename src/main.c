#include <stdint.h>
#include <string.h>

#include <pic18fregs.h>

#include "main.h"
#include "version.h"

#include "boards.h"
#include "app_utils.h"
#include "fuses.h"
#include "log.h"
#include "config.h"
#include "uart.h"
#include "switches.h"
#include "gpio.h"
#include "interrupts.h"
#include "timer.h"
#include "spi.h"
#include "mcp3204.h"
#include "sample.h"
#include "calc.h"

/** Global variables **********************************************************/
/** Function prototypes *******************************************************/

static err_t clock_init(void);

/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/

static err_t clock_init(void)
{
	// Enable PLL for generating 48Mhz clock from 12Mhz crystal
	OSCTUNEbits.PLLEN = 1;

	OSCCONbits.SCS = 0x0;

	return SUCCESS;
}

/** Main function *************************************************************/

void main(void)
{
	ERROR_CHECK(clock_init());
	ERROR_CHECK(interrupts_init());
	ERROR_CHECK(uart_init(115200));

	LOG_INFO(VERSION_INFO);

	ERROR_CHECK(gpio_init());
	ERROR_CHECK(sw_init());
	ERROR_CHECK(timer2_init());  // Sync and millis timer
	ERROR_CHECK(timer4_init	()); // Sample timer
	ERROR_CHECK(spi_init());
	ERROR_CHECK(sample_init());
	ERROR_CHECK(calc_init());

	LOG_INFO("Initialization complete");

	LOG_DEBUG("Branch: %d", sw_get_branch());
	LOG_DEBUG("System type: %d", sw_get_sys_type());
	LOG_DEBUG("Current type: %d", sw_get_curr_type());

	for (;;) {
		uart_fire();
		sample_fire();
	}
}
