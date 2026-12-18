<<<<<<< HEAD
/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "i2c1.h"
#include "usart2.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct __attribute__((packed)){
	int16_t acc_x;
	int16_t acc_y;
	int16_t acc_z;

	int16_t gyr_x;
	int16_t gyr_y;
	int16_t gyr_z;
}IMUdata_t;




typedef struct __attribute__((packed)){

	float accG_x;
	float accG_y;
	float accG_z;


}Acceleration_acc_t;


typedef struct __attribute__((packed)){

	float gyrV_x ;
	float gyrV_y ;
	float gyrV_z ;

}Angular_velocity_gyr_t;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t IMU_Buffer[14];

const char *IMU_combined[6] ={
		"acc_x",
		"acc_y",
		"acc_z",

		"gyr_x",
		"gyr_y",
		"gyr_z",
};



const char *IMU_acc_accG[3] = {


		"accG_x",
		"accG_y",
		"accG_z",


};
const char *IMU_gyr_angV[3] ={

		"gyrV_X",
		"gyrV_y",
		"gyrV_z",

};


// sums of MPU readings
int32_t sum_of_acc_x = 0;
int32_t sum_of_acc_y = 0;
int32_t sum_of_acc_z = 0;


int32_t sum_of_gyr_x = 0;
int32_t sum_of_gyr_y = 0;
int32_t sum_of_gyr_z = 0;
//end

//biases of MPU readings
float bias_of_acc_x = 0;
float bias_of_acc_y = 0;
float bias_of_acc_z = 0;

float bias_of_gyr_x = 0;
float bias_of_gyr_y = 0;
float bias_of_gyr_z = 0;
//end


