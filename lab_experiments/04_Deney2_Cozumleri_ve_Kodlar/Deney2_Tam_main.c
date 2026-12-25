/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : ELE 362 / BIL 326L - Deney 2 Cozumu
  *                   TOBB Ekonomi ve Teknoloji Universitesi
  *                   1. Kisim: 4x4 Tus Takimi (Keypad) Okuma ve LED Gosterimi
  *                   2. Kisim: Tus Takimi ile Sifreli Kilit ve Sifre Guncelleme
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
/* ========================================================================== */
/*                              KISIM SECIMI                                  */
/* ========================================================================== */
/* 1: 1. Kisim - Keypad Okuma ve Basilan Sayi Kadar Sure Boyunca LED Yakma    */
/* 2: 2. Kisim - Keypad ile Sifreli Giris ve Sifre Guncelleme Sistemi        */
#define AKTIF_KISIM 2

/* ========================================================================== */
/*                      OGRENCI NUMARASI VE BASLANGIC SIFRESI                 */
/* ========================================================================== */
/* Ogrenci No: 231210088                                                      */
/* Foy Kurali: Sifre ogrenci numaranizin sifirdan ve birbirinden farkli son   */
/* 3 hanesidir. Ornegin ogrenci no 201974011 ise sifre: 7, 4, 1               */
/* 231210088 -> Son hanelerden sifirdan farkli ve tekil rakamlar: 8, 1, 2    */
/* Numara icindeki gelis sirasina gore (soldan saga): 2, 1, 8                 */
#define VARSAYILAN_SIFRE_1  2
#define VARSAYILAN_SIFRE_2  1
#define VARSAYILAN_SIFRE_3  8
/* Not: GPIO ve Keypad pin tanimlari main.h dosyasinda yer almaktadir. */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
/* Live Expressions uzerinden izlenebilecek global degiskenler */
volatile uint8_t son_basilan_tus = 0xFF;
volatile uint8_t aktif_sifre[3] = {VARSAYILAN_SIFRE_1, VARSAYILAN_SIFRE_2, VARSAYILAN_SIFRE_3};
volatile uint8_t girilen_sifre[10] = {0};
volatile uint8_t girilen_uzunluk = 0;
volatile uint8_t sifre_durumu = 0; /* 0: Beklemede, 1: Dogru, 2: Yanlis */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */
uint8_t Keypad_Scan_Raw(void);
uint8_t Keypad_Tus_Oku_Birakilana_Kadar(void);
void LED_Goster(uint8_t deger);
void LED_Sondur(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
  * @brief  Tus takimini tek bir tarama cevrimi boyunca tarar.
  * @retval Basilmis bir tus varsa tusa karsilik gelen sayi (0..15), yoksa 0xFF
  */
uint8_t Keypad_Scan_Raw(void)
{
  /* 1. ADIM: Sütun 0 (RB0) aktif */
  HAL_GPIO_WritePin(KEYPAD_COL0_PORT, KEYPAD_COL0_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(KEYPAD_COL1_PORT, KEYPAD_COL1_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL2_PORT, KEYPAD_COL2_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL3_PORT, KEYPAD_COL3_PIN, GPIO_PIN_RESET);
  for (volatile int i = 0; i < 500; i++);
  if (HAL_GPIO_ReadPin(KEYPAD_ROW0_PORT, KEYPAD_ROW0_PIN) == GPIO_PIN_SET) return 1;
  if (HAL_GPIO_ReadPin(KEYPAD_ROW1_PORT, KEYPAD_ROW1_PIN) == GPIO_PIN_SET) return 4;
  if (HAL_GPIO_ReadPin(KEYPAD_ROW2_PORT, KEYPAD_ROW2_PIN) == GPIO_PIN_SET) return 7;
  if (HAL_GPIO_ReadPin(KEYPAD_ROW3_PORT, KEYPAD_ROW3_PIN) == GPIO_PIN_SET) return 14; /* '*' tusu (E) */

  /* 2. ADIM: Sütun 1 (RB1) aktif */
  HAL_GPIO_WritePin(KEYPAD_COL0_PORT, KEYPAD_COL0_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL1_PORT, KEYPAD_COL1_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(KEYPAD_COL2_PORT, KEYPAD_COL2_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL3_PORT, KEYPAD_COL3_PIN, GPIO_PIN_RESET);
  for (volatile int i = 0; i < 500; i++);
  if (HAL_GPIO_ReadPin(KEYPAD_ROW0_PORT, KEYPAD_ROW0_PIN) == GPIO_PIN_SET) return 2;
  if (HAL_GPIO_ReadPin(KEYPAD_ROW1_PORT, KEYPAD_ROW1_PIN) == GPIO_PIN_SET) return 5;
  if (HAL_GPIO_ReadPin(KEYPAD_ROW2_PORT, KEYPAD_ROW2_PIN) == GPIO_PIN_SET) return 8;
  if (HAL_GPIO_ReadPin(KEYPAD_ROW3_PORT, KEYPAD_ROW3_PIN) == GPIO_PIN_SET) return 0;

  /* 3. ADIM: Sütun 2 (RB2) aktif */
  HAL_GPIO_WritePin(KEYPAD_COL0_PORT, KEYPAD_COL0_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL1_PORT, KEYPAD_COL1_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL2_PORT, KEYPAD_COL2_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(KEYPAD_COL3_PORT, KEYPAD_COL3_PIN, GPIO_PIN_RESET);
  for (volatile int i = 0; i < 500; i++);
  if (HAL_GPIO_ReadPin(KEYPAD_ROW0_PORT, KEYPAD_ROW0_PIN) == GPIO_PIN_SET) return 3;
  if (HAL_GPIO_ReadPin(KEYPAD_ROW1_PORT, KEYPAD_ROW1_PIN) == GPIO_PIN_SET) return 6;
  if (HAL_GPIO_ReadPin(KEYPAD_ROW2_PORT, KEYPAD_ROW2_PIN) == GPIO_PIN_SET) return 9;
  if (HAL_GPIO_ReadPin(KEYPAD_ROW3_PORT, KEYPAD_ROW3_PIN) == GPIO_PIN_SET) return 15; /* '#' tusu (F) */

  /* 4. ADIM: Sütun 3 (RB3) aktif */
  HAL_GPIO_WritePin(KEYPAD_COL0_PORT, KEYPAD_COL0_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL1_PORT, KEYPAD_COL1_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL2_PORT, KEYPAD_COL2_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL3_PORT, KEYPAD_COL3_PIN, GPIO_PIN_SET);
  for (volatile int i = 0; i < 500; i++);
  if (HAL_GPIO_ReadPin(KEYPAD_ROW0_PORT, KEYPAD_ROW0_PIN) == GPIO_PIN_SET) return 10; /* 'A' tusu */
  if (HAL_GPIO_ReadPin(KEYPAD_ROW1_PORT, KEYPAD_ROW1_PIN) == GPIO_PIN_SET) return 11; /* 'B' tusu */
  if (HAL_GPIO_ReadPin(KEYPAD_ROW2_PORT, KEYPAD_ROW2_PIN) == GPIO_PIN_SET) return 12; /* 'C' tusu */
  if (HAL_GPIO_ReadPin(KEYPAD_ROW3_PORT, KEYPAD_ROW3_PIN) == GPIO_PIN_SET) return 13; /* 'D' tusu */

  /* Tarama sonu: Tum sutunlari kapat */
  HAL_GPIO_WritePin(KEYPAD_COL0_PORT, KEYPAD_COL0_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL1_PORT, KEYPAD_COL1_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL2_PORT, KEYPAD_COL2_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KEYPAD_COL3_PORT, KEYPAD_COL3_PIN, GPIO_PIN_RESET);

  return 0xFF;
}

/**
  * @brief  Foy kuralina gore tusa basili cekilmesini (press & release) bekler.
  * @retval Algilanan tusun 0..15 sayisal degeri
  */
uint8_t Keypad_Tus_Oku_Birakilana_Kadar(void)
{
  uint8_t tus = 0xFF;

  /* 1. Herhangi bir tusa basilana kadar bekle */
  while (1)
  {
    /* A) Fiziksel Keypad */
    tus = Keypad_Scan_Raw();
    if (tus != 0xFF)
    {
      HAL_Delay(15); /* Debounce suresi */
      uint8_t teyit = Keypad_Scan_Raw();
      if (teyit != 0xFF)
      {
        tus = teyit;
        while (Keypad_Scan_Raw() != 0xFF)
        {
          HAL_Delay(5);
        }
        HAL_Delay(15);
        break;
      }
    }

    /* B) USB Seri Port Sanal Tus Girisi */
    uint8_t rx_char = 0;
    if (HAL_UART_Receive(&huart2, &rx_char, 1, 0) == HAL_OK)
    {
      if (rx_char >= '0' && rx_char <= '9') { tus = rx_char - '0'; break; }
      else if (rx_char >= 'a' && rx_char <= 'd') { tus = rx_char - 'a' + 10; break; }
      else if (rx_char >= 'A' && rx_char <= 'D') { tus = rx_char - 'A' + 10; break; }
      else if (rx_char == '*') { tus = 14; break; }
      else if (rx_char == '#') { tus = 15; break; }
    }
  }

  /* 2. Tus tamamen birakilana (release) kadar bekle */
  while (Keypad_Scan_Raw() != 0xFF)
  {
    HAL_Delay(5);
  }
  HAL_Delay(15); /* Birakma debounce */

  return tus;
}

/**
  * @brief  4-bit ikilik degeri yan yana 4 LED'de gosterir.
  * @param  deger: Gosterilecek 0..15 sayisal deger
  */
void LED_Goster(uint8_t deger)
{
  /* D02 mantiksal saga kaydirma (>>) ve VE (&) ile bit duzeyinde surus */
  HAL_GPIO_WritePin(LED1_PORT, LED1_PIN, ((deger >> 0) & 1) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED2_PORT, LED2_PIN, ((deger >> 1) & 1) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED3_PORT, LED3_PIN, ((deger >> 2) & 1) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED4_PORT, LED4_PIN, ((deger >> 3) & 1) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/**
  * @brief  Tum 4-bit ikilik LED'leri sondurur.
  */
void LED_Sondur(void)
{
  HAL_GPIO_WritePin(LED1_PORT, LED1_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED2_PORT, LED2_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED3_PORT, LED3_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED4_PORT, LED4_PIN, GPIO_PIN_RESET);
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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  /* USER CODE BEGIN 2 */
  /* Acilis Testi: Kart baslatildiginda tum LED'leri 1 saniye yakar. */
  /* Boylece LED'lerin ve GND baglantisinin saglam oldugunu aninda gorursunuz! */
  LED_Goster(15); /* 4 ikilik LED (PA8, PA9, PA10, PB10) */
  HAL_GPIO_WritePin(LED_DOGRU_PORT, LED_DOGRU_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(LED_YANLIS_PORT, LED_YANLIS_PIN, GPIO_PIN_SET);
  HAL_Delay(1000);

  /* Test sonrasi tum LED'leri sondur ve tus takimi hareketini bekle */
  LED_Sondur();
  HAL_GPIO_WritePin(LED_DOGRU_PORT, LED_DOGRU_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED_YANLIS_PORT, LED_YANLIS_PIN, GPIO_PIN_RESET);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
#if (AKTIF_KISIM == 1)
    /* ====================================================================== */
    /* 1. KISIM: 4x4 Tus Takimi Okuma ve Basilan Sayi Kadar Sure LED Yakma    */
    /* ====================================================================== */
    son_basilan_tus = Keypad_Tus_Oku_Birakilana_Kadar();

    /* 4-bit ikilik degerini LED'lerde goster */
    LED_Goster(son_basilan_tus);

    /* Foy Kurali: Basilan deger kadar saniye boyunca gosterilsin */
    if (son_basilan_tus > 0)
    {
      HAL_Delay(son_basilan_tus * 1000);
    }

    /* Sure bitince LED'leri sondur */
    LED_Sondur();

#elif (AKTIF_KISIM == 2)
    /* ====================================================================== */
    /* 2. KISIM: Tus Takimi ile Sifreli Giris ve Sifre Guncelleme Sistemi     */
    /* ====================================================================== */
    uint8_t tus = Keypad_Tus_Oku_Birakilana_Kadar();

    /* Sifre giris dizisi her zaman '*' tusu (deger 14) ile baslar */
    if (tus == 14)
    {
      girilen_uzunluk = 0;
      sifre_durumu = 0;

      while (1)
      {
        tus = Keypad_Tus_Oku_Birakilana_Kadar();

        if (tus == 14)
        {
          /* '*' tusu tekrar basilirsa diziyi sifirla ve bastan basla */
          girilen_uzunluk = 0;
        }
        else if (tus == 15)
        {
          /* '#' tusu basilinca giris dizisi sonlanir ve test edilir */

          /* 1. DURUM: Tam 3 rakam girildiyse -> SIFRE KONTROLU */
          if (girilen_uzunluk == 3)
          {
            /* Foy Kurali: Sifrenin basamaklarinin ikilik karsiliklari */
            /* sirasiyla LED'lerde her biri 3 saniye gosterilsin */
            for (uint8_t i = 0; i < 3; i++)
            {
              LED_Goster(girilen_sifre[i]);
              HAL_Delay(3000);
              LED_Sondur();
              HAL_Delay(200); /* Basamaklar arasi kisa bosluk */
            }

            /* Sifre karsilastirmasi (D02 bitwise XOR (^) ve OR (|) karsilastirmasi) */
            uint8_t sifre_fark = ((girilen_sifre[0] ^ aktif_sifre[0]) |
                                  (girilen_sifre[1] ^ aktif_sifre[1]) |
                                  (girilen_sifre[2] ^ aktif_sifre[2]));
            if (sifre_fark == 0)
            {
              /* Sifre DOGRU: Dogru LED'i (PB11) 3 saniye yak */
              sifre_durumu = 1;
              HAL_GPIO_WritePin(LED_DOGRU_PORT, LED_DOGRU_PIN, GPIO_PIN_SET);
              HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
              HAL_Delay(3000);
              HAL_GPIO_WritePin(LED_DOGRU_PORT, LED_DOGRU_PIN, GPIO_PIN_RESET);
              HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            }
            else
            {
              /* Sifre YANLIS: Yanlis LED'i (PB12) 10 saniye yak */
              sifre_durumu = 2;
              HAL_GPIO_WritePin(LED_YANLIS_PORT, LED_YANLIS_PIN, GPIO_PIN_SET);
              HAL_Delay(10000);
              HAL_GPIO_WritePin(LED_YANLIS_PORT, LED_YANLIS_PIN, GPIO_PIN_RESET);
            }
            break; /* Bu islem bitti, yeniden '*' bekle */
          }
          /* 2. DURUM: Tam 6 rakam girildiyse -> SIFRE GUNCELLEME */
          else if (girilen_uzunluk == 6)
          {
            /* Ilk 3 tus: mevcut sifre. Sonraki 3 tus: yeni sifre */
            uint8_t eski_fark = ((girilen_sifre[0] ^ aktif_sifre[0]) |
                                 (girilen_sifre[1] ^ aktif_sifre[1]) |
                                 (girilen_sifre[2] ^ aktif_sifre[2]));
            if (eski_fark == 0)
            {
              /* Mevcut sifre DOGRU: Sifreyi guncelle */
              aktif_sifre[0] = girilen_sifre[3];
              aktif_sifre[1] = girilen_sifre[4];
              aktif_sifre[2] = girilen_sifre[5];

              /* Guncelleme onay bildirimi olarak Dogru LED'i 3 saniye yak */
              sifre_durumu = 1;
              HAL_GPIO_WritePin(LED_DOGRU_PORT, LED_DOGRU_PIN, GPIO_PIN_SET);
              HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
              HAL_Delay(3000);
              HAL_GPIO_WritePin(LED_DOGRU_PORT, LED_DOGRU_PIN, GPIO_PIN_RESET);
              HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
            }
            else
            {
              /* Mevcut sifre YANLIS: Yanlis LED'i (PB12) 10 saniye yak */
              sifre_durumu = 2;
              HAL_GPIO_WritePin(LED_YANLIS_PORT, LED_YANLIS_PIN, GPIO_PIN_SET);
              HAL_Delay(10000);
              HAL_GPIO_WritePin(LED_YANLIS_PORT, LED_YANLIS_PIN, GPIO_PIN_RESET);
            }
            break; /* Bu islem bitti, yeniden '*' bekle */
          }
          /* 3. DURUM: 3 veya 6 disinda sayida tus girildiyse (Hatali giris) */
          else
          {
            sifre_durumu = 0;
            break;
          }
        }
        else
        {
          /* Rakam tusu basildi (0..9) */
          if (tus <= 9)
          {
            if (girilen_uzunluk < 10)
            {
              girilen_sifre[girilen_uzunluk++] = tus;
            }
          }
          else
          {
            girilen_uzunluk = 99;
          }
        }
      }
    }
#endif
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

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
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART2;
  PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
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
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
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

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* 1. LED CIKISLARINI YAPILANDIR (PA8, PA9, PA10, PB10, PB11, PB12) */
  HAL_GPIO_WritePin(GPIOA, LED1_PIN | LED2_PIN | LED3_PIN | GPIO_PIN_5, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, LED4_PIN | LED_DOGRU_PIN | LED_YANLIS_PIN, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = LED1_PIN | LED2_PIN | LED3_PIN | GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = LED4_PIN | LED_DOGRU_PIN | LED_YANLIS_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* 2. KEYPAD SUTUN CIKISLARINI YAPILANDIR (PB0, PB1, PB2, PB3) */
  HAL_GPIO_WritePin(GPIOB, KEYPAD_COL0_PIN | KEYPAD_COL1_PIN | KEYPAD_COL2_PIN | KEYPAD_COL3_PIN, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = KEYPAD_COL0_PIN | KEYPAD_COL1_PIN | KEYPAD_COL2_PIN | KEYPAD_COL3_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* 3. KEYPAD SATIR GIRISLERINI YAPILANDIR (PC0, PC1, PC2, PC3 - DAHILI PULL-DOWN) */
  /* Foy Kurali: "Bu girislerin mantiksal 0 degerine sahip olmasi icin */
  /* bu girisleri GPIO Pull-Down modunda ayarlayiniz (Bkz. Sekil 2)." */
  GPIO_InitStruct.Pin = KEYPAD_ROW0_PIN | KEYPAD_ROW1_PIN | KEYPAD_ROW2_PIN | KEYPAD_ROW3_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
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
