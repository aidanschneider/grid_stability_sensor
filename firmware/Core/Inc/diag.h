// Core/Inc/diag.h
#ifndef DIAG_H
#define DIAG_H

#include "main.h"

void diag_init(TIM_HandleTypeDef *htim, COMP_HandleTypeDef *hcomp, DAC_HandleTypeDef *hdac, ADC_HandleTypeDef *hadc);

void diag_run(void);



#endif