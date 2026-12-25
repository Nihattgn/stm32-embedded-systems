/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : ELE 362 / BIL 326 - Donem Projesi - Proje 3
  *                   6x6 LED Matrisi ile Bayrak Gosterimi (TIM3 + TIM7)
  * @author         : Mohammed Nihad Mahmood Mahmood (No: 231210088)
  * @target         : STM32F091RCT6 (Nucleo-F091RC)
  ******************************************************************************
  * @aciklama
  * 1. Sekil 1 Polaritesi ve 12 GPIO Baglantisi (Harici Entegre YOK):
  *    - Sutunlar (C0..C5): LED Anot (+), Aktif HIGH (330 ohm direncli).
  *    - Satirlar (R0..R5): LED Katot (-), Aktif LOW (0V).
  *    - Proje 1 & Proje 2 ile SIFIR CAKISMALI CN10 Morpho Atamasi (A0..A5 & D2..D12 bos/dokunulmaz):
  *        * C0..C5 (Anot +): PC9 (CN10-1), PB8 (CN10-3/D15), PB9 (CN10-5/D14), PC8 (CN10-2), PC6 (CN10-4), PC5 (CN10-6)
  *        * R0..R5 (Katot -): PB11 (CN10-18), PB2 (CN10-22), PB1 (CN10-24), PB15 (CN10-26), PB14 (CN10-28), PB13 (CN10-30)
  * 2. Donanim Zamanlayicilari (Bloklamasiz Kesme Mimarisi):
  *    - TIM3 (2.0 ms): Her kesmede bir sonraki satiri yakar (6 * 2 ms = 12 ms / 83.3 Hz).
  *    - TIM7 (200 ms): PC13 mavi buton EXTI13 icin donanimsal ark korumasi (debounce).
  * 3. PC13 Mavi Buton ile Bayrak Degisimi:
  *    - Turkiye -> Japonya -> Arjantin -> Ingiltere -> Danimarka -> Turkiye ...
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
#define SATIRSAYISI        6U
#define SUTUNSAYISI        6U
#define TOPLAMBAYRAK       5U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim7;

/* USER CODE BEGIN PV */
/* Debugger Live Expressions degiskenleri */
volatile uint8_t aktifbayrak = 0U; /* 0..4 arasi secili bayrak indeksi */
volatile uint8_t aktifsatir  = 0U; /* 0..5 arasi TIM3 tarama satiri  */
volatile uint8_t butonkilit  = 0U; /* TIM7 200 ms ark koruma kilidi */

/* Satirlar (R0..R5) - Katot (Aktif LOW): Tamami CN10 dis sag kenar (GPIOB) */
static GPIO_TypeDef* const ROW_PORTS[SATIRSAYISI] = {
  GPIOB, GPIOB, GPIOB, GPIOB, GPIOB, GPIOB
};
static const uint16_t ROW_PINS[SATIRSAYISI] = {
  GPIO_PIN_11, GPIO_PIN_2, GPIO_PIN_1, GPIO_PIN_15, GPIO_PIN_14, GPIO_PIN_13
};

/* Sutunlar (C0..C5) - Anot (Aktif HIGH, 330 ohm direncli): CN10 en ust 3x2 blok */
static GPIO_TypeDef* const COL_PORTS[SUTUNSAYISI] = {
  GPIOC, GPIOB, GPIOB, GPIOC, GPIOC, GPIOC
};
static const uint16_t COL_PINS[SUTUNSAYISI] = {
  GPIO_PIN_9, GPIO_PIN_8, GPIO_PIN_9, GPIO_PIN_8, GPIO_PIN_6, GPIO_PIN_5
};

