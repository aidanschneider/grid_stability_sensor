#include "freq_calc.h"
#include "check.h"

/* private state */

static TIM_HandleTypeDef *s_htim2;
static COMP_HandleTypeDef *s_hcomp1;
static DAC_HandleTypeDef *s_hdac3;

// TIM2 tick rate (170MHz)
static uint32_t s_timer_hz;            
// min_period = s_timer_hz / FREQ_MAX_HZ
static uint32_t s_min_period_ticks;  
// max_period = s_timer_hz / FREQ_MIN_HZ
static uint32_t s_max_period_ticks;    

// timestamp of previous edge
static volatile uint32_t s_last_capture;
// timestamp of first edge in window
static volatile uint32_t s_window_start;    
// valid cycles so far in window
static volatile uint32_t s_cycle_count;      
// false until an edge is seen
static volatile bool     s_have_first_edge;  

// result: ticks spanned by N cycles
static volatile uint32_t s_window_ticks; 
// set by ISR, cleared by main
static volatile bool     s_new_reading;     
// HAL_GetTick() at last valid edge
static volatile uint32_t s_last_edge_ms;
static volatile uint32_t s_glitch_count;


// resets window after glitch or signal loss
static void reset_window(void) {
    // TODO: clear s_cycle_count and s_have_first_edge
    s_cycle_count = 0;

    s_have_first_edge = false;
}

/* public functions */


void freq_calc_init(TIM_HandleTypeDef *htim, COMP_HandleTypeDef *hcomp, DAC_HandleTypeDef *hdac) {
    /*
    freq_calc_init - Initializes calculation of AC voltage frequency. 

    htim: running 32-bit counter. Used here to timestamp zero crossings.
    hcomp: compares current input voltage at ZC pin to fixed DAC output voltage, with a hysterisis voltage of 30mV.
    hdac: a comparison voltage used to determine whether an input voltage is a true sine wave and determine zero crossing level.
    */

    s_htim2 = htim;
    s_hdac3 = hdac;
    s_hcomp1 = hcomp;
    
    check(HAL_DAC_SetValue(s_hdac3, DAC_CHANNEL_1, DAC_ALIGN_12B_R, FREQ_DAC_THRESHOLD), 1);
    check(HAL_DAC_Start(s_hdac3, DAC_CHANNEL_1), 2);
    check(HAL_COMP_Start(s_hcomp1), 3);
    check(HAL_TIMEx_TISelection(s_htim2, TIM_TIM2_TI1_COMP1, TIM_CHANNEL_1), 4);

    // getting frequency of clock (170MHz)
    s_timer_hz =  HAL_RCC_GetPCLK1Freq();
    

    s_min_period_ticks = s_timer_hz/FREQ_MAX_HZ;
    
    s_max_period_ticks = s_timer_hz/FREQ_MIN_HZ; 
    
    reset_window();

    check(HAL_TIM_IC_Start_IT(s_htim2, TIM_CHANNEL_1), 5);


}

// checks if single-cycle period is within 45-65Hz window
static inline bool period_is_valid(uint32_t period_ticks) {
    // TODO: compare against s_min_period_ticks / s_max_period_ticks
    
    return period_ticks >= s_min_period_ticks && period_ticks <= s_max_period_ticks;
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
    if (htim == s_htim2 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1) {
        uint32_t now = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
        frequency_calc_capture(now);
    }
}


void frequency_calc_capture(uint32_t now) {

    if (!s_have_first_edge) {
        s_have_first_edge = true;
        s_last_capture = now;
        s_window_start = now;
        return;
    }
    
    uint32_t capture_period = now - s_last_capture;

    s_last_capture = now;

    if (!period_is_valid(capture_period)) {
        s_glitch_count++;
        reset_window();
        return;
    }

    s_cycle_count++;

    s_last_edge_ms = HAL_GetTick();

    if (s_cycle_count >= FREQ_AVG_CYCLES) {
        s_window_ticks = now - s_window_start;
        s_new_reading = true;
        s_window_start = now;
        s_cycle_count = 0;
    }

}

// converts N cycles in M ticks into Hz (f = N * f_timer/window_ticks)
static float ticks_to_hz(uint32_t window_ticks, uint32_t n_cycles) {
    if (window_ticks == 0) return 0.0f;
    float curr_freq = (float)n_cycles * s_timer_hz / window_ticks;
    return curr_freq;
}

float freq_calc_get_hz(void) {
    return ticks_to_hz(s_window_ticks, FREQ_AVG_CYCLES);
}


bool freq_calc_new_reading (void) {
    if (s_new_reading) {
        s_new_reading = false;
        return true;
    }
    return false;
}

bool freq_calc_is_present(void) {
    return (HAL_GetTick() - s_last_edge_ms) < FREQ_TIMEOUT_MS;
}

int freq_calc_get_count(void) {
    return s_glitch_count;
}


