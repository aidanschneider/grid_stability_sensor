
#include "check.h"

// checks if HAL's are ok, flashes debug light if not
void check(HAL_StatusTypeDef status, uint8_t step) {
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
