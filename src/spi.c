#include "spi.h"

#include "boards.h"
#include "gpio.h"

/** Global variables **********************************************************/

static uint8_t flag_init = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t spi_init(void)
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	// Clock Fosc / 64 = 250kHz
	SSP1CON1bits.SSPM0 = 0;
	SSP1CON1bits.SSPM1 = 1;
	SSP1CON1bits.SSPM2 = 0;
	SSP1CON1bits.SSPM3 = 0;
	// Clock polarity
	SSP1CON1bits.CKP = 0; // High active
	SSP1STATbits.SMP = 0; // RX read at the data output time start
	SSP1STATbits.CKE = 0; // TX in rising edge

	gpio_config(PIN_SPI_SCK, GPIO_OUTPUT);
	gpio_config(PIN_SPI_SDO, GPIO_OUTPUT);
	gpio_config(PIN_SPI_SDI, GPIO_INPUT);

	// Enable
	SSP1CON1bits.SSPEN = 1;

	return SUCCESS;
}

err_t spi_uninit(void)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 0;

	// TODO add flag_init
	SSP1CON1bits.SSPEN = 0;

	return SUCCESS;
}

uint8_t spi_xfer(uint8_t data)
{
	SSP1BUF = data;
	while (!PIR1bits.SSP1IF);
	PIR1bits.SSP1IF = 0;
	return SSP1BUF;
}

void spi_xfer_block(const uint8_t* tx_data, const uint8_t rx_data,
		uint8_t tx_size, uint8_t rx_size)
{
	(void) tx_data;
	(void) rx_data;
	(void) tx_size;
	(void) rx_size;
	// uint8_t* data = block;
	// while (block_size--) {
	// 	SSP1BUF = *data;
	// 	while (!PIR1bits.SSP1IF);
	// 	PIR1bits.SSP1IF = 0;
	// 	*data++ = SSP1BUF;
	// }
}
