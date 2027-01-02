/*
 * hcsr04.c
 *
 *  Created on: Dec 26, 2026
 *      Author: Shyam Kishan
 */

#include "hcsr04.h"

static TIM_HandleTypeDef *s_htim = NULL;

void HCSR04_Init(hcsr04_t *sensor, TIM_HandleTypeDef *htim) {
	s_htim = htim;
	sensor->echo_start_us = 0;
	sensor->pulse_width_us - 0;
	sensor->measurement_ready = false;
	HAL_TIM_Base_Start(s_htim);
}

/* Sends the 10 us trigger pulse using TIM2 for microsecond accuracy */
void HCSR04_Trigger(void){
	if (s_htim == NULL) return;

	HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_SET);
	__HAL_TIM_SET_COUNTER(s_htim, 0);
	while (__HAL_TIM_GET_COUNTER(s_htim) < 10U) {
		/* wait 10 microseconds */
	}
	HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_RESET);
}

/* Called inside HAL_GPIO_EXTI_Callback on both rising and falling edges */
void HCSR04_EXTI_Callback(hcsr04_t *sensor) {
	if (s_htim == NULL) return;

	if (HAL_GPIO_ReadPin(ECHO_GPIO_Port, ECHO_Pin) == GPIO_PIN_SET) {
		/* Rising edge: echo pulse started */
		__HAL_TIM_SET_COUNTER(s_htim, 0);
		sensor->echo_start_us = 0;
	} else {
		/* Falling edge: echo pulse ended */
		sensor->pulse_width_us = __HAL_TIM_GET_COUNTER(s_htim);
		sensor->measurement_ready = true;
	}
}

bool HCSR04_GetDistanceCm(hcsr04_t *sensor, float *out_cm) {
	if (!sensor->measurement_ready) {
		return false;
	}

	uint32_t us = sensor->pulse_width_us;
	sensor->measurement_ready = false;

	/* Sanity Check: HC-SR04 valid range is roughly 116 us (~2 cm) to 23200 us (~400 cm) */
	if (us < 100U || us > 25000U) {
		return false;
	}

	*out_cm = ((float)us * 0.01715f) / 2.54f; /* (us * 0.0343 cm/us) / 2 */
	return true;
}




