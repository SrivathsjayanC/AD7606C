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
#include<string.h>
#include<stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi3;

TIM_HandleTypeDef htim6;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
AD7606C16_Handle_t ADC;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI3_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM6_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */
void Offset_check(void);
void Gain_check(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int16_t adc_data[8];
double volt[8];
uint8_t dada = 0;
char tx[32];
uint32_t count = 0;
uint32_t fs = 0;
uint32_t os = 0;
float temperature = 0.0f;
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI3_Init();
  MX_USART2_UART_Init();
  MX_TIM6_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start(&htim6);

  ADC.hspi = &hspi1;
  ADC.CS_Port = CS_ADC_GPIO_Port;
  ADC.CS_Pin = CS_ADC_Pin;
  ADC.RST_Port = RESET_ADC_GPIO_Port;
  ADC.RST_Pin = RESET_ADC_Pin;
  ADC.CONVST_Port = CONVST_ADC_GPIO_Port;
  ADC.CONVST_Pin = CONVST_ADC_Pin;
  ADC.BUSY_Port = BUSY_ADC_GPIO_Port;
  ADC.BUSY_Pin = BUSY_ADC_Pin;

  ADC.Init.ext_os_clk = AD7606C16_EXT_OS_CLK_DI;
  ADC.Init.op_mode = AD7606C16_MODE_NORMAL;
  ADC.Init.dout_mode = AD7606C16_DOUTX_1;
  ADC.Init.status_header = AD7606C16_STATUS_HEAD_DI;

  AD7606C16_Init(&ADC);

  AD7606C16_Set_Ch_Range(&ADC, AD7606C_CHANNEL_NO_1, AD7606C_RANGE_DIFF_20V);
  AD7606C16_Set_Ch_Range(&ADC, AD7606C_CHANNEL_NO_2, AD7606C_RANGE_SE_UP_12_5V);
  AD7606C16_Set_Ch_Range(&ADC, AD7606C_CHANNEL_NO_3, AD7606C_RANGE_SE_BP_6_25V);

  AD7606C16_Move_to_ADC_Read_Mode(&ADC);
  AD7606C16_Set_Ch_High_Bandwidth(&ADC, AD7606C_CHANNEL_NO_4, ENABLE);
  AD7606C16_Move_to_ADC_Read_Mode(&ADC);
  dada = AD7606C16_Get_Ch_High_Bandwidth(&ADC, AD7606C_CHANNEL_NO_4);
  AD7606C16_Set_Ch_High_Bandwidth(&ADC, AD7606C_CHANNEL_NO_4, DISABLE);
  dada = AD7606C16_Get_Ch_High_Bandwidth(&ADC, AD7606C_CHANNEL_NO_4);

//  AD7606C16_Get_Ch_High_Bandwidth(&ADC, AD7606C_CHANNEL_NO_1);
//  AD7606C16_Set_Oversampling_Ratio(&ADC, AD7606C_OS_256);
//  AD7606C16_ReadReg(&ADC, AD7606_REG_OVERSAMPLING, &dada);
//  AD7606C16_Set_Oversampling_Padding(&ADC, AD7606C_OS_PAD_15);
//  AD7606C16_ReadReg(&ADC, AD7606_REG_OVERSAMPLING, &dada);
//  AD7606C16_Set_Oversampling_Ratio(&ADC, AD7606C_OS_0);
//  AD7606C16_Set_Oversampling_Padding(&ADC, AD7606C_OS_PAD_0);
//  AD7606C16_Set_Ch_Gain_Calib(&ADC, AD7606C_CHANNEL_NO_1, 0x00);
//  AD7606C16_Set_Digital_Diag_En(&ADC, AD7606C_EN_CLK_FS_OS_COUNTER, ENABLE);
//  count = 0;
//  AD7606C16_Get_FS_CLK(&ADC, (uint8_t*)&fs);
//  AD7606C16_Get_OS_CLK(&ADC, (uint8_t*)&os);
//  sprintf(tx,"fs: %ld\r os: %ld\r\n",fs,os);
//  HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
//  delay_us(10);
//  AD7606C16_Get_FS_CLK(&ADC, (uint8_t*)&fs);
//  AD7606C16_Get_OS_CLK(&ADC, (uint8_t*)&os);
//  sprintf(tx,"fs: %ld\r os: %ld\r\n",fs,os);
//  HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
  AD7606C16_Move_to_ADC_Read_Mode(&ADC);

  AD7606C16_Set_Diag_Mux_Ctrl(&ADC, AD7606C_CHANNEL_NO_8, AD7606C_DIAG_MUX_TEMP);
  AD7606C16_Move_to_ADC_Read_Mode(&ADC);
  AD7606_Get_ADC_Value(&ADC, adc_data);
  temperature = AD7606C16_TEMP_CALC(adc_data[7] * AD7606C16_LSB_SE_BP_10V);
  sprintf(tx,"temp: %lf C\r\n",temperature);
  HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);

