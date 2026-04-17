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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define GREEN_LED_PIN   GPIO_PIN_12
#define ORANGE_LED_PIN  GPIO_PIN_13
#define RED_LED_PIN     GPIO_PIN_14
#define BLUE_LED_PIN    GPIO_PIN_15
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
extern UART_HandleTypeDef huart3;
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
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* USER CODE BEGIN WHILE */
  while (1)
  {
    uint8_t rcvBuf[1];        // Буфер для зберігання одного байта, отриманого з ПК
    HAL_StatusTypeDef result; // Змінна для перевірки статусу операції UART

    /* Режим опитування (polling): очікуємо 1 байт даних з USART3.
     * Таймаут встановлено 10 мс, щоб цикл залишався швидкодіючим.
     */
    result = HAL_UART_Receive(&huart3, rcvBuf, 1, 10);

    /* Якщо дані успішно отримані протягом часу очікування */
    if (result == HAL_OK)
    {
      /* Визначаємо, яка клавіша була натиснута в терміналі PuTTY */
      switch (rcvBuf[0])
      {
        case '1':
          HAL_GPIO_TogglePin(GPIOD, GREEN_LED_PIN); // Перемикаємо стан зеленого світлодіода
          /* Зчитуємо поточний стан піна та відправляємо повідомлення на ПК */
          if(HAL_GPIO_ReadPin(GPIOD, GREEN_LED_PIN) == GPIO_PIN_SET)
            HAL_UART_Transmit(&huart3, (uint8_t *)" - Green ON\r\n", 13, 100);
          else
            HAL_UART_Transmit(&huart3, (uint8_t *)" - Green OFF\r\n", 14, 100);
          break;

        case '2':
          HAL_GPIO_TogglePin(GPIOD, ORANGE_LED_PIN); // Перемикаємо стан помаранчевого світлодіода
          if(HAL_GPIO_ReadPin(GPIOD, ORANGE_LED_PIN) == GPIO_PIN_SET)
            HAL_UART_Transmit(&huart3, (uint8_t *)" - Orange ON\r\n", 14, 100);
          else
            HAL_UART_Transmit(&huart3, (uint8_t *)" - Orange OFF\r\n", 15, 100);
          break;

        case '3':
          HAL_GPIO_TogglePin(GPIOD, RED_LED_PIN); // Перемикаємо стан червоного світлодіода
          if(HAL_GPIO_ReadPin(GPIOD, RED_LED_PIN) == GPIO_PIN_SET)
            HAL_UART_Transmit(&huart3, (uint8_t *)" - Red ON\r\n", 11, 100);
          else
            HAL_UART_Transmit(&huart3, (uint8_t *)" - Red OFF\r\n", 12, 100);
          break;

        case '4':
          HAL_GPIO_TogglePin(GPIOD, BLUE_LED_PIN); // Перемикаємо стан синього світлодіода
          if(HAL_GPIO_ReadPin(GPIOD, BLUE_LED_PIN) == GPIO_PIN_SET)
            HAL_UART_Transmit(&huart3, (uint8_t *)" - Blue ON\r\n", 12, 100);
          else
            HAL_UART_Transmit(&huart3, (uint8_t *)" - Blue OFF\r\n", 13, 100);
          break;

        case '5':
          /* Вмикаємо ВСІ світлодіоди одночасно */
          HAL_GPIO_WritePin(GPIOD, GREEN_LED_PIN | ORANGE_LED_PIN | RED_LED_PIN | BLUE_LED_PIN, GPIO_PIN_SET);
          HAL_UART_Transmit(&huart3, (uint8_t *)" - All LEDs ON\r\n", 16, 100);
          break;

        case '6':
          /* Вимикаємо ВСІ світлодіоди одночасно */
          HAL_GPIO_WritePin(GPIOD, GREEN_LED_PIN | ORANGE_LED_PIN | RED_LED_PIN | BLUE_LED_PIN, GPIO_PIN_RESET);
          HAL_UART_Transmit(&huart3, (uint8_t *)" - All LEDs OFF\r\n", 17, 100);
          break;

        default:
          /* Обробка будь-яких інших клавіш, які не мають призначеної дії */
          HAL_UART_Transmit(&huart3, (uint8_t *)" - UnexpCmd\r\n", 13, 100);
          break;
      }
    }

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
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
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
