#ifndef __SWITCHES_H
#define __SWITCHES_H

#include <stdint.h>

#include "app_utils.h"

err_t sw_init(void);
uint8_t sw_get(void);
uint8_t sw_get_branch(void);
uint8_t sw_get_sys_type(void);
uint8_t sw_get_curr_type(void);

#endif // __SWITCHES_H
