/**
  ******************************************************************************
  * @file           : Deney1_Kisim2_main.c
  * @brief          : ELE 362 / BIL 326L - Güz 2026-2027 Deney 1 (2. Kısım) Çözümü
  * @author         : TOBB ETÜ ELE 362 Laboratuvarı
  * @description    : 3 Giriş (Sayı 1) ve 3 saniyede bir artan 0-7 arası Sayaç.
  *                   - Çıkış 1, 2, 3: Sayacın 3-bit ikilik basamaklarını gösterir.
  *                   - Sayı 1 > Sayaç : Çıkış 4 = 1, Çıkış 5 = 0, Çıkış 6 = 0
  *                   - Sayı 1 < Sayaç : Çıkış 4 = 0, Çıkış 5 = 1, Çıkış 6 = 0
  *                   - Sayı 1 == Sayaç: Çıkış 4 = 0, Çıkış 5 = 0, Çıkış 6 = 1
  *                   - Değişkenler Live Expressions üzerinde izlenecektir.
  ******************************************************************************
  */

#include "main.h"

/* ========================================================================== */
/* PIN VE PORT TANIMLAMALARI (NUCLEO-F091RC & UYGULAMA KARTI BAĞLANTILARI)    */
/* ========================================================================== */
/* GİRİŞLER: Uygulama Kartındaki 3 Adet Anahtar (Sayı 1: Giriş 1, 2, 3)       */
#define IN1_PORT    GPIOC
#define IN1_PIN     GPIO_PIN_0    /* Sayı 1 - Basamak 1 (Bit 0, LSB) */
#define IN2_PORT    GPIOC
#define IN2_PIN     GPIO_PIN_1    /* Sayı 1 - Basamak 2 (Bit 1) */
#define IN3_PORT    GPIOC
#define IN3_PIN     GPIO_PIN_2    /* Sayı 1 - Basamak 3 (Bit 2, MSB) */

/* ÇIKIŞLAR 1, 2, 3: Sayacın İkilik Basamaklarını Gösteren LED'ler           */
#define OUT1_PORT   GPIOA
#define OUT1_PIN    GPIO_PIN_8    /* Sayaç Bit 0 (LSB) LED'i */
#define OUT2_PORT   GPIOA
#define OUT2_PIN    GPIO_PIN_9    /* Sayaç Bit 1 LED'i */
#define OUT3_PORT   GPIOA
#define OUT3_PIN    GPIO_PIN_10   /* Sayaç Bit 2 (MSB) LED'i */

/* ÇIKIŞLAR 4, 5, 6: Karşılaştırma Sonucunu Gösteren LED'ler                 */
#define OUT4_PORT   GPIOB
#define OUT4_PIN    GPIO_PIN_10   /* Çıkış 4: Sayı 1 > Sayaç LED'i */
#define OUT5_PORT   GPIOB
#define OUT5_PIN    GPIO_PIN_11   /* Çıkış 5: Sayaç > Sayı 1 LED'i */
#define OUT6_PORT   GPIOB
#define OUT6_PIN    GPIO_PIN_12   /* Çıkış 6: Sayı 1 == Sayaç LED'i */

/* ========================================================================== */
/* GLOBAL DEĞİŞKENLER (Live Expressions ile anlık gözlemlemek için)           */
/* ========================================================================== */
volatile uint8_t sayi1 = 0;       /* Anahtarlardan okunan 0 - 7 arası Sayı 1 */
volatile uint8_t sayac = 0;       /* 3 saniyede bir 0'dan 7'ye artan sayaç */
volatile uint8_t cikis4 = 0;      /* Sayı 1 > Sayaç lojik durumu */
volatile uint8_t cikis5 = 0;      /* Sayaç > Sayı 1 lojik durumu */
volatile uint8_t cikis6 = 0;      /* Sayı 1 == Sayaç lojik durumu */