float angV_x = 0;
float angV_y = 0;
float angV_z = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM6_Init(void);
/* USER CODE BEGIN PFP */


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

	//located in main.c
	IMUdata_t imu;

	Acceleration_acc_t imu_acc;
	Angular_velocity_gyr_t  imu_gyr;



	int16_t *ptr_imu = (int16_t *)&imu;

	float *ptr_angV = (float *)&imu_gyr;
	float *ptr_accG = (float *)&imu_acc;

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_SYSCFG);
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);

  /* System interrupt init*/
  NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

  /* SysTick_IRQn interrupt configuration */
  NVIC_SetPriority(SysTick_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),15, 0));

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_I2C1_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  I2C1->CR1 |= (1U << 0); // Set PE (Peripheral Enable)
  //usart2_print("Machine On\r\n");

  if(i2c1_read(IMU_ADDRESS,whoami) == 0x70){
  		  GPIOB->BSRR = GPIO_BSRR_BS2;
  		  //usart2_print("Sensor Detected.....\r\n");
  		  MPU_Init();
  	  }else{
  		  GPIOB->BSRR = GPIO_BSRR_BR2;
  		  //usart2_print("Sensor Failed.....\r\n");
  	  }


  char msg[32];
  //temp start
  uint8_t reg_check;

  reg_check = i2c1_read(IMU_ADDRESS, 0x6B);
  snprintf(msg, sizeof(msg), "PWR_MGMT_1  = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x6C);
  snprintf(msg, sizeof(msg), "PWR_MGMT_2  = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x19);
  snprintf(msg, sizeof(msg), "SMPLRT_DIV  = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x1A);
  snprintf(msg, sizeof(msg), "CONFIG      = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x1B);
  snprintf(msg, sizeof(msg), "GYRO_CONFIG = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x1C);
  snprintf(msg, sizeof(msg), "ACCEL_CONFIG= 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x1D);
  snprintf(msg, sizeof(msg), "ACCEL_CONFIG2= 0x%02X\r\n", reg_check);
  usart2_print(msg);
  //temp end


  char IMU_readings_combined[256];

  char IMU_acc_readings[256];
  char IMU_gyro_readings[256];


  	  usart2_print("\n");
  	  usart2_print("\n");
  	  usart2_print("\n");

  	//usart2_print("\x1b[2J\x1b[H");

  	for(int i=0; i<500; i++){

  			  i2c1_read_IMU_sensor(IMU_ADDRESS, MPU_BLOCK);

  			  imu.acc_x = (int16_t) (((uint16_t)ACCEL_XOUT_H << 8) | ACCEL_XOUT_L);
  			  imu.acc_y = (int16_t) (((uint16_t)ACCEL_YOUT_H << 8) | ACCEL_YOUT_L);
  			  imu.acc_z = (int16_t) (((uint16_t)ACCEL_ZOUT_H << 8) | ACCEL_ZOUT_L);

  			  imu.gyr_x = (int16_t) (((uint16_t)GYRO_XOUT_H << 8) | GYRO_XOUT_L);
  			  imu.gyr_y = (int16_t) (((uint16_t)GYRO_YOUT_H << 8) | GYRO_YOUT_L);
  			  imu.gyr_z = (int16_t) (((uint16_t)GYRO_ZOUT_H << 8) | GYRO_ZOUT_L);

  			  	  	//gyro bias steps

  			  sum_of_acc_x += imu.acc_x;
  			  sum_of_acc_y += imu.acc_y;
  			  sum_of_acc_z += imu.acc_z;


  			  sum_of_gyr_x += imu.gyr_x;
  			  sum_of_gyr_y += imu.gyr_y;
  			  sum_of_gyr_z += imu.gyr_z;


  			  	  LL_mDelay(50);
  		  }


  	bias_of_acc_x = (float)sum_of_acc_x/500.0f;
  	bias_of_acc_y = (float)sum_of_acc_y/500.0f;
  	bias_of_acc_z = ((float)sum_of_acc_z/500.0f) - 8192.0f;


  	bias_of_gyr_x = (float)sum_of_gyr_x/500.0f;
  	bias_of_gyr_y = (float)sum_of_gyr_y/500.0f;
  	bias_of_gyr_z = (float)sum_of_gyr_z/500.0f;


  while (1)
  {

	  i2c1_read_IMU_sensor(IMU_ADDRESS, MPU_BLOCK);

	    	  			  imu.acc_x = (int16_t) (((uint16_t)ACCEL_XOUT_H << 8) | ACCEL_XOUT_L);
	    	  			  imu.acc_y = (int16_t) (((uint16_t)ACCEL_YOUT_H << 8) | ACCEL_YOUT_L);
	    	  			  imu.acc_z = (int16_t) (((uint16_t)ACCEL_ZOUT_H << 8) | ACCEL_ZOUT_L);

	    	  			  imu.gyr_x = (int16_t) (((uint16_t)GYRO_XOUT_H << 8) | GYRO_XOUT_L);
	    	  			  imu.gyr_y = (int16_t) (((uint16_t)GYRO_YOUT_H << 8) | GYRO_YOUT_L);
	    	  			  imu.gyr_z = (int16_t) (((uint16_t)GYRO_ZOUT_H << 8) | GYRO_ZOUT_L);



	    	  			  //bias_correctness process
	    	  			  imu.acc_x = imu.acc_x - bias_of_acc_x;
	    	  			  imu.acc_y = imu.acc_y - bias_of_acc_y;
	    	  			  imu.acc_z = imu.acc_z - bias_of_acc_z;


	    	  			  imu.gyr_x = imu.gyr_x - bias_of_gyr_x;
	    	  			  imu.gyr_y = imu.gyr_y - bias_of_gyr_y;
	    	  			  imu.gyr_z = imu.gyr_z - bias_of_gyr_z;
	    	  			  //end


	    	  			  //processed data
	    	  			  imu_acc.accG_x = (float)imu.acc_x/8192.0f;
	    	  			  imu_acc.accG_y = (float)imu.acc_y/8192.0f;
	    	  			  imu_acc.accG_z = (float)imu.acc_z/8192.0f;


	    	  			  imu_gyr.gyrV_x = (float)imu.gyr_x/65.5f;
	    	  			  imu_gyr.gyrV_y = (float)imu.gyr_y/65.5f;
	    	  			  imu_gyr.gyrV_z = (float)imu.gyr_z/65.5f;
	    	  			  //end


	    	  			usart2_print("\x1b[H");
	    	  			usart2_print("\x1b[2J\x1b[H");

	    	  			for(int i=0; i<3; i++){
	    	  			  	  			  	  snprintf(IMU_acc_readings, sizeof(IMU_acc_readings), "%-8s = %7.3f g\r\n", IMU_acc_accG[i], ptr_accG[i] );
	    	  			  	  			  	  usart2_print(IMU_acc_readings);


	    	  			  	  			  	  			    }

	    	  			for(int i=0; i<3; i++){
	    	  			  	  			    snprintf(IMU_gyro_readings, sizeof(IMU_gyro_readings), "%-8s = %7.2f deg/s\r\n", IMU_gyr_angV[i], ptr_angV[i] );
	    	  			  	  			    usart2_print(IMU_gyro_readings);
	    	  			  	  			    	  			 }


	    	  			  	  			LL_mDelay(50);


    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  LL_FLASH_SetLatency(LL_FLASH_LATENCY_0);
  while(LL_FLASH_GetLatency()!= LL_FLASH_LATENCY_0)
  {
  }
  LL_PWR_SetRegulVoltageScaling(LL_PWR_REGU_VOLTAGE_SCALE3);
  LL_PWR_DisableOverDriveMode();
  LL_RCC_HSI_SetCalibTrimming(16);
  LL_RCC_HSI_Enable();

   /* Wait till HSI is ready */
  while(LL_RCC_HSI_IsReady() != 1)
  {

  }
  LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);
  LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_1);
  LL_RCC_SetAPB2Prescaler(LL_RCC_APB2_DIV_1);
  LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_HSI);

   /* Wait till System clock is ready */
  while(LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_HSI)
  {

  }
  LL_Init1msTick(16000000);
  LL_SetSystemCoreClock(16000000);
  LL_RCC_SetTIMPrescaler(LL_RCC_TIM_PRESCALER_TWICE);
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  LL_I2C_InitTypeDef I2C_InitStruct = {0};

  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};

  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOB);
  /**I2C1 GPIO Configuration
  PB6   ------> I2C1_SCL
  PB7   ------> I2C1_SDA
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_6|LL_GPIO_PIN_7;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_OPENDRAIN;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_4;
  LL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* Peripheral clock enable */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_I2C1);

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */

  /** I2C Initialization
  */
  LL_I2C_DisableOwnAddress2(I2C1);
  LL_I2C_DisableGeneralCall(I2C1);
  LL_I2C_EnableClockStretching(I2C1);
  I2C_InitStruct.PeripheralMode = LL_I2C_MODE_I2C;
  I2C_InitStruct.ClockSpeed = 100000;
  I2C_InitStruct.DutyCycle = LL_I2C_DUTYCYCLE_2;
  I2C_InitStruct.OwnAddress1 = 0;
  I2C_InitStruct.TypeAcknowledge = LL_I2C_ACK;
  I2C_InitStruct.OwnAddrSize = LL_I2C_OWNADDRESS1_7BIT;
  LL_I2C_Init(I2C1, &I2C_InitStruct);
  LL_I2C_SetOwnAddress2(I2C1, 0);
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  LL_TIM_InitTypeDef TIM_InitStruct = {0};

  /* Peripheral clock enable */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM6);

  /* TIM6 interrupt Init */
  NVIC_SetPriority(TIM6_DAC_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),0, 0));
  NVIC_EnableIRQ(TIM6_DAC_IRQn);

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  TIM_InitStruct.Prescaler = 0;
  TIM_InitStruct.CounterMode = LL_TIM_COUNTERMODE_UP;
  TIM_InitStruct.Autoreload = 65535;
  LL_TIM_Init(TIM6, &TIM_InitStruct);
  LL_TIM_DisableARRPreload(TIM6);
  LL_TIM_SetTriggerOutput(TIM6, LL_TIM_TRGO_RESET);
  LL_TIM_DisableMasterSlaveMode(TIM6);
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  LL_USART_InitTypeDef USART_InitStruct = {0};

  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Peripheral clock enable */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART2);

  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
  /**USART2 GPIO Configuration
  PA2   ------> USART2_TX
  PA3   ------> USART2_RX
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_2|LL_GPIO_PIN_3;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_7;
  LL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  USART_InitStruct.BaudRate = 115200;
  USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
  USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
  USART_InitStruct.Parity = LL_USART_PARITY_NONE;
  USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
  USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
  USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
  LL_USART_Init(USART2, &USART_InitStruct);
  LL_USART_ConfigAsyncMode(USART2);
  LL_USART_Enable(USART2);
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOB);

  /**/
  LL_GPIO_ResetOutputPin(GPIOB, LL_GPIO_PIN_2);

  /**/
  GPIO_InitStruct.Pin = LL_GPIO_PIN_2;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_OUTPUT;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  LL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
