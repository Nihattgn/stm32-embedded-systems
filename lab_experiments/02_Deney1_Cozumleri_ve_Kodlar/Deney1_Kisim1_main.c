/**
  ******************************************************************************
  * @file           : Deney1_Kisim1_main.c
  * @brief          : ELE 362 / BIL 326L - Güz 2026-2027 Deney 1 (1. Kısım) Çözümü
  * @author         : TOBB ETÜ ELE 362 Laboratuvarı
  * @description    : 6 Giriş (İki adet 3-bit ikilik sayı) okuma ve karşılaştırma.
  *                   - Sayı 1 > Sayı 2 : Çıkış 1 = 1, Çıkış 2 = 0, Çıkış 3 = 0
  *                   - Sayı 1 < Sayı 2 : Çıkış 1 = 0, Çıkış 2 = 1, Çıkış 3 = 0
  *                   - Sayı 1 == Sayı 2: Çıkış 1 = 0, Çıkış 2 = 0, Çıkış 3 = 1
  *                   - Değişkenler Live Expressions üzerinde izlenecek şekilde tasarlanmıştır.
  ******************************************************************************
  */

#include "main.h"

/* ========================================================================== */
/* PIN VE PORT TANIMLAMALARI (NUCLEO-F091RC & UYGULAMA KARTI BAĞLANTILARI)    */
/* ========================================================================== */
/* GİRİŞLER: Uygulama Kartındaki 6 Adet Anahtar (Switch)                      */
/* Sayı 1: Giriş 1 (LSB, Basamak 1), Giriş 2 (Basamak 2), Giriş 3 (MSB, Basamak 3) */
#define IN1_PORT    GPIOC
#define IN1_PIN     GPIO_PIN_0    /* Sayı 1 - Basamak 1 (Bit 0) */
#define IN2_PORT    GPIOC
#define IN2_PIN     GPIO_PIN_1    /* Sayı 1 - Basamak 2 (Bit 1) */
#define IN3_PORT    GPIOC
#define IN3_PIN     GPIO_PIN_2    /* Sayı 1 - Basamak 3 (Bit 2) */

/* Sayı 2: Giriş 4 (LSB, Basamak 1), Giriş 5 (Basamak 2), Giriş 6 (MSB, Basamak 3) */
#define IN4_PORT    GPIOC
#define IN4_PIN     GPIO_PIN_3    /* Sayı 2 - Basamak 1 (Bit 0) */
#define IN5_PORT    GPIOC
#define IN5_PIN     GPIO_PIN_4    /* Sayı 2 - Basamak 2 (Bit 1) */
#define IN6_PORT    GPIOC
#define IN6_PIN     GPIO_PIN_5    /* Sayı 2 - Basamak 3 (Bit 2) */

/* ÇIKIŞLAR: Uygulama Kartındaki 3 Adet LED                                   */
#define OUT1_PORT   GPIOA
#define OUT1_PIN    GPIO_PIN_8    /* Çıkış 1: Sayı 1 > Sayı 2 LED'i */
#define OUT2_PORT   GPIOA
#define OUT2_PIN    GPIO_PIN_9    /* Çıkış 2: Sayı 2 > Sayı 1 LED'i */
#define OUT3_PORT   GPIOA
#define OUT3_PIN    GPIO_PIN_10   /* Çıkış 3: Sayı 1 == Sayı 2 LED'i */

/* ========================================================================== */
/* GLOBAL DEĞİŞKENLER (Live Expressions ile anlık gözlemlemek için)           */
/* ========================================================================== */
volatile uint8_t sayi1 = 0;       /* 0 - 7 arası Sayı 1 değeri */
volatile uint8_t sayi2 = 0;       /* 0 - 7 arası Sayı 2 değeri */
volatile uint8_t cikis1 = 0;      /* Çıkış 1 lojik seviyesi (1/0) */
volatile uint8_t cikis2 = 0;      /* Çıkış 2 lojik seviyesi (1/0) */
volatile uint8_t cikis3 = 0;      /* Çıkış 3 lojik seviyesi (1/0) */

