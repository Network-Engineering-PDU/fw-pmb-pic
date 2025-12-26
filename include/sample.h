#ifndef __SAMPLE_H
#define __SAMPLE_H

#include <stdint.h>

#include "app_utils.h"

/**
 * @brief Initialize sample module.
 * Init SYNC gpio, level shifter and 4 mcp2304 instances
 *
 * @retval SUCCESS If the initialized successfully
 * @retval ERR_INVALID_STATE If sample module alredy initialized
 */
err_t sample_init(void);


/**
 * @brief Start sample acquisition
 *
 * @retval SUCCESS If the initialized successfully
 * @retval ERR_INVALID_STATE If sample module not initialized
 */
err_t sample_start(void);

/**
 * @brief Stop sample acquisition
 *
 * @retval SUCCESS If the initialized successfully
 * @retval ERR_INVALID_STATE If sample module not initialized
 */
err_t sample_stop(void);

/**
 * @brief Fire sample function.
 * If module started and SYNC signal, starts a timer for sample acquisition
 * If acquisition done, stop timer, calc metrics, apply V/I/ph calibrations,
 * check nose thresholds and and send metrics
 *
 * @retval SUCCESS If the initialized successfully
 * @retval ERR_INVALID_STATE If sample module not initialized
 */
err_t sample_fire(void);


#endif // __SAMPLE_H
