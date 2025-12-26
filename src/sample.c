
#include "sample.h"

#include "log.h"
#include "boards.h"
#include "timer.h"
#include "gpio.h"
#include "switches.h"
#include "mcp3204.h"
#include "calc.h"
#include "cmd.h"
#include "uart_opcodes.h"

#define N_SAMPLES 128

#define VOLTAGE_THRESHOLD 10     // V
#define CURRENT_THRESHOLD 0.1    // A
#define CAL_FACTOR_V      0.415  // 5V / 2^12 / 3k3 * (3k3 + 2*510k) / -0.8dB (sallen-key)
#define CAL_FACTOR_I_MLX  0.024  // Experimetal
#define CAL_FACTOR_I_TRA  0.0115 // Experimetal, theorical: 5V / 2^12 / 51mV / 2 * 1000mA / -0.8dB (sallen-key)
#define PHASE_CALIB_MLX   37.0f  // deg, experimetal, hacer la corrección en segundos, no en deg, por si cambia la frecuencia

enum {
	CURR_MLX = 0,
	CURR_TRA = 1,
};

/** Global variables **********************************************************/

static uint16_t v_samples[N_SAMPLES];
static uint16_t i_samples[N_SAMPLES];

static uint8_t flag_init = 0;
static uint8_t flag_sync = 0;
static uint8_t flag_start = 0;
static uint8_t flag_done = 0;

static mcp3204_t mcp3204[4];

static uint8_t line = 0;
static uint8_t voltage_current = 0;
static uint16_t i = 0;

static uint16_t sync_counter = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/

void tmr4_handler(void)
{
	uint16_t sample = 0;
	if (line < 6) {
		// (line >> 1) & 0x3 cause is a 00,01,10 sequence for select the phase
		sample = mcp3204_single(&mcp3204[line % 2], (line >> 1) & 0x3);
	} else {
		// line+2 cause (line >> 1) is 00,01,10,11; we have 3ph: 00,01,10;
		// in AUX is 11,00,01, so (line >> 1) is 00,01,10
		sample = mcp3204_single(&mcp3204[(line % 2) + 2], (line+2 >> 1) & 0x3);
	}
	if (line % 2 == 0) {
		v_samples[i] = sample;
		line++;
	} else {
		i_samples[i] = sample;
		line--;
		i++;
	}
	if (i >= N_SAMPLES) {
		flag_done = 1;
		i = 0;
	}
}

void sync_cb(void)
{
	static uint8_t sync_status = 0;
	if (!flag_start) {
		return;
	}
	if (sync_status) {
		sync_status = 0;
		gpio_clear(PIN_SYNC);
	} else {
		gpio_set(PIN_SYNC);
		sync_counter++;
		sync_status = 1;
		timer4_enable();
	}
}

/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t sample_init(void)
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	gpio_config(PIN_SYNC, GPIO_OUTPUT);

	gpio_config(PIN_DIR, GPIO_OUTPUT); // Level shifter SS
	gpio_clear(PIN_DIR);               // A 0 is from uC to ADC

	mcp3204_init(&mcp3204[0], VOLTAGE_MAIN_SS, PIN_OE_V_MAIN);
	mcp3204_init(&mcp3204[1], CURRENT_MAIN_SS, PIN_OE_I_MAIN);
	mcp3204_init(&mcp3204[2], VOLTAGE_SEC_SS, PIN_OE_V_SEC);
	mcp3204_init(&mcp3204[3], CURRENT_SEC_SS, PIN_OE_I_SEC);

	return SUCCESS;
}

err_t sample_start(void)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	line = 0;
	voltage_current = 0;
	flag_start = 1;

	return SUCCESS;
}

err_t sample_stop(void)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	line = 0;
	voltage_current = 0;
	flag_start = 0;
	timer4_disable();

	return SUCCESS;
}

err_t sample_fire(void)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	if (flag_done) {
		flag_done = 0;
		timer4_disable();
		float v_rms, i_rms, v_phase, i_phase;
		float freq = 0;
		calc_calc(&v_rms, &freq, &v_phase, v_samples, N_SAMPLES);
		calc_calc(&i_rms, &freq, &i_phase, i_samples, N_SAMPLES);
		v_rms *= CAL_FACTOR_V;
		switch (sw_get_curr_type()) {
		case CURR_MLX:
			i_rms *= CAL_FACTOR_I_MLX;
			// TODO: hacer la corrección en segundos, no en deg, por si cambia la frecuencia
			i_phase += PHASE_CALIB_MLX;
			break;
		case CURR_TRA:
			i_rms *= CAL_FACTOR_I_TRA;
			break;
		default:
			LOG_ERROR("No valid current type");
			i_rms *= 1;
			break;
		}

		// Measured current lower than a threshold is ignored
		// Comparisons in floats are not working, comparing in integers
		if ((int)(v_rms*10) < VOLTAGE_THRESHOLD*10) {
			v_rms = 0;
			i_rms = 0;
			v_phase = 0;
			i_phase = 0;
			freq = 0;
		}
		if ((int)(i_rms*10) < CURRENT_THRESHOLD*10) {
			i_rms = 0;
			i_phase = 0;
		}

		const char* params[] = {"L1A", "L2A", "L3A", "L1B", "L2B", "L3B"};
		LOG_INFO("[%s] %ld mV, %ld mA, %ld Hz, Vph: %ld, Iph: %ld",
				params[line/2], (uint32_t)(v_rms*1000), (uint32_t)(i_rms*1000),
				(uint32_t)(freq*1000), (int32_t)v_phase, (int32_t)i_phase);
		// line 0: UART_RSP_L1A; line 2: UART_RSP_L2A; line 4: UART_RSP_L3A;...
		uint8_t opcode = UART_RSP_L1A + (line / 2);
		cmd_send_metrics(opcode, sync_counter,
				v_rms, i_rms, freq, v_phase, i_phase);
#if 0
		// if (line == 0) {
			printf("######### SYNC counter = %d\r\n", sync_counter);
			for (int i = 0; i < N_SAMPLES; i++) {
				printf("%d,%d\r\n", v_samples[i], i_samples[i]);
			}
			printf("********* SYNC counter = %d\r\n", sync_counter);
		// }
#endif
		// line = {0, 2, 4, 6, 8, 10}
		line = (line + 2) % 12;
	}

	return SUCCESS;
}
