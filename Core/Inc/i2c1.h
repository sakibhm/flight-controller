/*
 * i2c1.h
 *
 *  Created on: 12-Dec-2026
 *      Author: SAKIB HOSSSAIN MOLLA
 */

#ifndef INC_I2C1_H_
#define INC_I2C1_H_

#define IMU_ADDRESS (0x68 << 1)
#define READ 1U
#define WRITE 0U
#define whoami 0x75
#define PWR_MGMT_1 0x6BU
#define test_value 0x3FU
#define MPU_BLOCK 0x3BU

#define ACCEL_XOUT_H IMU_Buffer[0]
#define ACCEL_XOUT_L IMU_Buffer[1]
#define ACCEL_YOUT_H IMU_Buffer[2]
#define ACCEL_YOUT_L IMU_Buffer[3]
#define ACCEL_ZOUT_H IMU_Buffer[4]
#define ACCEL_ZOUT_L IMU_Buffer[5]

#define GYRO_XOUT_H IMU_Buffer[8]
#define GYRO_XOUT_L IMU_Buffer[9]
#define GYRO_YOUT_H IMU_Buffer[10]
#define GYRO_YOUT_L IMU_Buffer[11]
#define GYRO_ZOUT_H IMU_Buffer[12]
#define GYRO_ZOUT_L IMU_Buffer[13]


extern uint8_t IMU_Buffer[14];



int i2c1_read(uint8_t DEVICE_ADDRESS, uint8_t REGISTER_ADDRESS);

void i2c1_write(uint8_t DEV_ADDRESS, uint8_t REG_ADDRESS, uint8_t value);

int i2c1_read_IMU_sensor(uint8_t DEVICE_ADDRESS, uint8_t REGISTER_ADDRESS);

void MPU_Init(void);

#endif /* INC_I2C1_H_ */
