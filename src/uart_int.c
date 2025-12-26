#include "uart.h"
#include "config.h"
#include "gpio.h"
#include "boards.h"
#include "log.h"
#include "switches.h"
#include "uart_opcodes.h"

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#define BRG_BAUD(freq, baud) (((freq) / (baud) / 4) - 1)

/** Global variables **********************************************************/

FILE *stdout = STREAM_USER;
FILE *stdin = STREAM_USER;

static uint8_t flag_init = 0;
static int opcode;
static bool op_rcv = false;
static bool op_err = false;

extern void cmd_proccess(uint8_t opcode);

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/

void rx2_handler(void)
{
	if (op_rcv) {
		op_err = true;
	}
	op_rcv = true;
	opcode = RCREG2;
}

/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t uart_init(uint32_t baud)
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	RPOR0 = 5;   // Assign RP0 to EUSART2 TX function
	RPINR16 = 1; // Assign RP1 to EUSART2 RX function

	// Stop TX
	TXSTA2bits.TXEN = 0;

	// Set baudrate
	uint16_t brg = BRG_BAUD(FREQ_CPU, baud);
	TXSTA2bits.BRGH = 1;
	BAUDCON2bits.BRG16 = 1;
	SPBRG2 = (brg & 0xFF);
	SPBRGH2 = ((brg >> 8) & 0xFF);

	// Configure UART
	TXSTA2bits.SYNC = 0;
	IPR3bits.RC2IP  = 0; // Low priority interrupt
	PIE3bits.RC2IE  = 1; // Enable receive interrupt
	PIE3bits.TX2IE  = 0;
	TXSTA2bits.TX9  = 0;
	RCSTA2bits.RX9  = 0;

	// Start RX and TX
	TXSTA2bits.TXEN = 1;
	RCSTA2bits.CREN = 1;
	RCSTA2bits.SPEN = 1;

	return SUCCESS;
}

void uart_fire(void)
{
	if (op_err) {
		op_err = false;
		LOG_ERROR("UART error");
	}
	if (op_rcv) {
		op_rcv = false;
		cmd_proccess(opcode);
	}
}

err_t uart_tx(uint8_t txd)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	while (!TXSTA2bits.TRMT);
	TXREG2 = txd;

	return SUCCESS;
}

void putchar(char C) __wparam
{
	uart_tx(C);
}
