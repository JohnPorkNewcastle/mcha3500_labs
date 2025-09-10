#include <stdio.h>
#include "cmsis_os2.h"
#include "pendulum.h"
#include "data_logging.h"

// Generic timer + state
static osTimerId_t s_timer;
static uint16_t    s_logCount = 0;

// Lab: create a function pointer and a wrapper that the timer calls
// (void inputs/outputs)                                  ⬇⬇
static void (*log_function)(void);                       // lab requirement
static void log_pointer(void *argument) {                // lab requirement
    (void)argument;
    (*log_function)();                                   // call selected logger
}

// ---- Week 5 pendulum logger (signature changed to void(void)) ----
static void log_pendulum(void) {                         // lab requirement
    // keep your original Week 5 behaviour (200 Hz, 2.0 s total = 400 samples)
    const float t = 0.005f * (float)s_logCount;          // 200 Hz === 5 ms
    const float v = pendulum_read_voltage();
    printf("%.6f,%.6f\r\n", t, v);

    if (++s_logCount >= 400) {                           // unchanged duration
        logging_stop();
    }
}

// ---- Init/stop + start the specific logger ----
void logging_init(void) {
    // Modify osTimerNew to call log_pointer (not log_pendulum)
    s_timer = osTimerNew(log_pointer, osTimerPeriodic, NULL, NULL);  // lab requirement
}

void logging_stop(void) {
    osTimerStop(s_timer);
}

void pend_logging_start(void) {
    // Set the function pointer to the pendulum logger, reset count, start 200 Hz
    s_logCount   = 0;
    log_function = &log_pendulum;                        // lab requirement
    osTimerStart(s_timer, 5);                            // 5 ms period = 200 Hz
}
