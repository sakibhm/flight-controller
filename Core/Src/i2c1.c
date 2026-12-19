/*
 * i2c1.c
 *
 *  Created on: 12-Dec-2026
 *      Author: SAKIB HOSSSAIN MOLLA
 */
#include "stm32f4xx.h"
#include <stdint.h>
#include "i2c1.h"
#include "main.h"



int i2c1_read(uint8_t DEVICE_ADDRESS, uint8_t REGISTER_ADDRESS){

	uint8_t data;

	while(I2C1->SR2 & (1U << 1)); //wait for BUSY to clear

	I2C1->CR1 |= (1U << 8); //generate START
	while(!(I2C1->SR1 & (1U << 0))); //wait for SB

	I2C1->DR = DEVICE_ADDRESS | WRITE;

	while(!(I2C1->SR1 & (1U << 1)));//wait for ADDR
	(void)I2C1->SR1;
	(void)I2C1->SR2;

	I2C1->DR = REGISTER_ADDRESS;

	while(!(I2C1->SR1 & (1U << 2)));    // Wait for BTF (Byte Transfer Finished)

	I2C1->CR1 |= (1U << 8); //generate repeated START
	while(!(I2C1->SR1 & (1U << 0))); //wait for SB

	I2C1->DR = DEVICE_ADDRESS | READ;
	while(!(I2C1->SR1 & (1U << 1)));//wait for ADDR

	I2C1->CR1 &= ~(1U << 10); //disable ACK
	(void)I2C1->SR1;
	(void)I2C1->SR2; //clear SR2
	I2C1->CR1 |= (1U << 9); //generate STOP

	while(!(I2C1->SR1 & (1U << 6))); //wait for Rxne

	data = (uint8_t)I2C1->DR;

	// Re-enable ACK for future multi-byte transfers
	I2C1->CR1 |= (1U << 10);

	return data;
}

void i2c1_write(uint8_t DEVICE_ADDRESS, uint8_t REGISTER_ADDRESS, uint8_t value){

	while(I2C1->SR2 & (1U << 1)); //wait for BUSY to clear

		I2C1->CR1 |= (1U << 8); //generate START
		while(!(I2C1->SR1 & (1U << 0))); //wait for SB

		I2C1->DR = DEVICE_ADDRESS | WRITE;
		while(!(I2C1->SR1 & (1U << 1)));//wait for ADDR
		(void)I2C1->SR1;
		(void)I2C1->SR2;

		I2C1->DR = REGISTER_ADDRESS;
		while(!(I2C1->SR1 & (1U << 7))); //wait for Txe

		I2C1->DR = value;
		while(!(I2C1->SR1 & (1U << 2)));    // Wait for BTF (Byte Transfer Finished)

		I2C1->CR1 |= (1U << 9);              //  Generate STOP

}


uint8_t IMU_Buffer[14];
int i2c1_read_IMU_sensor(uint8_t DEVICE_ADDRESS, uint8_t REGISTER_ADDRESS){


	    while(I2C1->SR2 & (1U << 1)); //wait for BUSY to clear



	    //generate START & wait for SB
		I2C1->CR1 |= (1U << 8);
		while(!(I2C1->SR1 & (1U << 0)));



		//device address & command
		I2C1->DR = DEVICE_ADDRESS | WRITE;

		//wait for ADDR & clear SR1, SR2
		while(!(I2C1->SR1 & (1U << 1)));
		(void)I2C1->SR1;
		(void)I2C1->SR2;



		//send reg address & wait for BTF
		I2C1->DR = REGISTER_ADDRESS;
		while(!(I2C1->SR1 & (1U << 2)));


		//generate repeated START & wait for SB
		I2C1->CR1 |= (1U << 8);
		while(!(I2C1->SR1 & (1U << 0)));



		//device address & command | wait for ADDR
		I2C1->DR = DEVICE_ADDRESS | READ;
		while(!(I2C1->SR1 & (1U << 1)));
		(void)I2C1->SR1;
        (void)I2C1->SR2;



		for(int i=0; i<13; i++){

			//wait for Rxne
			while(!(I2C1->SR1 & (1U << 6)));
			IMU_Buffer[i] = (uint8_t)I2C1->DR;
		}

		//disable ACK | request STOP
		I2C1->CR1 &= ~(1U << 10);
		I2C1->CR1 |= (1U << 9);


		//wait for Rxne
		while(!(I2C1->SR1 & (1U << 6)));
		IMU_Buffer[13] = (uint8_t)I2C1->DR;

		while (I2C1->CR1 & (1U << 9));   // Wait until STOP finishes on the bus
		// Re-enable ACK
		I2C1->CR1 |= (1U << 10);


	return 0;
}

void MPU_Init(void){
	// 1. Wake up sensor, select X-gyro PLL clock
	    i2c1_write(IMU_ADDRESS, 0x6B, 0x01);

	    LL_mDelay(100);

	    // 2. Enable all accelerometer and gyro axes
	    i2c1_write(IMU_ADDRESS, 0x6C, 0x00);

	    // 3. Sample rate: 1 kHz
	    i2c1_write(IMU_ADDRESS, 0x19, 0x00);

	    // 4. Gyroscope DLPF: 41 Hz
	    i2c1_write(IMU_ADDRESS, 0x1A, 0x03);

	    // 5. Gyroscope range: +/-500 degrees/sec
	    i2c1_write(IMU_ADDRESS, 0x1B, 0x08);

	    // 6. Accelerometer range: +/-4g
	    i2c1_write(IMU_ADDRESS, 0x1C, 0x08);

	    // 7. Accelerometer DLPF: approximately 41 Hz
	    i2c1_write(IMU_ADDRESS, 0x1D, 0x03);

	    LL_mDelay(50);
}



