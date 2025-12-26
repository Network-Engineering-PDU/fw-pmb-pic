#include "flash.h"
#include "interrupts.h"

// EECON2 = 0x55;
// EECON2 = 0xAA;
#define REQ_SEQ()      \
	__asm              \
		MOVLW 55h      \
		MOVWF _EECON2  \
		MOVLW 0AAh     \
		MOVWF _EECON2  \
	__endasm

/** Global variables **********************************************************/
static uint8_t flag_init = 0;
/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/
/** Public functions **********************************************************/
err_t flash_init(void)
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;
	return SUCCESS;
}

err_t flash_read(uint32_t addr, uint8_t* data, uint16_t len)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	/* Load Table Pointer with the address of the data to be read */
	TBLPTRU = (addr >> 16) & 0x1F;
	TBLPTRH = (addr >> 8) & 0xFF;
	TBLPTRL = addr & 0xFF;

	for (int i = 0; i < len; i++) {
		/* Read into TABLAT and increment */
		__asm
			TBLRD*+
		__endasm;

		/* Get data */
		data[i] = TABLAT;
	}

	return SUCCESS;
}


err_t flash_write(uint32_t addr, uint8_t* data)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	/* Erase block */
	// Load TBLPTR with the base address of the memory block, minus 1
	flash_erase(addr - 1);

	// Need to write 16 blocks of 64 to write one erase block of 1024
	const int write_counter = 16;
	const int counter = 64;

	for (int i = 0; i < write_counter; i++) {
		/* Restart buffer */
		uint8_t buffer[64];

		/* Fill and write buffer */
		for (int j = 0; j < counter; j++) {
			buffer[j] = data[i+j];
			TABLAT = buffer[j];
			__asm
				TBLWT*+
			__endasm;
		}

		/* Program memory */

		/* Enable write to memory */
		EECON1bits.WREN  = 1;

		/* Disable interrupts */
		DISABLE_INT();

		/* Write H'55' and H'AA' to EECON2 */
		REQ_SEQ();

		/* Start program (CPU stall) */
		EECON1bits.WR = 1;

		/* Re-enable interrupts */
		ENABLE_INT();

		/* Disable write to memory */
		EECON1bits.WREN  = 0;

		EECON1bits.WRERR = 0;
	}

	return SUCCESS;
}

uint16_t flash_read_word(uint32_t addr)
{
	uint16_t data = 0;

	/* Load Table Pointer with the address of the data to be read */
	TBLPTRU = (addr >> 16) & 0x1F;
	TBLPTRH = (addr >> 8) & 0xFF;
	TBLPTRL = addr & 0xFF;

	/* Read into TABLAT and increment */
	__asm
		TBLRD*+
	__endasm;

	/* Get data */
	data = TABLAT;

	/* Read into TABLAT and increment */
	__asm
		TBLRD*+
	__endasm;

	/* Get data */
	data |= (TABLAT << 8) & 0xFF00;

	return data;
}

err_t flash_write_word(uint32_t addr, uint16_t data)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	/* Load Table Pointer with the address of the data to be written */
	TBLPTRU = (addr >> 16) & 0x1F;
	TBLPTRH = (addr >> 8) & 0xFF;
	TBLPTRL = addr & 0xFF;

	/* LSB of word to be written */
	TABLAT = data & 0xFF;

	__asm
		TBLWT*+
	__endasm;

	/* MSB of word to be written */
	TABLAT = (data >> 8) & 0xFF;

	/* The last table write must not increment the table pointer! The table
	pointer needs to point to the MSB before starting the write operation */
	__asm
		TBLWT*
	__endasm;

	/* Set the write enable bit to enable byte writes */
	EECON1bits.WPROG = 1;
	EECON1bits.WREN  = 1;

	/* Disable interrupts */
	DISABLE_INT();

	/* Write H'55' and H'AA' to EECON2 */
	REQ_SEQ();

	/* Start program (CPU stall) */
	EECON1bits.WR = 1;

	/* Re-enable interrupts */
	ENABLE_INT();
	EECON1bits.WPROG = 0;
	EECON1bits.WREN  = 0;

	return SUCCESS;
}

err_t flash_erase(uint32_t addr)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	/* Load Table Pointer with the address of the data to be erased */
	TBLPTRU = (addr >> 16) & 0x1F;
	TBLPTRH = (addr >> 8) & 0xFF;
	TBLPTRL = addr & 0xFF;

	/* Enable write to memory and erase operation */
	EECON1bits.WREN  = 1;
	EECON1bits.FREE  = 1;

	/* Disable interrupts */
	DISABLE_INT();

	/* Write H'55' and H'AA' to EECON2 */
	REQ_SEQ();

	/* Start erase (CPU stall) */
	EECON1bits.WR = 1;

	/* Re-enable interrupts */
	ENABLE_INT();
	EECON1bits.WREN = 0;
	EECON1bits.FREE = 0;

	return SUCCESS;
}
