#include "dummy_task.h"

#include <stdint.h>
#include <stdio.h>

#include "stm32f4xx_hal.h"
#include "cmsis_os2.h"
#include "uart.h"
#include "pendulum.h"
#include "motor.h"
#include "IMU.h"

static void dummy_task_update(void *arg);

static osThreadId_t _dummyTaskThreadID;
static osThreadAttr_t _dummyTaskThreadAttr =
{
    .name       = "dummy",
    .priority   = osPriorityBelowNormal,   
    .stack_size = 384                      
};

static uint8_t _is_running = 0;
static uint8_t _is_init    = 0;

void dummy_task_init(void)
{
    if (!_is_init)
    {
        _dummyTaskThreadID = osThreadNew(dummy_task_update, NULL, &_dummyTaskThreadAttr);
        _is_running = 1;
        _is_init    = 1;
    }
}

void dummy_task_start(void)
{
    if (!_is_running)
    {
        osThreadResume(_dummyTaskThreadID);
        _is_running = 1;
    }
}

void dummy_task_stop(void)
{
    if (_is_running)
    {
        osThreadSuspend(_dummyTaskThreadID);
        _is_running = 0;
    }
}

uint8_t dummy_task_is_running(void)
{
    return _is_running;
}

void dummy_task_deinit(void)
{
    _is_init    = 0;
    _is_running = 0;
}


void dummy_task_update(void *arg)
{
    (void)arg;

    while (1)
    {
        IMU_read();                      // refresh IMU struct

        float  ay  = get_accY();         // m/s^2
        float  az  = get_accZ();         // m/s^2
        float  wx  = get_gyroX();        // rad/s
        double th  = get_acc_angle();    // radians (θ = -atan2(Z, Y))

        
        double th_deg = th * (180.0 / 3.14159265358979323846);

        printf("IMU ay=%.3f m/s^2  az=%.3f m/s^2  wx=%.3f rad/s  th=%.2f deg\r\n",
               ay, az, wx, th_deg);

        osDelay(1000);                   // 1 Hz print
    }
}
