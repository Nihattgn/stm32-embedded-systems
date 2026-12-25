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
TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

/* USER CODE BEGIN PV */
#if (AKTIF_KISIM == 1)
/* 1. Kisim: Ogrenci numarasi rakamlari (231210088) ve gosterim degiskenleri */
const uint8_t ogrenci_no[] = {2, 3, 1, 2, 1, 0, 0, 8, 8};
#define OGRENCI_NO_BOYUT  (sizeof(ogrenci_no) / sizeof(ogrenci_no[0]))

volatile uint8_t digit_idx = 0;       /* Live Expressions: Aktif basamak */
volatile uint8_t current_timer = 0;   /* O basamakta su ana kadar gecen saniye */
volatile uint8_t is_running = 1;      /* Calisma / duraklatilma bayragi */

#elif (AKTIF_KISIM == 2)
/* 2. Kisim: 1 kHz PWM ve 5 saniye cooldown degiskenleri */
volatile uint8_t  duty_cycle = 40;     /* Live Expressions: Darbe periyot orani */
volatile uint16_t cooldown_ms = 0;     /* 5 saniye kilitleme sayaci (ms) */
volatile uint8_t  cooldown_active = 0; /* Cooldown aktif bayragi */

#elif (AKTIF_KISIM == 3)
/* 3. Kisim: 10s PWM + PA5 Aynalama + 13s Input Capture degiskenleri */
volatile uint8_t  duty_cycle = 10;     /* Live Expressions: Darbe periyot orani */
volatile uint32_t pulse_width_ms = 0;  /* Live Expressions: Iki kenar arasi gecen sure (ms) */
volatile uint32_t first_capture = 0;
volatile uint32_t second_capture = 0;
volatile uint8_t  capture_idx = 0;

#endif
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

#if (AKTIF_KISIM == 1)
static void MX_TIM1_Init(void);
#elif (AKTIF_KISIM == 2)
static void MX_TIM3_Init(void);
#elif (AKTIF_KISIM == 3)
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
#endif

/* USER CODE BEGIN PFP */
#if (AKTIF_KISIM == 1)
void Display_Binary(uint8_t val);
void All_LEDs_Off(void);
#endif
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#if (AKTIF_KISIM == 1)
void Display_Binary(uint8_t val)
{
  HAL_GPIO_WritePin(LED1_PORT, LED1_PIN, (val & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED2_PORT, LED2_PIN, (val & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED3_PORT, LED3_PIN, (val & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED4_PORT, LED4_PIN, (val & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void All_LEDs_Off(void)
{
  HAL_GPIO_WritePin(LED1_PORT, LED1_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED2_PORT, LED2_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED3_PORT, LED3_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED4_PORT, LED4_PIN, GPIO_PIN_RESET);
}
#endif

/**
  * @brief  Timer Periyot Asimi (PeriodElapsed) Kesme Servis Rutini
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
#if (AKTIF_KISIM == 1)
  if (htim->Instance == TIM1)
  {
    if (!is_running) return;

    uint8_t hedef_sure = ogrenci_no[digit_idx];
    if (hedef_sure == 0) hedef_sure = 1;

    Display_Binary(ogrenci_no[digit_idx]);

    current_timer++;
    if (current_timer >= hedef_sure)
    {
      current_timer = 0;
      digit_idx++;
      if (digit_idx >= OGRENCI_NO_BOYUT) digit_idx = 0;
      Display_Binary(ogrenci_no[digit_idx]);
    }
  }
#elif (AKTIF_KISIM == 2)
  if (htim->Instance == TIM3)
  {
    /* Her 1 ms'de bir cooldown sayacini artir */
    if (cooldown_active)
    {
      cooldown_ms++;
      if (cooldown_ms >= 5000)
      {
        cooldown_active = 0;
        cooldown_ms = 0;
      }
    }
  }
#elif (AKTIF_KISIM == 3)
  if (htim->Instance == TIM3)
  {
    /* 10s periyot basladiginda PA5 (dahili LED) HIGH yapilir */
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);
  }
#endif
}

#if (AKTIF_KISIM == 3)
/**
  * @brief  PWM darbe bitiminde PA5 (dahili LED) LOW yapilarak sinyal aynalanir.
  */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM3)
  {
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
  }
}

/**
  * @brief  Timer B Input Capture: PA0 uzerindeki iki kenar arasi sureyi (ms) olcer.
  */
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2)
  {
    uint32_t current_val = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
    if (capture_idx == 0)
    {
      first_capture = current_val;
      capture_idx = 1;
    }
    else
    {
      second_capture = current_val;
      if (second_capture >= first_capture)
      {
        pulse_width_ms = second_capture - first_capture;
      }
      else
      {
        pulse_width_ms = (12999 + 1 - first_capture) + second_capture;
      }
      first_capture = second_capture;
    }
  }
}
#endif

