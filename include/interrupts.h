#ifndef __INTERRUPTS_H
#define __INTERRUPTS_H

#include <pic18fregs.h>

// INTCONbits.GIE = 1;
#define ENABLE_INT()   \
	__asm              \
		BSF _INTCON, 7 \
	__endasm;

// INTCONbits.GIE = 0;
#define DISABLE_INT()  \
	__asm              \
		BCF _INTCON, 7 \
	__endasm;

err_t interrupts_init(void);

#endif // __INTERRUPTS_H
