// Core/Inc/freq_meter.h
#ifndef FREQ_CALC_H
#define FREQ_CALC_H

#include "main.h"
#include <stdbool.h>
#include <stdint.h>


/* 
tunable values 
*/

// cycles per reading, 1 reading/second
#define FREQ_AVG_CYCLES 60U
// periods outside of the min and max window are dropped 
#define FREQ_MIN_HZ 45.0f
#define FREQ_MAX_HZ 65.0f
// handles no edge, signal lost scenario
#define FREQ_TIMEOUT_MS 200U
// 12-bit DAC3 code, comparator threshold
// 2048 = 1.65V, bias
#define FREQ_DAC_THRESHOLD 2048U


/* 
public function definitions 
*/


// sets DAC threshold, starts COMP1, routes COMP1 to TIM2 CH1, starts frequency capture
void freq_meter_init(TIM_HandleTypeDef *htim, COMP_HandleTypeDef *hcomp, DAC_HandleTypeDef *hdac);

// latest avg frequency in Hz. Returns 0.0f if no reading yet
float freq_meter_get_hz(void);

// true one new avg reading (decides when to print/send) 
bool freq_meter_new_reading(void);

// false if no zero crossings have arrived within timeout window
bool freq_meter_signal_present(void);

// dropped edge counter debugging noisy front end
uint32_t freq_meter_get_glitch_count(void);



#endif
