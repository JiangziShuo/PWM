/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "gpio.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/**
  * @brief PWM通道3占空比数值
  * @note 用于存储PWM通道3的占空比参数
  *       取值范围通常为0 - 定时器自动重装载值(ARR)
  *       实际占空比 = duty_num3 / (ARR + 1)
  *       例如：ARR=999时，duty_num3=500表示50%占空比
  * @attention 此变量会在PWM配置函数中用作脉冲值(CCR)
  */
uint16_t duty_num3 = 10;

/**
  * @brief PWM通道4占空比数值  
  * @note 用于存储PWM通道4的占空比参数
  *       取值范围通常为0 - 定时器自动重装载值(ARR)
  *       实际占空比 = duty_num4 / (ARR + 1)
  *       例如：ARR=999时，duty_num4=250表示25%占空比
  * @attention 此变量会在PWM配置函数中用作脉冲值(CCR)
  */
uint16_t duty_num4 = 10;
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

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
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
  MX_TIM3_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
/**
  * @brief 启动TIM3的PWM通道1输出
  * @param &htim3 TIM3定时器句柄的地址
  * @param TIM_CHANNEL_1 定时器通道1
  * @note 此函数启动后，对应的GPIO引脚将输出PWM波形
  *       需要提前配置好定时器时基和PWM参数：
  *       - 预分频器(PSC)
  *       - 自动重装载值(ARR) 
  *       - 脉冲值(CCR) - 决定占空比
  *       对应引脚：TIM3_CH1 → PB4（需配置为复用推挽输出）
  */
HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);

/**
  * @brief 启动TIM4的PWM通道1输出
  * @param &htim4 TIM4定时器句柄的地址  
  * @param TIM_CHANNEL_1 定时器通道1
  * @note 此函数启动后，对应的GPIO引脚将输出PWM波形
  *       需要提前配置好定时器时基和PWM参数
  *       对应引脚：TIM4_CH1 → PB6（需配置为复用推挽输出）
  */
HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
 while (1)
{
    /* USER CODE END WHILE */
    
    // 延时50ms，控制PWM更新速率
    HAL_Delay(50);
    
    // 更新PWM通道3的占空比数值：每次增加10
    duty_num3 = duty_num3 + 10;
    // 更新PWM通道4的占空比数值：每次增加10  
    duty_num4 = duty_num4 + 10;
    
    // 检查PWM通道3占空比是否超过上限（500）
    if(duty_num3 > 500)
    {
        // 重置为0，实现呼吸灯效果或周期性变化
        duty_num3 = 0;
    }
    // 设置TIM3通道1的PWM占空比（更新CCR寄存器）
    __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_1, duty_num3);
    
    // 检查PWM通道4占空比是否超过上限（500）
    if(duty_num4 > 500)
    {
        // 重置为0，实现呼吸灯效果或周期性变化
        duty_num4 = 0;
    }
    // 设置TIM4通道1的PWM占空比（更新CCR寄存器）
    __HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_1, duty_num4);
    
    /* USER CODE BEGIN 3 */
}
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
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

#ifdef  USE_FULL_ASSERT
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
