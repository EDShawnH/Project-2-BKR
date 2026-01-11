#ifndef IMU_H
#define IMU_H

#include "main.h"
#include "math.h"

extern float roll, pitch, yaw;

void IMU_Process(uint8_t IMU_Buf[]);
void IMU_Set_zero(UART_HandleTypeDef* huart, uint8_t stage);
#endif 
