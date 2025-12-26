#ifndef __CMD_H
#define __CMD_H

#include "app_utils.h"

/**
 * @brief Send calculated metrics via UART.
 * ALL METRICS are sent multiplied by 100
 *
 * @param[in] opcode uint8_t opcode identifying line
 * 
 * @param[in] sync_counter uint16_t sync pulses counter
 * 
 * @param[in] v float voltage in V
 *
 * @param[in] i float current in A
 *
 * @param[in] f float frequency in Hz
 *
 * @param[in] v_ph float voltage phase in deg
 *
 * @param[in] i_ph float current phase in deg
 */
void cmd_send_metrics(uint8_t opcode, uint16_t sync_counter,
		float v, float i, float f, float v_ph, float i_ph);

#endif // __CMD_H

