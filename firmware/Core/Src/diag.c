

#include "diag.h"
#include "usbd_cdc_if.h"
#include <stdio.h>

// static variables

static TIM_HandleTypeDef *s_htim2;
static ADC_HandleTypeDef *s_hadc1;
static COMP_HandleTypeDef *s_hcomp1;
static DAC_HandleTypeDef *s_hdac3;


static void check(HAL_StatusTypeDef status, uint8_t step) {
    if (status == HAL_OK) {
        return;
    }

    while (1) {
        for (uint8_t i = 0; i < step; i++) {
            HAL_GPIO_WritePin(LED_DEBUG_GPIO_Port, LED_DEBUG_Pin, GPIO_PIN_SET);
            HAL_Delay(150);
            HAL_GPIO_WritePin(LED_DEBUG_GPIO_Port, LED_DEBUG_Pin, GPIO_PIN_RESET);
            HAL_Delay(250);
        }
        HAL_Delay(1500);  
    }
}


void diag_init(TIM_HandleTypeDef *htim, COMP_HandleTypeDef *hcomp, DAC_HandleTypeDef *hdac, ADC_HandleTypeDef *hadc) {
    s_htim2 = htim;
    s_hadc1 = hadc;
    s_hdac3 = hdac;
    s_hcomp1 = hcomp;
    
    check(HAL_DAC_SetValue(s_hdac3, DAC_CHANNEL_1, DAC_ALIGN_12B_R, 2048), 1);
    check(HAL_DAC_Start(s_hdac3, DAC_CHANNEL_1), 2);
    check(HAL_COMP_Start(s_hcomp1), 3);
    check(HAL_TIMEx_TISelection(s_htim2, TIM_TIM2_TI1_COMP1, TIM_CHANNEL_1), 4);
    check(HAL_TIM_IC_Start_IT(s_htim2, TIM_CHANNEL_1), 5);
    check(HAL_ADCEx_Calibration_Start(s_hadc1, ADC_SINGLE_ENDED), 6);


}



void diag_run(void) {
    HAL_ADC_Start(s_hadc1);
    HAL_ADC_PollForConversion(s_hadc1, 10);

    uint32_t raw = HAL_ADC_GetValue(s_hadc1);

    uint32_t convert_raw = raw * 3300/4095;

    static char buffer[64]; 

    int len_print = snprintf(buffer, sizeof(buffer), "ADC: %lu mV\r\n", (unsigned long)convert_raw);

    HAL_Delay(100);
    
    CDC_Transmit_FS((uint8_t*)buffer, len_print);



}