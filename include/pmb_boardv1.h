/**
 * @file pmb_boardv1.h
 *
 * @brief Board definition for Power Module Base v0.1.0
 *
 * @version v0.0.0
 */

#ifndef __PMB_BOARD1_H
#define __PMB_BOARD1_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gpio.h"

#define BOARD_ID   3

/** UART LOG **/
#define PIN_TX RC6
#define PIN_RX RC7

/** UART PBM-CM **/
#define PIN_UART_TX RA0
#define PIN_UART_RX RA1

/** SPI **/
#define PIN_SPI_SDO RC7
#define PIN_SPI_SDI RB5
#define PIN_SPI_SCK RB4
#define PIN_SPI_SS1 RD4
#define PIN_SPI_SS2 RD5
#define PIN_SPI_SS3 RD7
#define PIN_SPI_SS4 RB2

/** VOLTAGE **/
#define VOLTAGE_MAIN_SS PIN_SPI_SS1
#define VOLTAGE_SEC_SS  PIN_SPI_SS2
#define PIN_SYNC        RD6

/** CURRENT **/
#define CURRENT_MAIN_SS PIN_SPI_SS3
#define CURRENT_SEC_SS  PIN_SPI_SS4

/** LEVEL SHIFTER SPI **/
// #define PIN_OE_V_MAIN RC0
// #define PIN_OE_V_SEC  RC1
#define PIN_OE_V_MAIN RD1
#define PIN_OE_V_SEC  RD1
#define PIN_OE_I_MAIN RD1
#define PIN_OE_I_SEC  RD1

/** LEVEL SHIFTER SS **/
#define PIN_DIR RD0

/** SWITCHES **/
#define SWITCHES_NUMBER 4
#define SW1             RC5
#define SW2             RC4
#define SW3             RD3
#define SW4             RD2
#define SW_LIST         {SW1, SW2, SW3, SW4}
#define SW_ACTIVE_STATE 0

#ifdef __cplusplus
}
#endif

#endif // __PMB_BOARD1_H
