#ifndef __SPI_H
#define __SPI_H

#include <stdint.h>

#include "app_utils.h"

err_t spi_init(void);
err_t spi_uninit(void);
uint8_t spi_xfer(uint8_t data);
void spi_xfer_block(const uint8_t* tx_data, const uint8_t rx_data,
		uint8_t tx_size, uint8_t rx_size);

#endif // __SPI_H
