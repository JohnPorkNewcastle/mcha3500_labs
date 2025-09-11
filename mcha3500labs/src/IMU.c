#include "IMU.h"
#include "tm_stm32_mpu6050.h"
#include <math.h>

// Global IMU data struct from the driver
static TM_MPU6050_t IMU_datastruct;

void IMU_init(void) {
    // TODO: Initialise IMU with AD0 LOW, accel ±4g, gyro ±250 deg/s
    // Example:
    // TM_MPU6050_Init(&IMU_datastruct,
    //                 TM_MPU6050_Device_0,
    //                 TM_MPU6050_Accel_4G,
    //                 TM_MPU6050_Gyro_250s);
}

void IMU_read(void) {
    // TODO: Call driver read function to update IMU_datastruct
    // Example: TM_MPU6050_ReadAll(&IMU_datastruct);
}

float get_accY(void) {
    // TODO: Convert accel Y reading into m/s^2
    return 0.0f;
}

float get_accZ(void) {
    // TODO: Convert accel Z reading into m/s^2
    return 0.0f;
}

float get_gyroX(void) {
    // TODO: Convert gyro X reading into rad/s
    return 0.0f;
}

double get_acc_angle(void) {
    // TODO: Use atan2(Z, Y) to compute angle
    return 0.0;
}