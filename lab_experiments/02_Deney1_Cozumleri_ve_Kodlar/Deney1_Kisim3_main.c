/**
  ******************************************************************************
  * @file           : Deney1_Kisim3_main.c
  * @brief          : ELE 362 / BIL 326L - Güz 2026-2027 Deney 1 (3. Kısım) Çözümü
  * @author         : TOBB ETÜ ELE 362 Laboratuvarı
  * @description    : 6 Giriş (İki adet 3-bit İkinin Tümleyeni / Two's Complement Sayı).
  *                   - Değer aralığı: -4 ile +3 arası (000=0, 001=1, 010=2, 011=3, 100=-4, 101=-3, 110=-2, 111=-1)
  *                   - Sayı 1 > Sayı 2 : Çıkış 1 = 1, Çıkış 2 = 0, Çıkış 3 = 0
  *                   - Sayı 1 < Sayı 2 : Çıkış 1 = 0, Çıkış 2 = 1, Çıkış 3 = 0
  *                   - Sayı 1 == Sayı 2: Çıkış 1 = 0, Çıkış 2 = 0, Çıkış 3 = 1
  *                   - Değişkenler Live Expressions üzerinde izlenecektir.
  ******************************************************************************
  */

#include "main.h"

/* ========================================================================== */
/* PIN VE PORT TANIMLAMALARI (NUCLEO-F091RC & UYGULAMA KARTI BAĞLANTILARI)    */
/* ========================================================================== */
/* GİRİŞLER: 6 Adet Anahtar (Switch)                                          */
/* Sayı 1 (3-bit İkinin Tümleyeni): Giriş 1 (Bit 0), Giriş 2 (Bit 1), Giriş 3 (İşaret Biti, Bit 2) */
#define IN1_PORT    GPIOC
#define IN1_PIN     GPIO_PIN_0
#define IN2_PORT    GPIOC
#define IN2_PIN     GPIO_PIN_1
#define IN3_PORT    GPIOC
#define IN3_PIN     GPIO_PIN_2

/* Sayı 2 (3-bit İkinin Tümleyeni): Giriş 4 (Bit 0), Giriş 5 (Bit 1), Giriş 6 (İşaret Biti, Bit 2) */
#define IN4_PORT    GPIOC
#define IN4_PIN     GPIO_PIN_3
#define IN5_PORT    GPIOC
#define IN5_PIN     GPIO_PIN_4
#define IN6_PORT    GPIOC
#define IN6_PIN     GPIO_PIN_5

/* ÇIKIŞLAR: 3 Adet LED                                                       */
#define OUT1_PORT   GPIOA
#define OUT1_PIN    GPIO_PIN_8    /* Çıkış 1: Sayı 1 > Sayı 2 LED'i */
#define OUT2_PORT   GPIOA
#define OUT2_PIN    GPIO_PIN_9    /* Çıkış 2: Sayı 2 > Sayı 1 LED'i */
#define OUT3_PORT   GPIOA
#define OUT3_PIN    GPIO_PIN_10   /* Çıkış 3: Sayı 1 == Sayı 2 LED'i */

/* ========================================================================== */
/* GLOBAL DEĞİŞKENLER (Live Expressions ile anlık gözlemlemek için)           */
/* Föy Notu: Değişkenler kesinlikle uint8_t veya uint32_t türünde olmalıdır. */
/* ========================================================================== */
volatile uint8_t sayi1 = 0;       /* 3-bit ikinin tümleyeni Sayı 1 (0b000 - 0b111) */
volatile uint8_t sayi2 = 0;       /* 3-bit ikinin tümleyeni Sayı 2 (0b000 - 0b111) */

