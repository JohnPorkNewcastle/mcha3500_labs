// data_logging.c
#include "data_logging.h"

#include <stdio.h>
#include "cmsis_os2.h"
#include "stm32f4xx_hal.h"

#include "pendulum.h"
#include "IMU.h"

/* ========= Generic timer + function pointer (per lab) ========= */
static osTimerId_t   _loggingTimerID;
static osTimerAttr_t _loggingTimerAttr = {
    .name = "logging_timer"
};

/* Function pointer the timer dispatches to (void -> void) */
static void (*log_function)(void);

/* Common state */
static volatile uint16_t s_logCount = 0;

/* Forward decls (internal only) */
static void log_pointer(void *argument);
static void log_pendulum(void);
static void log_imu(void);

/* ========================= Public API ========================= */

void logging_init(void)
{
    /* Timer calls the generic wrapper, not a specific task */
    _loggingTimerID = osTimerNew(log_pointer, osTimerPeriodic, NULL, &_loggingTimerAttr);
}

void logging_stop(void)
{
    if (_loggingTimerID) {
        osTimerStop(_loggingTimerID);
    }
}

/* Week 5: pendulum logger — 200 Hz for 2 s (400 samples) */
void pend_logging_start(void)
{
    s_logCount   = 0;
    log_function = &log_pendulum;      /* select logger */
    osTimerStart(_loggingTimerID, 5);  /* 5 ms period = 200 Hz */
}

/* Week 7: IMU logger — 200 Hz for 5 s (1000 samples)
   CSV: printf("%f,%f,%f,%f\n", time, accelAngle, gyroVelocity, voltage); */
void imu_logging_start(void)
{
    s_logCount   = 0;
    log_function = &log_imu;           /* select logger */
    osTimerStart(_loggingTimerID, 5);  /* 5 ms period = 200 Hz */
}

/* ======================== Internals =========================== */

static void log_pointer(void *argument)
{
    UNUSED(argument);
    if (log_function) {
        (*log_function)();
    }
}

/* Week 5 per-tick: print time, voltage */
static void log_pendulum(void)
{
    const float t = 0.005f * (float)s_logCount;    /* 5 ms steps */
    const float v = pendulum_read_voltage();       /* volts */

    printf("%f,%f\n", (double)t, (double)v);

    if (++s_logCount >= 400) {                     /* 2 s @ 200 Hz */
        osTimerStop(_loggingTimerID);
    }
}

/* Week 7 per-tick: print time, accelAngle, gyroVelocity, voltage */
static void log_imu(void)
{
    const float t = 0.005f * (float)s_logCount;    /* 5 ms steps */

    IMU_read();                                    /* refresh sensor */
    const double accelAngle   = get_acc_angle();   /* radians (θ = -atan2(Z,Y)) */
    const float  gyroVelocity = get_gyroX();       /* rad/s */
    const float  voltage      = pendulum_read_voltage(); /* volts */

    /* EXACT format/order required by lab */
    printf("%f,%f,%f,%f\n",
           (double)t,
           accelAngle,
           (double)gyroVelocity,
           (double)voltage);

    if (++s_logCount >= 1000) {                    /* 5 s @ 200 Hz */
        osTimerStop(_loggingTimerID);
    }
}
