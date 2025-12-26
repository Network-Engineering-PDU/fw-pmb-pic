/**
 * @file evk_boardv1.h
 *
 * @brief Board definition for Evaluation Kit v1
 *
 * @version v0.0.0
 */

#ifndef __EVK_BOARD1_H
#define __EVK_BOARD1_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gpio.h"

#define BOARD_ID   1

/** GENERIC **/
#define PIN_SDA  RB5
#define PIN_SCL  RB4

/** UART **/
#define PIN_TX   RC6
#define PIN_RX   RC7

/** BUTTONS **/
#define BUTTONS_NUMBER        2
#define BTN_1                 RC0
#define BTN_2                 RC1
#define BUTTONS_LIST          {BTN_1, BTN_2}
#define BUTTONS_ACTIVE_STATE  0

/** LEDS **/
#define LEDS_NUMBER           8
#define LED_1                 RB7
#define LED_2                 RB6
#define LED_3                 RB5
#define LED_4                 RB4
#define LED_5                 RB3
#define LED_6                 RB2
#define LED_7                 RB1
#define LED_8                 RB0
#define LEDS_LIST             {LED_1, LED_2, LED_3, LED_4, LED_5, LED_6, LED_7, LED_8}
#define LEDS_ACTIVE_STATE     0

/** POTENTIOMETER **/
#define POT_1                 AN0

/** OPTOCOUPLER **/
#define PIN_VOLTAGE           RC0

// TODO: include cap-touch, temp-sensor, pot, USB?

#ifdef __cplusplus
}
#endif

#endif // __EVK_BOARD1_H
