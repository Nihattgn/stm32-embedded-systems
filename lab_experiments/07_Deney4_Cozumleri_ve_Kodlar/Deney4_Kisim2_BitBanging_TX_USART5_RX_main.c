/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : ELE362 / BIL326L Deney 4 - Kisim 2
  *                   Yazilimsal Bit-Banging UART (Verici) ve Donanimsal
  *                   USART5 (Alici) ile Haberlesme ve Ikilik LED Gosterimi.
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim3;
UART_HandleTypeDef huart5;

/* USER CODE BEGIN PV */
/* Ogrenci No: 231210088 */
const uint8_t ogrencino[] = {2, 3, 1, 2, 1, 0, 0, 8, 8};
volatile uint8_t gonderilenindeks = 0;
volatile uint8_t gelenveri = 0;

/* Yazilimsal UART cercevesi: 1 Baslangic + 8 Veri + 1 Cift Eslik + 1 Bitis = 11 bit */
volatile uint8_t cerceve[11];
volatile uint8_t bitindeks = 0;
volatile uint8_t gonderimdurum = 0; /* 0: bosta (idle), 1: gonderiliyor */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM3_Init(void);
static void MX_USART5_UART_Init(void);

/* USER CODE BEGIN PFP */
void ikilikgoster(uint8_t deger);
void kanalyaz(uint8_t seviye);
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
/* 4 bitlik ikilik degeri LED'lerde gosterir: PA8=Bit0, PA9=Bit1, PA10=Bit2, PB10=Bit3 */
void ikilikgoster(uint8_t deger)
{
  if ((deger & 1) != 0)
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
  }
  else
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
  }

  if ((deger & 2) != 0)
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_SET);
  }
  else
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_RESET);
  }

  if ((deger & 4) != 0)
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_SET);
  }
  else
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_RESET);
  }

  if ((deger & 8) != 0)
  {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET);
  }
  else
  {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_RESET);
  }
}

/* Yazilimsal UART TX pinine lojik seviye yazar (PC10 ve alternatif PA0) */
void kanalyaz(uint8_t seviye)
{
  GPIO_PinState durum = (seviye != 0) ? GPIO_PIN_SET : GPIO_PIN_RESET;
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, durum);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, durum);
}

/* Zamanlayici kesmeleri */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* TIM1: Her 2 saniyede bir yeni rakamin gonderimini baslatir */
  if (htim->Instance == TIM1)
  {
    if (gonderimdurum == 0)
    {
      uint8_t veri = ogrencino[gonderilenindeks];

      /* Cerceve hazirlama (LSB once) */
      cerceve[0] = 0; /* Baslangic biti (Start bit = 0) */
      uint8_t eslik = 0;
      for (uint8_t i = 0; i < 8; i++)
      {
        uint8_t b = (veri >> i) & 1;
        cerceve[1 + i] = b;
        eslik ^= b;
      }
      cerceve[9] = eslik; /* Cift eslik biti (Even parity) */
      cerceve[10] = 1;    /* Bitis biti (Stop bit = 1) */

      /* Baslangic bitini hemen hatta verip 1 ms zamanlayiciyi baslatir */
      kanalyaz(cerceve[0]);
      bitindeks = 1;
      gonderimdurum = 1;

      __HAL_TIM_SET_COUNTER(&htim3, 0);
      HAL_TIM_Base_Start_IT(&htim3);

      gonderilenindeks++;
      if (gonderilenindeks >= sizeof(ogrencino))
      {
        gonderilenindeks = 0;
      }
    }
  }
  /* TIM3: 1000 Baud icin her 1 ms'de bir siradaki biti hatta yazar */
  else if (htim->Instance == TIM3)
  {
    if (gonderimdurum == 1)
    {
      if (bitindeks < 11)
      {
        kanalyaz(cerceve[bitindeks]);
        bitindeks++;
      }
      else
      {
        /* Tum cerceve tamamlandi, hat bosta (HIGH) durumuna alinir */
        gonderimdurum = 0;
        bitindeks = 0;
        kanalyaz(1);
        HAL_TIM_Base_Stop_IT(&htim3);
      }
    }
    else
    {
      kanalyaz(1);
      HAL_TIM_Base_Stop_IT(&htim3);
    }
  }
}

/* USART5 alici kesmesi: Donanimsal olarak cerceveyi dogrulayip okur */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART5)
  {
    ikilikgoster(gelenveri);
    HAL_UART_Receive_IT(&huart5, (uint8_t*)&gelenveri, 1);
  }
}

/* UART hata kesmesi */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART5)
  {
    __HAL_UART_CLEAR_IT(huart, UART_CLEAR_PEF | UART_CLEAR_FEF | UART_CLEAR_NEF | UART_CLEAR_OREF);
    HAL_UART_Receive_IT(&huart5, (uint8_t*)&gelenveri, 1);
  }
}
/* USER CODE END 0 */

int main(void)
{
  /* MCU Configuration */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_TIM3_Init();
  MX_USART5_UART_Init();

  /* USER CODE BEGIN 2 */
  /* Hat baslangicta bosta (HIGH) tutulur */
  kanalyaz(1);
  ikilikgoster(0);

  HAL_UART_Receive_IT(&huart5, (uint8_t*)&gelenveri, 1);
  HAL_TIM_Base_Start_IT(&htim1);
  /* USER CODE END 2 */

  /* Infinite loop */
  while (1)
  {
  }
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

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

/* 2.0 saniye periyotlu zamanlayici (TIM1) */
static void MX_TIM1_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* 48 MHz / 48000 = 1000 Hz, Period = 1999 -> 2000 ms (2.0 saniye) */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 47999;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 1999;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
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

/* 1 ms periyotlu bit zamanlayicisi (TIM3) - 1000 Baud icin */
static void MX_TIM3_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* 48 MHz / 48 = 1 MHz (1 us), Period = 999 -> 1000 us (1.0 ms) */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 47;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_USART5_UART_Init(void)
{
  huart5.Instance = USART5;
  huart5.Init.BaudRate = 1000;
  huart5.Init.WordLength = UART_WORDLENGTH_9B;
  huart5.Init.StopBits = UART_STOPBITS_1;
  huart5.Init.Parity = UART_PARITY_EVEN;
  huart5.Init.Mode = UART_MODE_RX;
  huart5.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart5.Init.OverSampling = UART_OVERSAMPLING_16;
  huart5.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart5.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart5) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  /* Set initial output levels */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_RESET);

  /* Software UART TX hattini bosta (HIGH) baslatir */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);

  /* Configure GPIO pins : PA8 PA9 PA10 */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* Configure GPIO pin : PB10 */
  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* Configure Software UART TX pins : PC10 and PA0 */
  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