=======
/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "i2c1.h"
#include "usart2.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct __attribute__((packed)){
	int16_t acc_x;
	int16_t acc_y;
	int16_t acc_z;

	int16_t gyr_x;
	int16_t gyr_y;
	int16_t gyr_z;
}IMUdata_t;




typedef struct __attribute__((packed)){

	float accG_x;
	float accG_y;
	float accG_z;


}Acceleration_acc_t;


typedef struct __attribute__((packed)){

	float gyrV_x ;
	float gyrV_y ;
	float gyrV_z ;

}Angular_velocity_gyr_t;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t IMU_Buffer[14];

const char *IMU_combined[6] ={
		"acc_x",
		"acc_y",
		"acc_z",

		"gyr_x",
		"gyr_y",
		"gyr_z",
};



const char *IMU_acc_accG[3] = {


		"accG_x",
		"accG_y",
		"accG_z",


};
const char *IMU_gyr_angV[3] ={

		"gyrV_X",
		"gyrV_y",
		"gyrV_z",

};


// sums of MPU readings
int32_t sum_of_acc_x = 0;
int32_t sum_of_acc_y = 0;
int32_t sum_of_acc_z = 0;


int32_t sum_of_gyr_x = 0;
int32_t sum_of_gyr_y = 0;
int32_t sum_of_gyr_z = 0;
//end

