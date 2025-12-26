#ifndef __FLASH_H
#define __FLASH_H

#include <pic18fregs.h>
#include <stdint.h>

#include "app_utils.h"

err_t flash_init(void);
err_t flash_read(uint32_t addr, uint8_t* data, uint16_t len);
err_t flash_write(uint32_t addr, uint8_t* data);
uint16_t flash_read_word(uint32_t addr);
err_t flash_write_word(uint32_t addr, uint16_t data);
err_t flash_erase(uint32_t addr);

#endif // __FLASH_H
