#ifndef __CALC_H
#define __CALC_H

#include "app_utils.h"

/**
 * @brief Initialize calc module
 *
 * @retval SUCCESS If the initialized successfully
 * @retval ERR_INVALID_STATE If calc module alredy initialized
 */
err_t calc_init(void);

/**
 * @brief Perform calc of RMS, frequency and phase value,
 *
 * @param[out] rms float pointer of RMS value measured in V/A
 *
 * @param[out] freq float pointer of frequency value measured in Hz
 *
 * @param[out] phase float pointer of phase value (from the SYNC pulse) measured in degrees
 *
 * @param[in] sample uint16_t pointer of samples in LSB
 *
 * @param[in] len uint16_t length of samples array
 * 
 * @retval SUCCESS If the initialized successfully
 * @retval ERR_INVALID_STATE If calc module not initialized
 * @retval ERR_INVALD_DATA if error in calc process
 */
err_t calc_calc(float* rms, float* freq, float* phase, uint16_t* samples,
		uint16_t len);

#endif // __CALC_H
