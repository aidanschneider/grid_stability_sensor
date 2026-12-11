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
#define FREQ_AVG_CYCLES 6U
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
void freq_calc_init(TIM_HandleTypeDef *htim, COMP_HandleTypeDef *hcomp, DAC_HandleTypeDef *hdac);

// latest avg frequency in Hz. Returns 0.0f if no reading yet
float freq_calc_get_hz(void);

// true one new avg reading (decides when to print/send) 
bool freq_calc_new_reading(void);

// calculates current frequency at time of capture
void frequency_calc_capture(uint32_t now);

// connects frequency calculation to main
float freq_calc_get_hz(void); 

// 
bool freq_calc_new_reading(void);

//
int freq_calc_get_count(void);

//
bool freq_calc_is_present(void);


#endif