volatile uint8_t cikis1 = 0;      /* Sayı 1 > Sayı 2 (PA8 LED'i) */
volatile uint8_t cikis2 = 0;      /* Sayı 2 > Sayı 1 (PA9 LED'i) */
volatile uint8_t cikis3 = 0;      /* Sayı 1 == Sayı 2 (PA10 LED'i) */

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

  while (1)
  {
    /* 1. ADIM: 6 giriş anahtarını oku */
    uint8_t g1 = (HAL_GPIO_ReadPin(IN1_PORT, IN1_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g2 = (HAL_GPIO_ReadPin(IN2_PORT, IN2_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g3 = (HAL_GPIO_ReadPin(IN3_PORT, IN3_PIN) == GPIO_PIN_SET) ? 1 : 0;

    uint8_t g4 = (HAL_GPIO_ReadPin(IN4_PORT, IN4_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g5 = (HAL_GPIO_ReadPin(IN5_PORT, IN5_PIN) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t g6 = (HAL_GPIO_ReadPin(IN6_PORT, IN6_PIN) == GPIO_PIN_SET) ? 1 : 0;

    /* 2. ADIM: D02 mantıksal bit kaydırma ve veya işlemleriyle sayıları oluştur */
    /* Giriş 1..3: Sayı 1 (g1=bit0, g2=bit1, g3=işaret biti/bit2) */
    sayi1 = (uint8_t)((g3 << 2) | (g2 << 1) | (g1 << 0));

    /* Giriş 4..6: Sayı 2 (g4=bit0, g5=bit1, g6=işaret biti/bit2) */
    sayi2 = (uint8_t)((g6 << 2) | (g5 << 1) | (g4 << 0));

    /* 3. ADIM: İkinin Tümleyeni Karşılaştırması (TAMAMI D02 BİT DÜZEYİ İŞLEMLERİ) */
    /* 3-bit İkinin tümleyeni değer tablosu:
     * 000 =  0 | 001 = +1 | 010 = +2 | 011 = +3 (en büyük pozitif)
     * 100 = -4 | 101 = -3 | 110 = -2 | 111 = -1 (en büyük negatif)
     *
     * Mantıksal Kural:
     * - 2. bitler (MSB) işaret bitidir (1: negatif, 0: pozitif veya sıfır).
     * - İşaretler farklıysa (biri pozitif, biri negatif): İşaret biti 0 olan daima büyüktür!
     * - İşaretler aynıysa (ikisi de pozitif veya ikisi de negatif):
     *   Negatiflerde de 100 (-4) < 101 (-3) < 110 (-2) < 111 (-1) olduğundan ikilik sıra korunur!
     *   Dolayısıyla normal büyüklük karşılaştırması aynen geçerlidir!
     */
    uint8_t sign1 = (uint8_t)((sayi1 >> 2) & 0x01);
    uint8_t sign2 = (uint8_t)((sayi2 >> 2) & 0x01);

    if (sayi1 == sayi2)
    {
      cikis1 = 0;
      cikis2 = 0;
      cikis3 = 1; /* İki sayı birbirine eşit */
    }
    else if (sign1 != sign2)
    {
      /* İşaretler farklı: İşaret biti 0 olan (pozitif sayı) büyüktür */
      if (sign1 == 0)
      {
        cikis1 = 1; /* Sayı 1 pozitif, Sayı 2 negatif -> Sayı 1 büyük */
        cikis2 = 0;
        cikis3 = 0;
      }
      else
      {
        cikis1 = 0;
        cikis2 = 1; /* Sayı 1 negatif, Sayı 2 pozitif -> Sayı 2 büyük */
        cikis3 = 0;
      }
    }
    else
    {
      /* İşaretler aynı: İkilik sayısal büyüklük sırası ikinin tümleyeninde de geçerlidir */
      if (sayi1 > sayi2)
      {
        cikis1 = 1;
        cikis2 = 0;
        cikis3 = 0;
      }
      else
      {
        cikis1 = 0;
        cikis2 = 1;
        cikis3 = 0;
      }
    }

    /* 4. ADIM: Sonucu Çıkış LED'lerine yaz */
    HAL_GPIO_WritePin(OUT1_PORT, OUT1_PIN, (cikis1 ? GPIO_PIN_SET : GPIO_PIN_RESET));
    HAL_GPIO_WritePin(OUT2_PORT, OUT2_PIN, (cikis2 ? GPIO_PIN_SET : GPIO_PIN_RESET));
    HAL_GPIO_WritePin(OUT3_PORT, OUT3_PIN, (cikis3 ? GPIO_PIN_SET : GPIO_PIN_RESET));

    HAL_Delay(20);
  }
}

/**
  * @brief GPIO Başlatma Fonksiyonu
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  /* Çıkışlar 1, 2, 3: PA8, PA9, PA10 */
  GPIO_InitStruct.Pin = OUT1_PIN | OUT2_PIN | OUT3_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* Girişler: PC0 - PC5 */
  GPIO_InitStruct.Pin = IN1_PIN | IN2_PIN | IN3_PIN | IN4_PIN | IN5_PIN | IN6_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

void SystemClock_Config(void)
{
  /* Varsayılan Saat */
}
