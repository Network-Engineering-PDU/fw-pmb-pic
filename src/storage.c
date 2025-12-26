#include "storage.h"
#include "flash.h"

#define STORAGE_ADDR 0xFB00
#define STORAGE_MAGICN 0xABADCAFE

err_t storage_init(void)
{
	return SUCCESS;
}

err_t storage_read(storage_data_t* data)
{
	flash_read(STORAGE_ADDR, (uint8_t*)data, sizeof(storage_data_t));
	if (data->magic_number != STORAGE_MAGICN) {
		data->magic_number = STORAGE_MAGICN;
		data->relay_status = 0;
	}
	return SUCCESS;
}

err_t storage_write(storage_data_t* data)
{
	flash_erase(STORAGE_ADDR);
	uint8_t* array_data = (uint8_t*)data;
	uint16_t word;
	uint8_t bh, bl;
	for (int i = 0; i < sizeof(storage_data_t); i=i+2) {
		bh = array_data[i];
		if (i < sizeof(storage_data_t) - 1) {
			bl = array_data[i+1];
		} else {
			bl = 0xFF;
		}
		word = ((uint16_t)bl << 8) | bh;
		flash_write_word(STORAGE_ADDR + i, word);
	}
	return SUCCESS;
}
