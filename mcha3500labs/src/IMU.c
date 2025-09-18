#include "IMU.h"
#include "tm_stm32_mpu6050.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
/* Global data struct provided by TM MPU6050 library */
static TM_MPU6050_t IMU_datastruct;

void IMU_init(void) {
    /* Initialise IMU on I2C3, AD0 LOW (address 0x68), accel ±4 g, gyro ±250 °/s */
    TM_MPU6050_Init(
        &IMU_datastruct,
        TM_MPU6050_Device_0,             /* AD0 LOW */
        TM_MPU6050_Accelerometer_4G,
        TM_MPU6050_Gyroscope_250s
    );
}

void IMU_read(void) {
    /* Refresh all sensor data into IMU_datastruct */
    TM_MPU6050_ReadAll(&IMU_datastruct);
}

float get_accY(void) {
    return (IMU_datastruct.Accelerometer_Y / 8192.0f) * 9.81f;  // m/s^2
}

float get_accZ(void) {
    return (IMU_datastruct.Accelerometer_Z / 8192.0f) * 9.81f;  // m/s^2
}

float get_gyroX(void) {
    float gx_dps = IMU_datastruct.Gyroscope_X / 131.0f;         // deg/s
    return gx_dps * (float)(M_PI / 180.0f);                     // rad/s
}

double get_acc_angle(void) {
    // Lab convention: θ = -atan2(Z, Y)
    float ay = get_accY();
    float az = get_accZ();
    return -atan2((double)az, (double)ay);
}


