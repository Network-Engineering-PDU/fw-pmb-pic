#include <pic18fregs.h>

#include "uart.h"
#include "config.h"
#include "gpio.h"
#include "timer.h"
#include "sample.h"
#include "boards.h"
#include "log.h"
#include "switches.h"
#include "uart_opcodes.h"
#include "version.h"

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#define RESET() \
	__asm       \
		RESET   \
	__endasm;

/** Global variables **********************************************************/
/** Function prototypes *******************************************************/

static void send_rsp(uint8_t rsp, const char* data);

/** Callback definitions ******************************************************/

void cmd_proccess(uint8_t opcode)
{
	char buff[20];
	switch (opcode) {
	case UART_OP_STATE:
		send_rsp(UART_RSP_SUCCESS, "0");
		break;
	case UART_OP_GET_SW:
		sprintf(buff, "%d", sw_get());
		send_rsp(UART_RSP_SUCCESS, buff);
		break;
	case UART_OP_START:
		send_rsp(UART_RSP_SUCCESS, "0");
		sample_start();
		break;
	case UART_OP_STOP:
		send_rsp(UART_RSP_SUCCESS, "0");
		sample_stop();
		break;
	case UART_OP_RESET:
		send_rsp(UART_RSP_SUCCESS, "0");
		delay(1000);
		RESET();
		break;
	case UART_OP_FW_VER:
		sprintf(buff, "%d.%d.%d", VERSION_MAJOR, VERSION_MINOR, VERSION_FIX);
		send_rsp(UART_RSP_SUCCESS, buff);
		break;
	default:
		LOG_ERROR("INVALID_OPCODE");
		send_rsp(UART_RSP_ERROR, "");
		break;
	}
}

/** Function definitions ******************************************************/

static void send_rsp(uint8_t rsp, const char* data)
{
	putchar(':');
	putchar(rsp);
	putchar(',');
	printf("%s\n\r", data);
}

/** Public functions **********************************************************/

void cmd_send_metrics(uint8_t opcode, uint16_t sync_counter,
		float v, float i, float f, float v_ph, float i_ph)
{
	putchar(':');
	putchar(opcode);
	putchar(',');
	printf("%d,%ld %ld %ld %ld %ld\n\r", sync_counter,
			(int32_t)(v*100), (int32_t)(i*100), (int32_t)(f*100),
			(int32_t)(v_ph*100), (int32_t)(i_ph*100));

}