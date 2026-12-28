/*
 * hcsr04.h
 *
 *  Created on: Dec 26, 2026
 *      Author: Shyam Kishan
 */

#ifndef INC_HCSR04_H_
#define INC_HCSR04_H_

#include "main.h"
#include <stdint.h>
#include <stdbool.h>

typedef struct {
	volatile uint32_t echo_start_us;
	volatile uint32_t pulse_width_us;
	volatile bool 	  measurement_ready;
} hcsr04_t;

void HCSR04_Init(hcsr04_t *sensor, TIM_HandleTypeDef *htim);

void HCSR04_Trigger(void);

void HCSR04_EXTI_Callback(hcsr04_t *sensor);

bool HCSR04_GetDistanceCm(hcsr04_t *sensor, float *out_cm);

#endif /* INC_HCSR04_H_ */
