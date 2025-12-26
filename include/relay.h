#ifndef __RELAY_H
#define __RELAY_H

#include <stdint.h>

#include "app_utils.h"

err_t relay_init();
err_t relay_set();
err_t relay_reset();
uint8_t relay_get();

#endif // __RELAY_H
