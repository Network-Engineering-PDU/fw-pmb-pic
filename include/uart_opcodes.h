/**
 * @file uart_opcpdes.h
 *
 * @brief Definition of the UART opcodes
 *
 * @version v0.0.0
 *
 */

#ifndef UART_OPCODES_H__
#define UART_OPCODES_H__

#include <stdint.h>

/** UART opcodes. */
typedef enum {
	/** Opcode for system state */
	UART_OP_STATE  = 'a',
	/** Opcode for switches status */
	UART_OP_GET_SW = 'b',
	/** Opcode for start TX values */
	UART_OP_START  = 'c',
	/** Opcode for stop TX values */
	UART_OP_STOP   = 'd',
	/** Opcode for reset the device */
	UART_OP_RESET  = 'r',
	/** Response for FW version */
	UART_OP_FW_VER = 'v',
} uart_op_t;

typedef enum {
	/** Response success */
	UART_RSP_SUCCESS = 'A',
	/** Response ERROR */
	UART_RSP_ERROR   = 'B',
	/** Response for L1 branch main */
	UART_RSP_L1A     = 'C',
	/** Response for L2 branch main */
	UART_RSP_L2A     = 'D',
	/** Response for L3 branch main */
	UART_RSP_L3A     = 'E',
	/** Response for L1 branch aux */
	UART_RSP_L1B     = 'F',
	/** Response for L2 branch aux */
	UART_RSP_L2B     = 'G',
	/** Response for L3 branch aux */
	UART_RSP_L3B     = 'H',
} uart_rsp_t;

#endif /* UART_OPCODES_H__ */