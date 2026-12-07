#include "freq_calc.h"


/* private state */

static TIM_HandleTypeDef *s_htim;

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

/* helpers */

// checks if single-cycle period is within 45-65Hz window
static inline bool period_is_valid(uint32_t period_ticks)
{
    // TODO: compare against s_min_period_ticks / s_max_period_ticks
    return false;
}

// converts N cycles in M ticks into Hz (f = N * f_timer/window_ticks)
static float ticks_to_hz(uint32_t window_ticks, uint32_t n_cycles)
{
    // TODO: guard against window_ticks == 0, then do the division.
    // Tip: do the multiply in float or uint64_t -- N * 170e6 overflows uint32_t.
    return 0.0f;
}

// resets window after glitch or signal loss
static void reset_window(void)
{
    // TODO: clear s_cycle_count and s_have_first_edge
}

/* public functions */

