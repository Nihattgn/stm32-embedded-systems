/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : ELE 362 / BIL 326 - Donem Projesi - Proje 2
  *                   Akilli Asansor Sistemi (28BYJ-48 Step Motor + 4x4 Keypad)
  * @author         : Mohammed Nihad Mahmood Mahmood (No: 231210088)
  * @target         : STM32F091RCT6 (Nucleo-F091RC)
  ******************************************************************************
  * @aciklama
  * 1. Step Motor (28BYJ-48 + ULN2003, 2-Fazli Tam Adim):
  *    - IN1..IN4: PA0 (A0), PA1 (A1), PA7 (D11), PA6 (D12).
  *    - Proje 1 DAC (A2 / PA4) ve ADC (A3 / PB0) ile cakismaz.
  * 2. Yesil 8-Pinli S1..S16 Keypad (D2..D9, Kisa Devre Korumali Open-Drain):
  *    - Pin 1..4 = C4..C1 (Giris Pull-Up): PA10 (D2), PB3 (D3), PB5 (D4), PB4 (D5)
  *    - Pin 5..8 = R1..R4 (Cikis Open-Drain): PB10 (D6), PA8 (D7), PA9 (D8), PC7 (D9)
  *    - Ust sira kat tuslari: S1=Kat 0, S2=Kat 1, S3=Kat 2, S4=Kat 3.
  * 3. TIM3 Donanim Zamanlayicisi (1 ms Kesme):
  *    - LD2 (PA5): Yukselme 0.5 s Toggle | Alcalma 0.2 s Toggle | Durma Sabit ON
  *    - Ara kat / hedef kat bekleme: 3.0 s (motor bobinleri dinlendirilir).
  *    - SCAN akilli siralama algoritmasi (bloklamasiz donanim zamanlayicisi ile).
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
#define TOPLAMKAT          4U     /* 0, 1, 2, 3. Katlar                       */
#define ADIMPERKAT         4117U  /* 7.0 cm kat icin tam kalibreli adim (4411 * 7.0 / 7.5) */
#define STEPARALIKMS       3U     /* Adimlar arasi sure (3 ms, TIM3 tabanli)  */
#define KATTABEKLEMEMS     3000U  /* Katta duraklama suresi (3.0 s)           */
#define KEYPADTARAMAMS     20U    /* Keypad tarama periyodu (20 ms)           */

#define LD2YUKSELMEMS      500U   /* Yukselirken 0.5 s toggle                 */
#define LD2ALCALMAMS       200U   /* Alcalirken 0.2 s toggle                  */

/* Asansor durumlari (asansordurum) */
#define DURUM_DURUYOR       0U
#define DURUM_YUKSELIYOR    1U
#define DURUM_ALCALIYOR     2U
#define DURUM_KATTABEKLEME  3U

/* Hareket yonleri (hareketyonu) */
#define YON_YOK             0U
#define YON_YUKARI          1U
#define YON_ASAGI           2U

/* Step Motor IN1..IN4 Pinleri (A0, A1, D11, D12) */
#define STEPIN1PORT         GPIOA
#define STEPIN1PIN          GPIO_PIN_0
#define STEPIN2PORT         GPIOA
#define STEPIN2PIN          GPIO_PIN_1
#define STEPIN3PORT         GPIOA
#define STEPIN3PIN          GPIO_PIN_7
#define STEPIN4PORT         GPIOA
#define STEPIN4PIN          GPIO_PIN_6
#define LD2PORT             GPIOA
#define LD2PIN              GPIO_PIN_5
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim3;
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
/* Debugger Live Expressions degiskenleri */
volatile uint8_t  mevcutkat        = 0;
volatile uint8_t  asansordurum     = DURUM_DURUYOR;
volatile uint8_t  hareketyonu      = YON_YOK;
volatile uint8_t  kattalepleri[4]  = {0, 0, 0, 0};
volatile uint8_t  sonbasilantus    = 0;
volatile uint32_t tim3ms           = 0;

/* Dahili kontrol degiskenleri */
static uint32_t duraklamabasims    = 0;
static uint32_t sonadimms          = 0;
static uint32_t katiciadim         = 0;
static int8_t   adimindeksi        = 0;
static volatile uint32_t sonpc13ms = 0;
static uint8_t  uartalici          = 0;

/* Yesil 8-Pinli Keypad Satirlari (R1..R4 -> Pin 5..8 -> D6..D9 Open-Drain) */
static GPIO_TypeDef* const KEYPAD_ROW_PORTS[4] = { GPIOB, GPIOA, GPIOA, GPIOC };
static const uint16_t KEYPAD_ROW_PINS[4] = {
  GPIO_PIN_10, GPIO_PIN_8, GPIO_PIN_9, GPIO_PIN_7
};