/* Fonksiyon Prototipleri */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  /* Başlangıçta tüm LED'leri söndür */
  HAL_GPIO_WritePin(OUT1_PORT, OUT1_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(OUT2_PORT, OUT2_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(OUT3_PORT, OUT3_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(OUT4_PORT, OUT4_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(OUT5_PORT, OUT5_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(OUT6_PORT, OUT6_PIN, GPIO_PIN_RESET);

  /* Zaman takibi için tick sayacı (Anahtar girişlerini hızlı ve kesintisiz okumak için) */
  uint32_t last_counter_tick = HAL_GetTick();

  while (1)
  {
    /* 1. ADIM: 3 saniye aralıklarla sayacı 1 artır (7'den sonra 0'a döner) */
    if (HAL_GetTick() - last_counter_tick >= 3000)
    {
      last_counter_tick = HAL_GetTick();
      sayac = (uint8_t)((sayac + 1) & 0x07); /* 0b111 ile maskeleme -> 0,1,2,3,4,5,6,7,0... */
    }

    /* 2. ADIM: Sayacın 3-bit ikilik basamaklarını Çıkış 1, 2, 3 LED'lerine yansıt */
    uint8_t sayac_b0 = (sayac >> 0) & 0x01;
    uint8_t sayac_b1 = (sayac >> 1) & 0x01;
    uint8_t sayac_b2 = (sayac >> 2) & 0x01;

    HAL_GPIO_WritePin(OUT1_PORT, OUT1_PIN, (sayac_b0 ? GPIO_PIN_SET : GPIO_PIN_RESET));
    HAL_GPIO_WritePin(OUT2_PORT, OUT2_PIN, (sayac_b1 ? GPIO_PIN_SET : GPIO_PIN_RESET));
    HAL_GPIO_WritePin(OUT3_PORT, OUT3_PIN, (sayac_b2 ? GPIO_PIN_SET : GPIO_PIN_RESET));

    /* 3. ADIM: 3 giriş anahtarını oku ve Sayı 1'i oluştur */
    uint8_t g1 = (HAL_GPIO_ReadPin(IN1_PORT, IN1_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g2 = (HAL_GPIO_ReadPin(IN2_PORT, IN2_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g3 = (HAL_GPIO_ReadPin(IN3_PORT, IN3_PIN) == GPIO_PIN_SET) ? 1 : 0;

    sayi1 = (uint8_t)((g3 << 2) | (g2 << 1) | (g1 << 0));

    /* 4. ADIM: Sayı 1 ile Sayacı karşılaştır */
    if (sayi1 > sayac)
    {
      cikis4 = 1;
      cikis5 = 0;
      cikis6 = 0;
    }
    else if (sayac > sayi1)
    {
      cikis4 = 0;
      cikis5 = 1;
      cikis6 = 0;
    }
    else /* sayi1 == sayac */
    {
      cikis4 = 0;
      cikis5 = 0;
      cikis6 = 1;
    }

    /* 5. ADIM: Çıkış 4, 5, 6 LED'lerine yaz */
    HAL_GPIO_WritePin(OUT4_PORT, OUT4_PIN, (cikis4 ? GPIO_PIN_SET : GPIO_PIN_RESET));
    HAL_GPIO_WritePin(OUT5_PORT, OUT5_PIN, (cikis5 ? GPIO_PIN_SET : GPIO_PIN_RESET));
    HAL_GPIO_WritePin(OUT6_PORT, OUT6_PIN, (cikis6 ? GPIO_PIN_SET : GPIO_PIN_RESET));

    /* Kısa gecikme */
    HAL_Delay(10);
  }
}

/**
  * @brief GPIO Başlatma Fonksiyonu
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  /* Çıkışlar 1, 2, 3: PA8, PA9, PA10 */
  GPIO_InitStruct.Pin = OUT1_PIN | OUT2_PIN | OUT3_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* Çıkışlar 4, 5, 6: PB10, PB11, PB12 */
  GPIO_InitStruct.Pin = OUT4_PIN | OUT5_PIN | OUT6_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* Girişler 1, 2, 3: PC0, PC1, PC2 */
  GPIO_InitStruct.Pin = IN1_PIN | IN2_PIN | IN3_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

void SystemClock_Config(void)
{
  /* Varsayılan Saat */
}