//biases of MPU readings
float bias_of_acc_x = 0;
float bias_of_acc_y = 0;
float bias_of_acc_z = 0;

float bias_of_gyr_x = 0;
float bias_of_gyr_y = 0;
float bias_of_gyr_z = 0;
//end


float angV_x = 0;
float angV_y = 0;
float angV_z = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM6_Init(void);
/* USER CODE BEGIN PFP */


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

	//located in main.c
	IMUdata_t imu;

	Acceleration_acc_t imu_acc;
	Angular_velocity_gyr_t  imu_gyr;



	int16_t *ptr_imu = (int16_t *)&imu;

	float *ptr_angV = (float *)&imu_gyr;
	float *ptr_accG = (float *)&imu_acc;

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_SYSCFG);
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);

  /* System interrupt init*/
  NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

  /* SysTick_IRQn interrupt configuration */
  NVIC_SetPriority(SysTick_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),15, 0));

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_I2C1_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  I2C1->CR1 |= (1U << 0); // Set PE (Peripheral Enable)
  //usart2_print("Machine On\r\n");

  if(i2c1_read(IMU_ADDRESS,whoami) == 0x70){
  		  //GPIOB->BSRR = GPIO_BSRR_BS2;
  		  //usart2_print("Sensor Detected.....\r\n");
  		  MPU_Init();
  	  }else{
  		  //GPIOB->BSRR = GPIO_BSRR_BR2;
  		  //usart2_print("Sensor Failed.....\r\n");
  	  }

  TIM6->PSC = 15999;
  TIM6->ARR = 999;
  TIM6->CNT = 0;

  TIM6->EGR |= TIM_EGR_UG;
  TIM6->SR &= ~TIM_SR_UIF;

  TIM6->DIER |= TIM_DIER_UIE;

  //timer6 starts here
  TIM6->CR1 |= TIM_CR1_CEN;


  char msg[32];
  //temp start
  uint8_t reg_check;

  reg_check = i2c1_read(IMU_ADDRESS, 0x6B);
  snprintf(msg, sizeof(msg), "PWR_MGMT_1  = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x6C);
  snprintf(msg, sizeof(msg), "PWR_MGMT_2  = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x19);
  snprintf(msg, sizeof(msg), "SMPLRT_DIV  = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x1A);
  snprintf(msg, sizeof(msg), "CONFIG      = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x1B);
  snprintf(msg, sizeof(msg), "GYRO_CONFIG = 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x1C);
  snprintf(msg, sizeof(msg), "ACCEL_CONFIG= 0x%02X\r\n", reg_check);
  usart2_print(msg);

  reg_check = i2c1_read(IMU_ADDRESS, 0x1D);
  snprintf(msg, sizeof(msg), "ACCEL_CONFIG2= 0x%02X\r\n", reg_check);
  usart2_print(msg);
  //temp end




  //i2c1_write(IMU_ADDRESS, PWR_MGMT_1, 1);

//  i2c1_write(IMU_ADDRESS, 0x6B, (0U << 6));   // Try setting SLEEP bit (0x40)
//  uint8_t check = (uint8_t)i2c1_read(IMU_ADDRESS, 0x6B);

//  char msg[32];
//  char log[32];

  //char IMU_readings_raw[128];
  char IMU_readings_combined[256];

  char IMU_acc_readings[256];
  char IMU_gyro_readings[256];

//  snprintf(msg, sizeof(msg), "PWR_MGMT_1 = 0x%02X\r\n", check);
//  	  //usart2_print(msg);
//
//  	  uint8_t az_high = (uint8_t)i2c1_read(IMU_ADDRESS, test_value);
//  	  snprintf(log, sizeof(log), "ACCEL_Z_H = (%d)\r\n", az_high);
//  	  usart2_print(log);
  	  usart2_print("\n");
  	  usart2_print("\n");
  	  usart2_print("\n");

  	//usart2_print("\x1b[2J\x1b[H");

  	for(int i=0; i<500; i++){

  			  i2c1_read_IMU_sensor(IMU_ADDRESS, MPU_BLOCK);

  			  imu.acc_x = (int16_t) (((uint16_t)ACCEL_XOUT_H << 8) | ACCEL_XOUT_L);
  			  imu.acc_y = (int16_t) (((uint16_t)ACCEL_YOUT_H << 8) | ACCEL_YOUT_L);
  			  imu.acc_z = (int16_t) (((uint16_t)ACCEL_ZOUT_H << 8) | ACCEL_ZOUT_L);

  			  imu.gyr_x = (int16_t) (((uint16_t)GYRO_XOUT_H << 8) | GYRO_XOUT_L);
  			  imu.gyr_y = (int16_t) (((uint16_t)GYRO_YOUT_H << 8) | GYRO_YOUT_L);
  			  imu.gyr_z = (int16_t) (((uint16_t)GYRO_ZOUT_H << 8) | GYRO_ZOUT_L);

  			  	  	//gyro bias steps

  			  sum_of_acc_x += imu.acc_x;
  			  sum_of_acc_y += imu.acc_y;
  			  sum_of_acc_z += imu.acc_z;


  			  sum_of_gyr_x += imu.gyr_x;
  			  sum_of_gyr_y += imu.gyr_y;
  			  sum_of_gyr_z += imu.gyr_z;


  			  	  LL_mDelay(50);
  		  }


  	bias_of_acc_x = (float)sum_of_acc_x/500.0f;
  	bias_of_acc_y = (float)sum_of_acc_y/500.0f;
  	bias_of_acc_z = ((float)sum_of_acc_z/500.0f) - 8192.0f;


  	bias_of_gyr_x = (float)sum_of_gyr_x/500.0f;
  	bias_of_gyr_y = (float)sum_of_gyr_y/500.0f;
  	bias_of_gyr_z = (float)sum_of_gyr_z/500.0f;

//  	for(int i=0; i<100; i++){
//
//  	  			  i2c1_read_IMU_sensor(IMU_ADDRESS, MPU_BLOCK);
//
//  	  			  imu.acc_x = (int16_t) (((uint16_t)ACCEL_XOUT_H << 8) | ACCEL_XOUT_L);
//  	  			  imu.acc_y = (int16_t) (((uint16_t)ACCEL_YOUT_H << 8) | ACCEL_YOUT_L);
//  	  			  imu.acc_z = (int16_t) (((uint16_t)ACCEL_ZOUT_H << 8) | ACCEL_ZOUT_L);
//
//  	  			  imu.gyr_x = (int16_t) (((uint16_t)GYRO_XOUT_H << 8) | GYRO_XOUT_L);
//  	  			  imu.gyr_y = (int16_t) (((uint16_t)GYRO_YOUT_H << 8) | GYRO_YOUT_L);
//  	  			  imu.gyr_z = (int16_t) (((uint16_t)GYRO_ZOUT_H << 8) | GYRO_ZOUT_L);
//
//
//
//  	  			  //bias_correctness process
//  	  			  imu.acc_x = imu.acc_x - bias_of_acc_x;
//  	  			  imu.acc_y = imu.acc_y - bias_of_acc_y;
//  	  			  imu.acc_z = imu.acc_z - bias_of_acc_z;
//
//
//  	  			  imu.gyr_x = imu.gyr_x - bias_of_gyr_x;
//  	  			  imu.gyr_y = imu.gyr_y - bias_of_gyr_y;
//  	  			  imu.gyr_z = imu.gyr_z - bias_of_gyr_z;
//  	  			  //end
//
//
//  	  			  //processed data
//  	  			  imu_acc.accG_x = (float)imu.acc_x/8192.0f;
//  	  			  imu_acc.accG_y = (float)imu.acc_y/8192.0f;
//  	  			  imu_acc.accG_z = (float)imu.acc_z/8192.0f;
//
//
//  	  			  imu_gyr.gyrV_x = (float)imu.gyr_x/65.5f;
//  	  			  imu_gyr.gyrV_y = (float)imu.gyr_y/65.5f;
//  	  			  imu_gyr.gyrV_z = (float)imu.gyr_z/65.5f;
//  	  			  //end
//
//
//
//
//
//
//  	  			  	  	//gyro bias calculation end
//
////  	  			  	  for(int i=0; i<3; i++){
////  	  			  	  		  snprintf(IMU_readings_combined, sizeof(IMU_readings_combined), "%-8s = %6d\x1b[K\r\n", IMU_combined[i], ptr_imu[i] );
////  	  			  	  		  usart2_print(IMU_readings_combined);
////  	  			  	  	  }
//
//
//  	  			usart2_print("\x1b[H");
//  	  			for(int i=0; i<3; i++){
//  	  			  	  			    snprintf(IMU_acc_readings, sizeof(IMU_acc_readings), "%-8s = %7.3f g\r\n", IMU_acc_accG[i], ptr_accG[i] );
//  	  			  	  			    usart2_print(IMU_acc_readings);
//
//
//  	  			  	  			    }
//
//  	  			for(int i=0; i<3; i++){
//  	  			    	  			snprintf(IMU_gyro_readings, sizeof(IMU_gyro_readings), "%-8s = %7.2f deg/s\r\n", IMU_gyr_angV[i], ptr_angV[i] );
//  	  			    	  			usart2_print(IMU_gyro_readings);
//  	  			    	  			 }
//
//
//
//
//
//
//  	  			LL_mDelay(50);
//  	  		  }

  while (1)
  {

	  i2c1_read_IMU_sensor(IMU_ADDRESS, MPU_BLOCK);

	    	  			  imu.acc_x = (int16_t) (((uint16_t)ACCEL_XOUT_H << 8) | ACCEL_XOUT_L);
	    	  			  imu.acc_y = (int16_t) (((uint16_t)ACCEL_YOUT_H << 8) | ACCEL_YOUT_L);
	    	  			  imu.acc_z = (int16_t) (((uint16_t)ACCEL_ZOUT_H << 8) | ACCEL_ZOUT_L);

	    	  			  imu.gyr_x = (int16_t) (((uint16_t)GYRO_XOUT_H << 8) | GYRO_XOUT_L);
	    	  			  imu.gyr_y = (int16_t) (((uint16_t)GYRO_YOUT_H << 8) | GYRO_YOUT_L);
	    	  			  imu.gyr_z = (int16_t) (((uint16_t)GYRO_ZOUT_H << 8) | GYRO_ZOUT_L);



	    	  			  //bias_correctness process
	    	  			  imu.acc_x = imu.acc_x - bias_of_acc_x;
	    	  			  imu.acc_y = imu.acc_y - bias_of_acc_y;
	    	  			  imu.acc_z = imu.acc_z - bias_of_acc_z;


	    	  			  imu.gyr_x = imu.gyr_x - bias_of_gyr_x;
	    	  			  imu.gyr_y = imu.gyr_y - bias_of_gyr_y;
	    	  			  imu.gyr_z = imu.gyr_z - bias_of_gyr_z;
	    	  			  //end


	    	  			  //processed data
	    	  			  imu_acc.accG_x = (float)imu.acc_x/8192.0f;
	    	  			  imu_acc.accG_y = (float)imu.acc_y/8192.0f;
	    	  			  imu_acc.accG_z = (float)imu.acc_z/8192.0f;


	    	  			  imu_gyr.gyrV_x = (float)imu.gyr_x/65.5f;
	    	  			  imu_gyr.gyrV_y = (float)imu.gyr_y/65.5f;
	    	  			  imu_gyr.gyrV_z = (float)imu.gyr_z/65.5f;
	    	  			  //end


	    	  			usart2_print("\x1b[H");
	    	  			usart2_print("\x1b[2J\x1b[H");

	    	  			for(int i=0; i<3; i++){
	    	  			  	  			  	  snprintf(IMU_acc_readings, sizeof(IMU_acc_readings), "%-8s = %7.3f g\r\n", IMU_acc_accG[i], ptr_accG[i] );
	    	  			  	  			  	  usart2_print(IMU_acc_readings);


	    	  			  	  			  	  			    }

	    	  			for(int i=0; i<3; i++){
	    	  			  	  			    snprintf(IMU_gyro_readings, sizeof(IMU_gyro_readings), "%-8s = %7.2f deg/s\r\n", IMU_gyr_angV[i], ptr_angV[i] );
	    	  			  	  			    usart2_print(IMU_gyro_readings);
	    	  			  	  			    	  			 }


	    	  			  	  			LL_mDelay(50);


    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  LL_FLASH_SetLatency(LL_FLASH_LATENCY_0);
  while(LL_FLASH_GetLatency()!= LL_FLASH_LATENCY_0)
  {
  }
  LL_PWR_SetRegulVoltageScaling(LL_PWR_REGU_VOLTAGE_SCALE3);
  LL_PWR_DisableOverDriveMode();
  LL_RCC_HSI_SetCalibTrimming(16);
  LL_RCC_HSI_Enable();

   /* Wait till HSI is ready */
  while(LL_RCC_HSI_IsReady() != 1)
  {

  }
  LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);
  LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_1);
  LL_RCC_SetAPB2Prescaler(LL_RCC_APB2_DIV_1);
  LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_HSI);

   /* Wait till System clock is ready */
  while(LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_HSI)
  {

  }
  LL_Init1msTick(16000000);
  LL_SetSystemCoreClock(16000000);
  LL_RCC_SetTIMPrescaler(LL_RCC_TIM_PRESCALER_TWICE);
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  LL_I2C_InitTypeDef I2C_InitStruct = {0};

  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};

  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOB);
  /**I2C1 GPIO Configuration
  PB6   ------> I2C1_SCL
  PB7   ------> I2C1_SDA
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_6|LL_GPIO_PIN_7;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_OPENDRAIN;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_4;
  LL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* Peripheral clock enable */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_I2C1);

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */

  /** I2C Initialization
  */
  LL_I2C_DisableOwnAddress2(I2C1);
  LL_I2C_DisableGeneralCall(I2C1);
  LL_I2C_EnableClockStretching(I2C1);
  I2C_InitStruct.PeripheralMode = LL_I2C_MODE_I2C;
  I2C_InitStruct.ClockSpeed = 100000;
  I2C_InitStruct.DutyCycle = LL_I2C_DUTYCYCLE_2;
  I2C_InitStruct.OwnAddress1 = 0;
  I2C_InitStruct.TypeAcknowledge = LL_I2C_ACK;
  I2C_InitStruct.OwnAddrSize = LL_I2C_OWNADDRESS1_7BIT;
  LL_I2C_Init(I2C1, &I2C_InitStruct);
  LL_I2C_SetOwnAddress2(I2C1, 0);
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  LL_TIM_InitTypeDef TIM_InitStruct = {0};

  /* Peripheral clock enable */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM6);

  /* TIM6 interrupt Init */
  NVIC_SetPriority(TIM6_DAC_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),0, 0));
  NVIC_EnableIRQ(TIM6_DAC_IRQn);

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  TIM_InitStruct.Prescaler = 0;
  TIM_InitStruct.CounterMode = LL_TIM_COUNTERMODE_UP;
  TIM_InitStruct.Autoreload = 65535;
  LL_TIM_Init(TIM6, &TIM_InitStruct);
  LL_TIM_DisableARRPreload(TIM6);
  LL_TIM_SetTriggerOutput(TIM6, LL_TIM_TRGO_RESET);
  LL_TIM_DisableMasterSlaveMode(TIM6);
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  LL_USART_InitTypeDef USART_InitStruct = {0};

  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Peripheral clock enable */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART2);

  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
  /**USART2 GPIO Configuration
  PA2   ------> USART2_TX
  PA3   ------> USART2_RX
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_2|LL_GPIO_PIN_3;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_7;
  LL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  USART_InitStruct.BaudRate = 115200;
  USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
  USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
  USART_InitStruct.Parity = LL_USART_PARITY_NONE;
  USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
  USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
  USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
  LL_USART_Init(USART2, &USART_InitStruct);
  LL_USART_ConfigAsyncMode(USART2);
  LL_USART_Enable(USART2);
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOB);

  /**/
  LL_GPIO_ResetOutputPin(GPIOB, LL_GPIO_PIN_2);

  /**/
  GPIO_InitStruct.Pin = LL_GPIO_PIN_2;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_OUTPUT;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  LL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
>>>>>>> 460b58c5cad860b2dc2c2c5d0630be1b9ee8718a