/* Yesil 8-Pinli Keypad Sutunlari (C1..C4 -> Pin 4..1 -> D5..D2 Pull-Up) */
static GPIO_TypeDef* const KEYPAD_COL_PORTS[4] = { GPIOB, GPIOB, GPIOB, GPIOA };
static const uint16_t KEYPAD_COL_PINS[4] = {
  GPIO_PIN_4, GPIO_PIN_5, GPIO_PIN_3, GPIO_PIN_10
};

/* Ust sira S1=Kat0, S2=Kat1, S3=Kat2, S4=Kat3 */
static const uint8_t KEYPAD_HARITA[4][4] = {
  { 0U,    1U,    2U,    3U    },
  { 0xFFU, 0xFFU, 0xFFU, 0xFFU },
  { 0xFFU, 0xFFU, 0xFFU, 0xFFU },
  { 0xFFU, 0xFFU, 0xFFU, 0xFFU }
};

/* Yuksek torklu 2-fazli tam adim tablosu */
static const uint8_t ADIM_TABLOSU[4][4] = {
  {1, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 1},
  {1, 0, 0, 1}
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM3_Init(void);
static void MX_USART2_UART_Init(void);

/* USER CODE BEGIN PFP */
void kattalepet(uint8_t kat);
static uint8_t yukaritalepvarmi(uint8_t kat);
static uint8_t asagitalepvarmi(uint8_t kat);
static void stepbiradim(uint8_t ileri);
static void stepdurdur(void);
static void asansorfsmguncelle(void);
static void ld2guncelle(void);
static uint8_t keypadoku(void);
static void keypadtarama(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void kattalepet(uint8_t kat)
{
  if (kat < TOPLAMKAT)
  {
    if (((asansordurum == DURUM_DURUYOR) || (asansordurum == DURUM_KATTABEKLEME)) && (mevcutkat == kat))
    {
      return;
    }
    kattalepleri[kat] = 1U;
  }
}

static uint8_t yukaritalepvarmi(uint8_t kat)
{
  for (uint8_t i = (uint8_t)(kat + 1U); i < TOPLAMKAT; i++)
  {
    if (kattalepleri[i] != 0U)
    {
      return 1U;
    }
  }
  return 0U;
}

static uint8_t asagitalepvarmi(uint8_t kat)
{
  for (int8_t i = (int8_t)kat - 1; i >= 0; i--)
  {
    if (kattalepleri[i] != 0U)
    {
      return 1U;
    }
  }
  return 0U;
}

/* Akilli Asansor SCAN Durum Makinesi (Tamamen bloklamasiz TIM3 zaman tabanli) */
static void asansorfsmguncelle(void)
{
  uint32_t suan = tim3ms;

  switch (asansordurum)
  {
    case DURUM_DURUYOR:
      stepdurdur();

      if (yukaritalepvarmi(mevcutkat) != 0U)
      {
        hareketyonu = YON_YUKARI;
        asansordurum = DURUM_YUKSELIYOR;
        katiciadim = 0U;
        sonadimms = suan;
      }
      else if (asagitalepvarmi(mevcutkat) != 0U)
      {
        hareketyonu = YON_ASAGI;
        asansordurum = DURUM_ALCALIYOR;
        katiciadim = 0U;
        sonadimms = suan;
      }
      else if (kattalepleri[mevcutkat] != 0U)
      {
        kattalepleri[mevcutkat] = 0U;
        duraklamabasims = suan;
        asansordurum = DURUM_KATTABEKLEME;
      }
      else
      {
        hareketyonu = YON_YOK;
      }
      break;

    case DURUM_YUKSELIYOR:
      if ((suan - sonadimms) >= STEPARALIKMS)
      {
        sonadimms = suan;
        stepbiradim(1U);
        katiciadim++;

        if (katiciadim >= ADIMPERKAT)
        {
          katiciadim = 0U;
          if (mevcutkat < (TOPLAMKAT - 1U))
          {
            mevcutkat++;
          }

          /* Yol ustundeki kat talebinde 3 saniye dur */
          if (kattalepleri[mevcutkat] != 0U)
          {
            kattalepleri[mevcutkat] = 0U;
            duraklamabasims = suan;
            asansordurum = DURUM_KATTABEKLEME;
          }
          else if (yukaritalepvarmi(mevcutkat) == 0U)
          {
            if (asagitalepvarmi(mevcutkat) != 0U)
            {
              hareketyonu = YON_ASAGI;
              asansordurum = DURUM_ALCALIYOR;
            }
            else
            {
              hareketyonu = YON_YOK;
              asansordurum = DURUM_DURUYOR;
            }
          }
        }
      }
      break;

    case DURUM_ALCALIYOR:
      if ((suan - sonadimms) >= STEPARALIKMS)
      {
        sonadimms = suan;
        stepbiradim(0U);
        katiciadim++;

        if (katiciadim >= ADIMPERKAT)
        {
          katiciadim = 0U;
          if (mevcutkat > 0U)
          {
            mevcutkat--;
          }

          /* Inis yonundeki kat talebinde 3 saniye dur */
          if (kattalepleri[mevcutkat] != 0U)
          {
            kattalepleri[mevcutkat] = 0U;
            duraklamabasims = suan;
            asansordurum = DURUM_KATTABEKLEME;
          }
          else if (asagitalepvarmi(mevcutkat) == 0U)
          {
            if (yukaritalepvarmi(mevcutkat) != 0U)
            {
              hareketyonu = YON_YUKARI;
              asansordurum = DURUM_YUKSELIYOR;
            }
            else
            {
              hareketyonu = YON_YOK;
              asansordurum = DURUM_DURUYOR;
            }
          }
        }
      }
      break;

    case DURUM_KATTABEKLEME:
      stepdurdur();

      if ((suan - duraklamabasims) >= KATTABEKLEMEMS)
      {
        sonadimms = suan;

        if (hareketyonu == YON_YUKARI)
        {
          if (yukaritalepvarmi(mevcutkat) != 0U)
          {
            asansordurum = DURUM_YUKSELIYOR;
          }
          else if (asagitalepvarmi(mevcutkat) != 0U)
          {
            hareketyonu = YON_ASAGI;
            asansordurum = DURUM_ALCALIYOR;
          }
          else
          {
            hareketyonu = YON_YOK;
            asansordurum = DURUM_DURUYOR;
          }
        }
        else if (hareketyonu == YON_ASAGI)
        {
          if (asagitalepvarmi(mevcutkat) != 0U)
          {
            asansordurum = DURUM_ALCALIYOR;
          }
          else if (yukaritalepvarmi(mevcutkat) != 0U)
          {
            hareketyonu = YON_YUKARI;
            asansordurum = DURUM_YUKSELIYOR;
          }
          else
          {
            hareketyonu = YON_YOK;
            asansordurum = DURUM_DURUYOR;
          }
        }
        else
        {
          asansordurum = DURUM_DURUYOR;
        }
      }
      break;

    default:
      asansordurum = DURUM_DURUYOR;
      break;
  }
}

/* LD2 (PA5) Durum Gostergesi (1 ms TIM3 kesmesinden cagirilir) */
static void ld2guncelle(void)
{
  static uint16_t ld2sayac = 0;
  static uint8_t oncekidurum = DURUM_DURUYOR;

  if (asansordurum != oncekidurum)
  {
    oncekidurum = asansordurum;
    ld2sayac = 0U;
  }

  if ((asansordurum == DURUM_DURUYOR) || (asansordurum == DURUM_KATTABEKLEME))
  {
    HAL_GPIO_WritePin(LD2PORT, LD2PIN, GPIO_PIN_SET);
  }
  else if (asansordurum == DURUM_YUKSELIYOR)
  {
    ld2sayac++;
    if (ld2sayac >= LD2YUKSELMEMS)
    {
      ld2sayac = 0U;
      HAL_GPIO_TogglePin(LD2PORT, LD2PIN);
    }
  }
  else if (asansordurum == DURUM_ALCALIYOR)
  {
    ld2sayac++;
    if (ld2sayac >= LD2ALCALMAMS)
    {
      ld2sayac = 0U;
      HAL_GPIO_TogglePin(LD2PORT, LD2PIN);
    }
  }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM3)
  {
    tim3ms++;
    ld2guncelle();
  }
}

/* 2-Fazli Tam Adim Step Motor Surucu */
static void stepbiradim(uint8_t ileri)
{
  if (ileri != 0U)
  {
    adimindeksi++;
    if (adimindeksi >= 4)
    {
      adimindeksi = 0;
    }
  }
  else
  {
    adimindeksi--;
    if (adimindeksi < 0)
    {
      adimindeksi = 3;
    }
  }

  HAL_GPIO_WritePin(STEPIN1PORT, STEPIN1PIN, ADIM_TABLOSU[adimindeksi][0] ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(STEPIN2PORT, STEPIN2PIN, ADIM_TABLOSU[adimindeksi][1] ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(STEPIN3PORT, STEPIN3PIN, ADIM_TABLOSU[adimindeksi][2] ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(STEPIN4PORT, STEPIN4PIN, ADIM_TABLOSU[adimindeksi][3] ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void stepdurdur(void)
{
  HAL_GPIO_WritePin(STEPIN1PORT, STEPIN1PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(STEPIN2PORT, STEPIN2PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(STEPIN3PORT, STEPIN3PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(STEPIN4PORT, STEPIN4PIN, GPIO_PIN_RESET);
}

/* Open-Drain Aktif-LOW 4x4 Matris Keypad Okuma (Lab/Quiz yontemi) */
static uint8_t keypadoku(void)
{
  uint8_t bulunan = 0xFFU;

  for (uint8_t row = 0; row < 4U; row++)
  {
    for (uint8_t r = 0; r < 4U; r++)
    {
      HAL_GPIO_WritePin(KEYPAD_ROW_PORTS[r], KEYPAD_ROW_PINS[r],
                        (r == row) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    }

    for (volatile int i = 0; i < 200; i++);

    for (uint8_t col = 0; col < 4U; col++)
    {
      if (HAL_GPIO_ReadPin(KEYPAD_COL_PORTS[col], KEYPAD_COL_PINS[col]) == GPIO_PIN_RESET)
      {
        bulunan = (uint8_t)((row * 4U) + col);
        break;
      }
    }

    if (bulunan != 0xFFU)
    {
      break;
    }
  }

  for (uint8_t r = 0; r < 4U; r++)
  {
    HAL_GPIO_WritePin(KEYPAD_ROW_PORTS[r], KEYPAD_ROW_PINS[r], GPIO_PIN_SET);
  }

  return bulunan;
}

static void keypadtarama(void)
{
  static uint32_t sontaramams = 0;
  static uint8_t  oncekiaday  = 0xFFU;
  static uint8_t  tusislenmis = 0U;

  uint32_t suan = tim3ms;
  if ((suan - sontaramams) < KEYPADTARAMAMS)
  {
    return;
  }
  sontaramams = suan;

  uint8_t okunan = keypadoku();

  if (okunan == 0xFFU)
  {
    oncekiaday = 0xFFU;
    tusislenmis = 0U;
  }
  else if ((okunan == oncekiaday) && (tusislenmis == 0U))
  {
    tusislenmis = 1U;
    uint8_t row = (uint8_t)(okunan / 4U);
    uint8_t col = (uint8_t)(okunan % 4U);
    uint8_t kat = KEYPAD_HARITA[row][col];

    sonbasilantus = (uint8_t)(okunan + 1U);
    if (kat < TOPLAMKAT)
    {
      kattalepet(kat);
    }
  }
  else
  {
    oncekiaday = okunan;
  }
}

/* PC13 Mavi Buton Test Kesmesi (Yedek giris) */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin == GPIO_PIN_13)
  {
    uint32_t suan = tim3ms;
    if ((suan - sonpc13ms) > 250U)
    {
      sonpc13ms = suan;
      static uint8_t testkat = 1U;
      kattalepet(testkat);
      testkat = (uint8_t)((testkat + 1U) % TOPLAMKAT);
    }
  }
}

/* USART2 RX Kesmesi: Seri terminalden '0'..'3' gondererek yedek test */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART2)
  {
    if ((uartalici >= '0') && (uartalici <= '3'))
    {
      kattalepet((uint8_t)(uartalici - '0'));
    }
    HAL_UART_Receive_IT(&huart2, &uartalici, 1U);
  }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART2)
  {
    __HAL_UART_CLEAR_IT(huart, UART_CLEAR_PEF | UART_CLEAR_FEF | UART_CLEAR_NEF | UART_CLEAR_OREF);
    HAL_UART_Receive_IT(&huart2, &uartalici, 1U);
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
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  stepdurdur();
  HAL_GPIO_WritePin(LD2PORT, LD2PIN, GPIO_PIN_SET);

  __HAL_TIM_SET_COUNTER(&htim3, 0U);
  __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);
  if (HAL_TIM_Base_Start_IT(&htim3) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_UART_Receive_IT(&huart2, &uartalici, 1U) != HAL_OK)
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
    keypadtarama();
    asansorfsmguncelle();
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
  * @brief TIM3 Initialization Function (1.0 ms zaman tabani)
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 47;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 999;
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
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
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

  /* Motor bobinleri baslangicta kapali, Open-Drain keypad satirlari Hi-Z */
  HAL_GPIO_WritePin(GPIOA, STEPIN1PIN | STEPIN2PIN | STEPIN3PIN | STEPIN4PIN | LD2PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8 | GPIO_PIN_9, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);

  /* LD2 (PA5) ve Step Motor Pinleri (PA0, PA1, PA7, PA6) */
  GPIO_InitStruct.Pin = LD2PIN | STEPIN1PIN | STEPIN2PIN | STEPIN3PIN | STEPIN4PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* Keypad Satirlari (R1: PB10/D6, R2: PA8/D7, R3: PA9/D8, R4: PC7/D9) -> Open-Drain */
  GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_10;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_7;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /* Keypad Sutunlari (C4: PA10/D2, C3: PB3/D3, C2: PB5/D4, C1: PB4/D5) -> Pull-Up */
  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* PC13 Mavi Buton -> EXTI Falling Edge */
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
