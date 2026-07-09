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
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
//pv_privatne_varijable
uint8_t ir_senzor_stanje = 1;
uint8_t vrata_otvorena = 0;
uint8_t sekunde_brojac = 0;
uint32_t vrijeme_zatvaranja = 0;
uint8_t blink_brojac = 0;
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
  MX_TIM6_Init();
  MX_TIM7_Init();
  MX_TIM10_Init();
  /* USER CODE BEGIN 2 */
  // 1. Odmah postavi PWM vrijednost za ZATVORENA vrata (tvoja vrijednost je 2280)
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 2280);
    vrata_otvorena = 0; // Zapamti da su zatvorena u startu

    // 2. Tek sada pokreni PWM signal na Timeru 3
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    __HAL_TIM_CLEAR_FLAG(&htim10, TIM_FLAG_UPDATE);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    // A) IR SENZOR (PC0)
    if(GPIO_Pin == GPIO_PIN_0)
    {
        // Å tit od Å¡uma motora (1 sekunda)
        if(HAL_GetTick() - vrijeme_zatvaranja > 2000 && (vrata_otvorena == 0))
        {
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 946); // Otvori vrata
            vrata_otvorena = 1;

            sekunde_brojac = 0;
            HAL_TIM_Base_Start_IT(&htim6); // Pokreni 10s auto-zatvaranje

            // POKRENI BLINKANJE LEDICE (Vrata se otvaraju)
            blink_brojac = 0;
            __HAL_TIM_CLEAR_FLAG(&htim10, TIM_FLAG_UPDATE);
            HAL_TIM_Base_Start_IT(&htim10);
        }
    }

    // B) TIPKALO (PC1)
    else if(GPIO_Pin == GPIO_PIN_1)
    {
        HAL_NVIC_DisableIRQ(EXTI1_IRQn); // Ugasi prekid radi debouncinga
        HAL_TIM_Base_Start_IT(&htim7);   // Pokreni debouncing tajmer
    }
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    // --- DEBOUNCING TIPKALA (TIM7 - 20 ms) ---
    if(htim->Instance == TIM7)
    {
        HAL_TIM_Base_Stop_IT(&htim7);

        if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_1) == GPIO_PIN_RESET)
        {
            if(vrata_otvorena == 0)
            {
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 946); // Otvori ruÄ?no
                vrata_otvorena = 1;
                sekunde_brojac = 0;
                HAL_TIM_Base_Start_IT(&htim6);
            }
            else
            {
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 2280); // Zatvori ruÄ?no
                vrata_otvorena = 0;
                vrijeme_zatvaranja = HAL_GetTick();
                HAL_TIM_Base_Stop_IT(&htim6);
                sekunde_brojac = 0;
            }

            // POKRENI BLINKANJE LEDICE (Tipkalo je pokrenulo motor)
            blink_brojac = 0;
            __HAL_TIM_CLEAR_FLAG(&htim10, TIM_FLAG_UPDATE);
            HAL_TIM_Base_Start_IT(&htim10);
        }
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_1);
        HAL_NVIC_EnableIRQ(EXTI1_IRQn);
    }

    // --- AUTOMATSKO ZATVARANJE (TIM6 - kuca svake 1 sekunde) ---
    if(htim->Instance == TIM6)
    {
        sekunde_brojac++;

        if(sekunde_brojac >= 10) // Ako je proÅ¡lo 10 sekundi
        {
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 2280); // Zatvori automatski
            vrata_otvorena = 0;
            vrijeme_zatvaranja = HAL_GetTick();

            HAL_TIM_Base_Stop_IT(&htim6);
            sekunde_brojac = 0;

            // POKRENI BLINKANJE LEDICE (Automatsko zatvaranje je pokrenulo motor)
            blink_brojac = 0;
            __HAL_TIM_CLEAR_FLAG(&htim10, TIM_FLAG_UPDATE);
            HAL_TIM_Base_Start_IT(&htim10);
        }
    }

    // --- BLINKANJE LEDICE (TIM10 - kuca svake 0.25 sekundi) ---
    if(htim->Instance == TIM10)
    {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5); // Promijeni stanje LEDice (Upali/Ugasi)
        blink_brojac++;                        // PoveÄ‡aj brojaÄ? promjena

        // 5 promjena po 0.25 sekundi = toÄ?no 1.5 sekundu rada (dok motor putuje)
        if(blink_brojac >= 5)
        {
            HAL_TIM_Base_Stop_IT(&htim10);                       // Zaustavi ovaj tajmer
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET); // Sigurno ugasi LEDicu na kraju
            blink_brojac = 0;                                    // Resetiraj brojaÄ? za iduÄ‡i put
        }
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