/**
  * @brief  Mavi Kullanici Butonu (PC13) Harici Kesmesi
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin == B1_Pin)
  {
#if (AKTIF_KISIM == 1)
    if (is_running)
    {
      is_running = 0;
      All_LEDs_Off();
    }
    else
    {
      digit_idx = 0;
      current_timer = 0;
      is_running = 1;
      Display_Binary(ogrenci_no[0]);
    }
#elif (AKTIF_KISIM == 2)
    if (!cooldown_active)
    {
      if (duty_cycle >= 100) duty_cycle = 5;
      else duty_cycle += 5;

      __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, (uint32_t)duty_cycle * 10);
      cooldown_active = 1;
      cooldown_ms = 0;
    }
#elif (AKTIF_KISIM == 3)
    if (duty_cycle >= 100) duty_cycle = 5;
    else duty_cycle += 5;

    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, (uint32_t)duty_cycle * 100);
#endif
  }
}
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

#if (AKTIF_KISIM == 1)
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  Display_Binary(ogrenci_no[0]);
  HAL_TIM_Base_Start_IT(&htim1);
  /* USER CODE END 2 */

#elif (AKTIF_KISIM == 2)
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, (uint32_t)duty_cycle * 10);
  HAL_TIM_Base_Start_IT(&htim3);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  /* USER CODE END 2 */

#elif (AKTIF_KISIM == 3)
  MX_TIM3_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, (uint32_t)duty_cycle * 100);
  HAL_TIM_Base_Start_IT(&htim3);
  HAL_TIM_PWM_Start_IT(&htim3, TIM_CHANNEL_1);
  HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
  /* USER CODE END 2 */

#endif

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    __WFI();
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration (48 MHz)
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL12;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

#if (AKTIF_KISIM == 1)
static void MX_TIM1_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 47999;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 999;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
}
#endif

#if (AKTIF_KISIM == 3)
static void MX_TIM2_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_IC_InitTypeDef sConfigIC = {0};

  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 47999;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 12999;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_IC_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }

  sConfigIC.ICPolarity = TIM_ICPOLARITY_BOTHEDGE;
  sConfigIC.ICSelection = TIM_ICSELECTION_DIRECTTI;
  sConfigIC.ICPrescaler = TIM_ICPSC_DIV1;
  sConfigIC.ICFilter = 0;
  if (HAL_TIM_IC_ConfigChannel(&htim2, &sConfigIC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
}
#endif

#if (AKTIF_KISIM == 2 || AKTIF_KISIM == 3)
static void MX_TIM3_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  htim3.Instance = TIM3;
#if (AKTIF_KISIM == 2)
  htim3.Init.Prescaler = 47;
  htim3.Init.Period = 999;
#elif (AKTIF_KISIM == 3)
  htim3.Init.Prescaler = 47999;
  htim3.Init.Period = 9999;
#else
  htim3.Init.Prescaler = 47;
  htim3.Init.Period = 999;
#endif
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }

  sConfigOC.OCMode = TIM_OCMODE_PWM1;
#if (AKTIF_KISIM == 2)
  sConfigOC.Pulse = 400;
#elif (AKTIF_KISIM == 3)
  sConfigOC.Pulse = 1000;
#else
  sConfigOC.Pulse = 400;
#endif
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
}
#endif

static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  HAL_GPIO_WritePin(GPIOA, LED1_PIN | LED2_PIN | LED3_PIN | LD2_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, LED4_PIN, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = LED1_PIN | LED2_PIN | LED3_PIN | LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = LED4_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  HAL_NVIC_SetPriority(EXTI4_15_IRQn, 1, 0);
  HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