/* Fonksiyon Prototipleri */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

int main(void)
{
  /* MCU Yapılandırması */
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  /* Başlangıçta tüm çıkış LED'lerini söndür (0 yap) */
  HAL_GPIO_WritePin(OUT1_PORT, OUT1_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(OUT2_PORT, OUT2_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(OUT3_PORT, OUT3_PIN, GPIO_PIN_RESET);

  /* Sonsuz Çalışma Döngüsü */
  while (1)
  {
    /* 1. ADIM: Giriş pinlerini HAL_GPIO_ReadPin ile oku */
    uint8_t g1 = (HAL_GPIO_ReadPin(IN1_PORT, IN1_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g2 = (HAL_GPIO_ReadPin(IN2_PORT, IN2_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g3 = (HAL_GPIO_ReadPin(IN3_PORT, IN3_PIN) == GPIO_PIN_SET) ? 1 : 0;

    uint8_t g4 = (HAL_GPIO_ReadPin(IN4_PORT, IN4_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g5 = (HAL_GPIO_ReadPin(IN5_PORT, IN5_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g6 = (HAL_GPIO_ReadPin(IN6_PORT, IN6_PIN) == GPIO_PIN_SET) ? 1 : 0;

    /* 2. ADIM: D02 dersinde görülen mantıksal (bitwise) işlemlerle sayıları oluştur */
    /* Giriş 1 = bit0, Giriş 2 = bit1, Giriş 3 = bit2 */
    sayi1 = (uint8_t)((g3 << 2) | (g2 << 1) | (g1 << 0));

    /* Giriş 4 = bit0, Giriş 5 = bit1, Giriş 6 = bit2 */
    sayi2 = (uint8_t)((g6 << 2) | (g5 << 1) | (g4 << 0));

    /* 3. ADIM: Sayıları karşılaştır ve çıkış durumlarını belirle */
    if (sayi1 > sayi2)
    {
      cikis1 = 1;
      cikis2 = 0;
      cikis3 = 0;
    }
    else if (sayi2 > sayi1)
    {
      cikis1 = 0;
      cikis2 = 1;
      cikis3 = 0;
    }
    else /* sayi1 == sayi2 */
    {
      cikis1 = 0;
      cikis2 = 0;
      cikis3 = 1;
    }

    /* 4. ADIM: Belirlenen çıkış durumlarını LED'lere yaz */
    HAL_GPIO_WritePin(OUT1_PORT, OUT1_PIN, (cikis1 ? GPIO_PIN_SET : GPIO_PIN_RESET));
    HAL_GPIO_WritePin(OUT2_PORT, OUT2_PIN, (cikis2 ? GPIO_PIN_SET : GPIO_PIN_RESET));
    HAL_GPIO_WritePin(OUT3_PORT, OUT3_PIN, (cikis3 ? GPIO_PIN_SET : GPIO_PIN_RESET));

    /* CPU'yu gereksiz yormamak ve kararlı okuma sağlamak için küçük gecikme */
    HAL_Delay(20);
  }
}

/**
  * @brief GPIO Başlatma Fonksiyonu
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Port Saat Sinyallerini (Clock) Aktif Et */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  /* ÇIKIŞ PİNLERİ: PA8, PA9, PA10 */
  GPIO_InitStruct.Pin = OUT1_PIN | OUT2_PIN | OUT3_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* GİRİŞ PİNLERİ: PC0, PC1, PC2, PC3, PC4, PC5 */
  GPIO_InitStruct.Pin = IN1_PIN | IN2_PIN | IN3_PIN | IN4_PIN | IN5_PIN | IN6_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN; /* Anahtar açıkken lojik 0 garantisi */
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

void SystemClock_Config(void)
{
  /* Varsayılan HSI Saat Ayarı */
}
