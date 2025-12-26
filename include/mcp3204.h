#ifndef __MCP3204_H
#define __MCP3204_H

#include <stdint.h>

#include "app_utils.h"

typedef struct mcp3204_t {
	uint8_t init;
	uint8_t ss;
	uint8_t oe;
} mcp3204_t;

err_t mcp3204_init(mcp3204_t* self, uint8_t ss, uint8_t oe);
uint16_t mcp3204_single(mcp3204_t* self, uint8_t channel);
err_t mcp3204_sample(mcp3204_t* self, uint16_t* samples, uint16_t len,
		uint8_t channel);

err_t mcp3204_sample12(uint16_t* v1, uint16_t* v2, uint16_t* v3,
		uint16_t* i1, uint16_t* i2, uint16_t* i3, uint16_t* s_v1,
		uint16_t* s_v2, uint16_t* s_v3, uint16_t* s_i1, uint16_t* s_i2,
		uint16_t* s_i3, uint16_t len);

#endif // __MCP3204_H
