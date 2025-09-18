#ifndef DATA_LOGGING_H
#define DATA_LOGGING_H

#ifdef __cplusplus
extern "C" {
#endif

/* ===== Lab 7 generic logging (single timer + function pointer) =====
   Create one periodic RTOS timer that calls an internal wrapper which
   dispatches to the currently-selected logger. */
void logging_init(void);     /* call once at startup (e.g., in main()) */
void logging_stop(void);     /* optional helper to stop the timer      */

/* ===== Public starters (what the lab expects to call) =====
   - Week 5: pendulum logger (kept for compatibility with logPot)
   - Week 7: IMU logger that prints:
       printf("%f,%f,%f,%f\n", time, accelAngle, gyroVelocity, voltage); */
void pend_logging_start(void);  /* 200 Hz (per your Lab 5 setup)          */
void imu_logging_start(void);   /* 5 s @ 200 Hz, four-field CSV for MATLAB */

#ifdef __cplusplus
}
#endif

#endif /* DATA_LOGGING_H */