//  AD7606C16_Set_Diag_Mux_Ctrl(&ADC, AD7606C_CHANNEL_NO_8, AD7606C_DIAG_MUX_VDRIVE);
  AD7606C16_Set_Diag_Mux_Ctrl(&ADC, AD7606C_CHANNEL_NO_8, AD7606C_DIAG_MUX_AGND);
  AD7606C16_Move_to_ADC_Read_Mode(&ADC);
  AD7606_Get_ADC_Value(&ADC, adc_data);
  sprintf(tx,"VAldo: %lf V\r\n",adc_data[7] * AD7606C16_LSB_SE_BP_10V);
//  sprintf(tx,"VACC: %lf V\r\n",(AD7606C16_AVCC_CORRECTED((adc_data[7] * AD7606C16_LSB_SE_BP_10V))));
  HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
  AD7606C16_Move_to_ADC_Read_Mode(&ADC);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	  while(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13) == 1)
	  {
		  HAL_Delay(500);

//		  Gain_check();
//		  Offset_check();

		  AD7606_Get_ADC_Value(&ADC, adc_data);
		  for(int i=0;i<8;i++)
		  {
			  if(i==0)
			  {
			  volt[i] = adc_data[i] * AD7606C16_LSB_DIFF_BP_20V;
			  }
			  else if (i==1)
			  {
			  volt[i] = adc_data[i] * AD7606C16_LSB_SE_UP_12_5V;
			  }
			  else if (i==2)
			  {
			  volt[i] = adc_data[i] * AD7606C16_LSB_SE_BP_6_25V;
			  }
			  //sprintf(tx, "CH%d = %f\r\n", i + 1, volt[i]);
			  sprintf(tx,"CH%d = %lfV\r",i + 1,volt[i]);
			  //sprintf(tx,"CH%d = %ld\r",i + 1,adc_data[i]);
			  HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
		  }
		  sprintf(tx,"\r\n");
		  HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
		  count++;
	  }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN = 8;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV6;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_16BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief SPI3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI3_Init(void)
{

  /* USER CODE BEGIN SPI3_Init 0 */

  /* USER CODE END SPI3_Init 0 */

  /* USER CODE BEGIN SPI3_Init 1 */

  /* USER CODE END SPI3_Init 1 */
  /* SPI3 parameter configuration*/
  hspi3.Instance = SPI3;
  hspi3.Init.Mode = SPI_MODE_MASTER;
  hspi3.Init.Direction = SPI_DIRECTION_2LINES;
  hspi3.Init.DataSize = SPI_DATASIZE_16BIT;
  hspi3.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi3.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi3.Init.NSS = SPI_NSS_SOFT;
  hspi3.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
  hspi3.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi3.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi3.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi3.Init.CRCPolynomial = 7;
  hspi3.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi3.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI3_Init 2 */

  /* USER CODE END SPI3_Init 2 */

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

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 15;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 65535;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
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

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart2, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart2, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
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
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, CONVST_ADC_Pin|RESET_ADC_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(CS_ADC_GPIO_Port, CS_ADC_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : BTN_Pin BUSY_ADC_Pin */
  GPIO_InitStruct.Pin = BTN_Pin|BUSY_ADC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : CONVST_ADC_Pin RESET_ADC_Pin */
  GPIO_InitStruct.Pin = CONVST_ADC_Pin|RESET_ADC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : LPUART1_RX_Pin */
  GPIO_InitStruct.Pin = LPUART1_RX_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF12_LPUART1;
  HAL_GPIO_Init(LPUART1_RX_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : CS_ADC_Pin */
  GPIO_InitStruct.Pin = CS_ADC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(CS_ADC_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void Gain_check(void)
{
	if(count == 2)
	{
		AD7606C16_Set_Ch_Gain_Calib(&ADC, AD7606C_CHANNEL_NO_1, 0x1F);
		AD7606C16_Get_Ch_Gain_Calib(&ADC, AD7606C_CHANNEL_NO_1, &dada);
		sprintf(tx,"0x%x\r\n",dada);
		HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
	}
	else if(count == 4)
	{
		AD7606C16_Set_Ch_Gain_Calib(&ADC, AD7606C_CHANNEL_NO_1, 0x3F);
		AD7606C16_Get_Ch_Gain_Calib(&ADC, AD7606C_CHANNEL_NO_1, &dada);
		sprintf(tx,"0x%x\r\n",dada);
		HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
	}
	else if(count == 6)
	{
		if(AD7606C16_Set_Ch_Gain_Calib(&ADC, AD7606C_CHANNEL_NO_1, 0x50)!=  HAL_OK)
		{
			sprintf(tx,"Value over for Gain\r\n");
			HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
		}
		AD7606C16_Get_Ch_Gain_Calib(&ADC, AD7606C_CHANNEL_NO_1, &dada);
		sprintf(tx,"0x%x\r\n",dada);
		HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
	}
	else if(count == 10)
	{
		AD7606C16_Set_Ch_Gain_Calib(&ADC, AD7606C_CHANNEL_NO_1, 0x00);
		AD7606C16_Get_Ch_Gain_Calib(&ADC, AD7606C_CHANNEL_NO_1, &dada);
		sprintf(tx,"0x%x\r\n",dada);
		HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
	}
}
void Offset_check(void)
{
	if(count == 2)
	{

		AD7606C16_Set_Ch_Offset_Calib(&ADC, AD7606C_CHANNEL_NO_1, 0);
		AD7606C16_Get_Ch_Offset_Calib(&ADC, AD7606C_CHANNEL_NO_1, &dada);
		sprintf(tx,"0x%x\r\n",dada);
		HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
		AD7606C16_Move_to_ADC_Read_Mode(&ADC);
	}
	else if(count == 4)
	{
		AD7606C16_Set_Ch_Offset_Calib(&ADC, AD7606C_CHANNEL_NO_1, -50);
		AD7606C16_Get_Ch_Offset_Calib(&ADC, AD7606C_CHANNEL_NO_1, &dada);
		sprintf(tx,"0x%x\r\n",dada);
		HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
		AD7606C16_Move_to_ADC_Read_Mode(&ADC);
	}
	else if(count == 6)
	{
		AD7606C16_Set_Ch_Offset_Calib(&ADC, AD7606C_CHANNEL_NO_1, 50);
		AD7606C16_Get_Ch_Offset_Calib(&ADC, AD7606C_CHANNEL_NO_1, &dada);
		sprintf(tx,"0x%x\r\n",dada);
		HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
		AD7606C16_Move_to_ADC_Read_Mode(&ADC);
	}
	else if(count == 10)
	{
		AD7606C16_Set_Ch_Offset_Calib(&ADC, AD7606C_CHANNEL_NO_1, 0);
		AD7606C16_Get_Ch_Offset_Calib(&ADC, AD7606C_CHANNEL_NO_1, &dada);
		sprintf(tx,"0x%x\r\n",dada);
		HAL_UART_Transmit(&huart2,(uint8_t *)tx,strlen(tx),HAL_MAX_DELAY);
		AD7606C16_Move_to_ADC_Read_Mode(&ADC);
	}
}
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