/* 5 Zorunlu Bayragin 6x6 Bitmap Desenleri (Bit 0=C0 .. Bit 5=C5, Standart Hex) */
static const uint8_t BAYRAKLAR[TOPLAMBAYRAK][SATIRSAYISI] = {
  /* 0: Turkiye (Solda Hilal C0-C2, Sagda '+' Yildiz C3-C5) */
  { 0x06U, 0x11U, 0x39U, 0x11U, 0x06U, 0x00U },

  /* 1: Japonya (Hinomaru - Merkezde Yuvarlak Disk) */
  { 0x00U, 0x0CU, 0x1EU, 0x1EU, 0x0CU, 0x00U },

  /* 2: Arjantin (Ust/Alt Yatay Serit ve Ortada Gunes) */
  { 0x3FU, 0x3FU, 0x0CU, 0x0CU, 0x3FU, 0x3FU },

  /* 3: Ingiltere (St. George Simetrik Haci) */
  { 0x0CU, 0x0CU, 0x3FU, 0x3FU, 0x0CU, 0x0CU },

  /* 4: Danimarka (Dannebrog - Sola Kayik Iskandinav Haci) */
  { 0x02U, 0x02U, 0x3FU, 0x02U, 0x02U, 0x02U }
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM7_Init(void);

/* USER CODE BEGIN PFP */
void satirlarikapat(void);
void matrissatirgoster(uint8_t satirno, uint8_t sutunmaske);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* Ghosting onlemek icin tum satirlari (Katot HIGH) ve sutunlari (Anot LOW) kapatir */
void satirlarikapat(void)
{
  for (uint8_t r = 0; r < SATIRSAYISI; r++)
  {
    HAL_GPIO_WritePin(ROW_PORTS[r], ROW_PINS[r], GPIO_PIN_SET);
  }
  for (uint8_t c = 0; c < SUTUNSAYISI; c++)
  {
    HAL_GPIO_WritePin(COL_PORTS[c], COL_PINS[c], GPIO_PIN_RESET);
  }
}

/* Secili satiri (Katot LOW) acar ve maskeye gore sutun anotlarini surer */
void matrissatirgoster(uint8_t satirno, uint8_t sutunmaske)
{
  satirlarikapat();

  for (uint8_t c = 0; c < SUTUNSAYISI; c++)
  {
    HAL_GPIO_WritePin(COL_PORTS[c], COL_PINS[c],
                      ((sutunmaske & (1U << c)) != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  }

  HAL_GPIO_WritePin(ROW_PORTS[satirno], ROW_PINS[satirno], GPIO_PIN_RESET);
}

/* TIM3 (2.0 ms) Matris Tarama & TIM7 (200 ms) PC13 Debounce Kesmesi */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM3)
  {
    matrissatirgoster(aktifsatir, BAYRAKLAR[aktifbayrak][aktifsatir]);
    aktifsatir++;
    if (aktifsatir >= SATIRSAYISI)
    {
      aktifsatir = 0U;
    }
  }
  else if (htim->Instance == TIM7)
  {
    HAL_TIM_Base_Stop_IT(&htim7);
    butonkilit = 0U;
  }
}

/* PC13 Mavi Buton Kesmesi: Siradaki bayraga gecer, TIM7 ile 200 ms korur */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin == GPIO_PIN_13)
  {
    if (butonkilit == 0U)
    {
      butonkilit = 1U;
      aktifbayrak = (uint8_t)((aktifbayrak + 1U) % TOPLAMBAYRAK);
      __HAL_TIM_SET_COUNTER(&htim7, 0U);
      __HAL_TIM_CLEAR_FLAG(&htim7, TIM_FLAG_UPDATE);
      HAL_TIM_Base_Start_IT(&htim7);
    }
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
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  MX_GPIO_Init();
  MX_TIM3_Init();
  MX_TIM7_Init();

  /* USER CODE BEGIN 2 */
  satirlarikapat();

  __HAL_TIM_SET_COUNTER(&htim3, 0U);
  __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);
  if (HAL_TIM_Base_Start_IT(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    /* Tum matris taramasi (TIM3) ve bayrak degisimi (EXTI13 + TIM7) kesme tabanlidir */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration (48 MHz PLL)
  * @retval None
  */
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

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM3 Initialization Function (2.0 ms -> 83.3 Hz 6 satir tarama)
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 47999;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 1;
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
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM7 Initialization Function (200 ms PC13 ark koruma zamanlayicisi)
  * @param None
  * @retval None
  */
static void MX_TIM7_Init(void)
{
  htim7.Instance = TIM7;
  htim7.Init.Prescaler = 47999;
  htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim7.Init.Period = 199;
  htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim7) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  satirlarikapat();

  /* 6 Satir (Katot) + 6 Sutun (Anot) pinleri Push-Pull cikis */
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

  for (uint8_t r = 0; r < SATIRSAYISI; r++)
  {
    GPIO_InitStruct.Pin = ROW_PINS[r];
    HAL_GPIO_Init(ROW_PORTS[r], &GPIO_InitStruct);
  }
  for (uint8_t c = 0; c < SUTUNSAYISI; c++)
  {
    GPIO_InitStruct.Pin = COL_PINS[c];
    HAL_GPIO_Init(COL_PORTS[c], &GPIO_InitStruct);
  }

  satirlarikapat();

  /* PC13 Mavi Buton -> EXTI Falling Edge (Bayrak degisimi) */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  HAL_NVIC_SetPriority(EXTI4_15_IRQn, 2, 0);
  HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);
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
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  (void)file;
  (void)line;
}
#endif
