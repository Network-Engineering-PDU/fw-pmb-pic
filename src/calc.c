#include <math.h>

#include "calc.h"
#include "log.h"
#include "boards.h"

#include "mcp3204.h"

#define N_CROSS 20
#define HYST    10
#define FS      1000 // In Hz, 1ms/2 = 500 us

typedef enum {
	STATE_UP,
	STATE_UP_WAIT,
	STATE_DOWN,
	STATE_DOWN_WAIT,
} state_t;

/** Global variables **********************************************************/

static uint8_t flag_init = 0;
static int n_cross;
static state_t state;

/** Function prototypes *******************************************************/

/**
 * @brief Calculate the zero cross point between two samples. Assumes that the
 * two points are joined by a straight line.
 *
 * @param[in] x1 First sample.
 *
 * @param[in] x2 Second sample.
 *
 * @retval Result of the calculation (float).
 */
static float get_crosses(uint16_t x1, uint16_t x2);

/**
 * @brief Calculates the frequency and the total phase of a given signal.
 *
 * @param[in] in     Pointer to an array with the samples.
 *
 * @param[out] freq  Pointer to the frequency value.
 *
 * @param[out] phase Pointer to the total phase value.
 *
 * @param[in] avg    Average value of the signal.
 *
 * @param[in] len    Signal length.
 *
 * @retval           SUCCESS on success, an error code otherwise.
 */
static err_t get_freq_phase(const uint16_t* samples, float* freq, float* phase,
		uint16_t avg, uint16_t len);

/** Callback definitions ******************************************************/

static float get_crosses(uint16_t x1, uint16_t x2)
{
	return (float)x1 / (float)(x1 - x2);
}

static err_t get_freq_phase(const uint16_t* samples, float* freq, float* phase,
		uint16_t avg, uint16_t len)
{
	float crosses[N_CROSS];
	for (int i = 0; i < N_CROSS; i++) {
		crosses[i] = 0;
	}
	n_cross = 0;

	state = STATE_DOWN_WAIT;
	for (int i = 0; i < len - 1; i++) {
		int16_t x1 = (int16_t)samples[i] - avg;
		int16_t x2 = (int16_t)samples[i + 1] - avg;

		if (n_cross >= N_CROSS) {
			break;
		}

		if (state == STATE_UP) {
			if (x2 < 0) {
				crosses[n_cross++] = (i + get_crosses(x1, x2)) / FS;
				state = STATE_DOWN_WAIT;
			}
		} else if (state == STATE_UP_WAIT) {
			if (x1 > HYST) {
				state = STATE_UP;
			}
		} else if (state == STATE_DOWN) {
			if (x2 > 0) {
				crosses[n_cross++] = (i + get_crosses(x1, x2)) / FS;
				state = STATE_UP_WAIT;
			}
		} else if (state == STATE_DOWN_WAIT) {
			if (x1 < -HYST) {
				state = STATE_DOWN;
			}
		}
	}

	if (n_cross % 2 == 0) { // n_cross even
		n_cross--;
	}

	if (n_cross < 3) {
		*phase = 0;
		return ERR_INVALD_DATA;
	}

	float sum = 0;
	for (int i = 0; i < n_cross - 1; i++) {
		sum += crosses[i + 1] - crosses[i];
	}

	float period = 0;
	if (*freq < 10) {
		period = 2 * sum / (n_cross - 1);
		*freq = 1 / period;
	} else {
		period = 1 / *freq;
	}

	sum = 0;
	for (int i = 0; i < n_cross; i++) {
		float aux = crosses[i] - (i * period / 2);
		sum += aux;
	}

	*phase = sum / n_cross / period * 360; // 0 - 360

	return SUCCESS;
}

/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t calc_init(void)
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	return SUCCESS;
}

err_t calc_calc(float* rms, float* freq, float* phase, uint16_t* samples,
		uint16_t len)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}
	
	float sum = 0;
	for (uint8_t i = 0; i < len; i++) {
		sum += samples[i];
	}
	float avg = sum / len;

	get_freq_phase(samples, freq, phase, avg, len);
	if (*freq < 40 || *freq > 70) {
		*rms = 0;
		*phase = 0;
		*freq = 0;
	}

	float period_len = FS / *freq;
	uint16_t n_periods = len / period_len;
	uint16_t rms_len = period_len * n_periods + 0.5; // 0.5 to round value

	// Average value with full periods
	sum = 0;
	for (uint8_t i = 0; i < rms_len; i++) {
		sum += samples[i];
	}
	avg = sum / rms_len;

	float sq_sum = 0;
	for (uint8_t i = 0; i < rms_len; i++) {
		sq_sum += ((samples[i] - avg) * (samples[i] - avg));
	}

	*rms = sqrtf(sq_sum / rms_len);

	return SUCCESS;
}
