#include "string.h"
#include "IMU.h"
#include "stdio.h"

float roll, pitch, yaw;

void IMU_Process(uint8_t IMU_Buf[])
{
	
	if (IMU_Buf[0] == 0x55 && IMU_Buf[1] == 0x53)
	{
		uint8_t checksum = 0;
		for (uint8_t i = 0; i < 10; i++) checksum += IMU_Buf[i];
		
		if (checksum == IMU_Buf[10])
		{
			int16_t raw_roll  = (int16_t)(IMU_Buf[3] << 8 | IMU_Buf[2]);
			int16_t raw_pitch = (int16_t)(IMU_Buf[5] << 8 | IMU_Buf[4]);
			int16_t raw_yaw   = (int16_t)(IMU_Buf[7] << 8 | IMU_Buf[6]);
			
			roll  = raw_roll  * 180.0f / 32768.0f;
			pitch = raw_pitch * 180.0f / 32768.0f;
			yaw   = raw_yaw   * 180.0f / 32768.0f;
		}
	}
}

void IMU_Set_zero(UART_HandleTypeDef* huart, uint8_t stage)
{
	if (stage == 1)
	{
		uint8_t unlock_cmd[] 		= {0xFF, 0xAA, 0x69, 0x88, 0xB5};
		HAL_UART_Transmit(huart, unlock_cmd, 5, 100);
	}
	else if (stage == 2)
	{
		uint8_t calibrate_cmd[] = {0xFF, 0xAA, 0x01, 0x04, 0x00};
		HAL_UART_Transmit(huart, calibrate_cmd, 5, 100);
	}
	else if (stage == 3)
	{
		uint8_t save_cmd[] 			= {0xFF, 0xAA, 0x00, 0x00, 0x00};
		HAL_UART_Transmit(huart, save_cmd, 5, 100);
	}
}
