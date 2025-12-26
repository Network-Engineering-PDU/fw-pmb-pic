#ifndef __FUSES_H
#define __FUSES_H

// Disable extended instruction set
#pragma config XINST = OFF

// Use internal oscillator 12MHz
#pragma config OSC = HSPLL
#pragma config PLLDIV = 4
#pragma config CPUDIV = OSC1

// Watchdog timer OFF
#pragma config WDTEN = OFF

#endif // __FUSES_H
