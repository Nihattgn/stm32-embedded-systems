# TOBB ETÜ - ELE 362 / BİL 362L Deney 2 Çözümleri ve Laboratuvar Rehberi
## Konu: 4x4 Matris Tuş Takımı (Keypad), İkilik LED Gösterimi ve Şifreli Kilit Sistemi

**Ders:** ELE 362 / BİL 362L Mikrodenetleyiciler ve Uygulamaları Laboratuvarı  
**Dönem:** 2026-2027 Güz Dönemi  
**Donanım:** STM32 Nucleo-F091RC & Uygulama Kartı  
**Föy Referansı:** [`Deney2.pdf`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/01_Deney_Foyleri/Deney2.pdf)

---

## 🎯 Deneyin Amacı ve Donanım Bağlantıları

1. **4x4 Tuş Takımı (Keypad) Tarama Mantığı:**
   - **Sütunlar (Çıkış):** `RB0, RB1, RB2, RB3` $\rightarrow$ Mikrodenetleyiciden sırayla lojik `1` uygulanır.
   - **Satırlar (Giriş):** `RB4, RB5, RB6, RB7` $\rightarrow$ Pull-down dirençleri ile boşta `0` seviyesindedir. Bir tuşa basıldığında ilgili satır `1` seviyesine çıkar.

| Sütun Aktifken | RB4 (`1` ise) | RB5 (`1` ise) | RB6 (`1` ise) | RB7 (`1` ise) |
| :---: | :---: | :---: | :---: | :---: |
| **RB0 = 1** | **Tuş 1** | **Tuş 4** | **Tuş 7** | **Tuş \*** |
| **RB1 = 1** | **Tuş 2** | **Tuş 5** | **Tuş 8** | **Tuş 0** |
| **RB2 = 1** | **Tuş 3** | **Tuş 6** | **Tuş 9** | **Tuş #** |
| **RB3 = 1** | **Tuş A** | **Tuş B** | **Tuş C** | **Tuş D** |

2. **LED Bağlantıları:**
   - 4 bit ikilik gösterim LED'leri: `PC0, PC1, PC2, PC3` (veya `PA4, PA5, PA6, PA7`).
   - Durum LED'leri: Doğru Şifre LED'i (Yeşil), Yanlış Şifre LED'i (Kırmızı).

---

## 💻 1. Kısım: Tuş Değerini İkilik Tabanda ve Süresince LED'lerde Gösterme

### Çalışma Prensibi:
- Tuşa basılıp çekildiğinde basılan rakam ($0 - 9$) tespit edilir.
- Değerin 4-bitlik ikili açılımı (`sayi & 0x0F`) LED'lere yazılır.
- LED'ler **basılan değer kadar saniye** boyunca yanık tutulur ve ardından söndürülür (Örneğin 5 tuşuna basıldıysa `0101_2` 5 saniye yanar).

```c
#include "stm32f0xx.h"

// Basit gecikme fonksiyonu (yaklaşık 1 ms @ 48 MHz)
void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms * 4000; i++) {
        __NOP();
    }
}

// 1 saniye gecikme
void delay_s(uint32_t s) {
    for (uint32_t i = 0; i < s; i++) {
        delay_ms(1000);
    }
}

void GPIO_Init_Kisim1(void) {
    // GPIOB ve GPIOC saat sinyallerini aktif et
    RCC->AHBENR |= (RCC_AHBENR_GPIOBEN | RCC_AHBENR_GPIOCEN);

    // RB0-RB3: Çıkış (01), RB4-RB7: Giriş (00)
    GPIOB->MODER &= ~0x0000FFFF;  // RB0-RB7 temizle
    GPIOB->MODER |=  0x00000055;  // RB0-RB3 Çıkış (01010101_2)

    // RB4-RB7 Pull-down direnci (10)
    GPIOB->PUPDR &= ~0x0000FF00;
    GPIOB->PUPDR |=  0x0000AA00;  // 10101010_2

    // PC0-PC3: 4 adet LED Çıkışı (01)
    GPIOC->MODER &= ~0x000000FF;
    GPIOC->MODER |=  0x00000055;  // PC0-PC3 Çıkış
    GPIOC->ODR &= ~0x000F;        // Başlangıçta LED'ler sönük
}

// Tuş takımını tarayan ve basılan tuşun değerini döndüren fonksiyon (-1: tuş yok)
int8_t Keypad_Scan(void) {
    // Sütun 1: RB0=1
    GPIOB->ODR = (GPIOB->ODR & ~0x0F) | 0x01;
    delay_ms(2);
    if (GPIOB->IDR & (1 << 4)) return 1;
    if (GPIOB->IDR & (1 << 5)) return 4;
    if (GPIOB->IDR & (1 << 6)) return 7;
    if (GPIOB->IDR & (1 << 7)) return 10; // * tuşu

    // Sütun 2: RB1=1
    GPIOB->ODR = (GPIOB->ODR & ~0x0F) | 0x02;
    delay_ms(2);
    if (GPIOB->IDR & (1 << 4)) return 2;
    if (GPIOB->IDR & (1 << 5)) return 5;
    if (GPIOB->IDR & (1 << 6)) return 8;
    if (GPIOB->IDR & (1 << 7)) return 0; // 0 tuşu

    // Sütun 3: RB2=1
    GPIOB->ODR = (GPIOB->ODR & ~0x0F) | 0x04;
    delay_ms(2);
    if (GPIOB->IDR & (1 << 4)) return 3;
    if (GPIOB->IDR & (1 << 5)) return 6;
    if (GPIOB->IDR & (1 << 6)) return 9;
    if (GPIOB->IDR & (1 << 7)) return 11; // # tuşu

    return -1; // Tuşa basılmadı
}

// Tuşun bırakılmasını bekleyen fonksiyon (Debounce korumalı)
void Keypad_Wait_Release(void) {
    while (1) {
        GPIOB->ODR |= 0x0F; // Tüm sütunları 1 yap
        delay_ms(2);
        if ((GPIOB->IDR & 0xF0) == 0) break; // Tüm satırlar 0 ise bırakıldı
    }
    delay_ms(20); // Debounce
}

int main(void) {
    GPIO_Init_Kisim1();

    while (1) {
        int8_t tus = Keypad_Scan();
        if (tus >= 0 && tus <= 9) {
            Keypad_Wait_Release(); // Tuşun çekilmesini bekle

            // Sayıyı 4 LED'e ikilik olarak aktar
            GPIOC->ODR = (GPIOC->ODR & ~0x000F) | (tus & 0x0F);

            // Basılan değer kadar saniye bekle
            if (tus > 0) {
                delay_s(tus);
            } else {
                delay_ms(500); // 0 için kısa gösterim
            }

            // LED'leri söndür
            GPIOC->ODR &= ~0x000F;
        }
    }
}
```

---

## 🔐 2. Kısım: Akıllı Şifreli Kilit ve Şifre Güncelleme Sistemi

### Algoritma Akışı:
1. Başlangıç şifresi `1, 2, 3` olarak tanımlanır.
2. Cihaz `*` tuşuna basılmasını bekler. `*` basıldığında girdi tamponu sıfırlanır.
3. Kullanıcı tuşlara basıp çektikçe girilen rakamlar diziye kaydedilir.
4. `#` tuşuna basıldığında girilen rakam sayısı kontrol edilir:
   - **3 Rakam Girildiyse (Şifre Test Modu):**
     - Girilen 3 rakam mevcut şifreyle karşılaştırılır.
     - **Doğruysa:** Yeşil LED yakılır (Kilit açıldı).
     - **Yanlışsa:** Kırmızı LED **10 saniye boyunca** yakılır ve beklenir.
   - **6 Rakam Girildiyse (Şifre Güncelleme Modu):**
     - İlk 3 rakam mevcut şifre ile doğrulanır.
     - Doğruysa sonraki 3 rakam yeni şifre olarak atanır. Yeşil LED 2 saniye yanıp söner.
     - Yanlışsa kırmızı LED 10 saniye yanar.
   - **3 veya 6 haricinde basıldıysa:** Hiçbir işlem yapılmaz, giriş iptal edilir.

```c
#include "stm32f0xx.h"
#include <stdbool.h>

#define MAX_BUFFER 10

uint8_t sifre[3] = {1, 2, 3}; // Varsayılan fabrika şifresi
uint8_t input_buffer[MAX_BUFFER];
uint8_t input_count = 0;
bool yildiz_basildi = false;

// Kırmızı LED: PC4 (Yanlış), Yeşil LED: PC5 (Doğru)
void Status_LED_Init(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
    GPIOC->MODER &= ~((3 << (4*2)) | (3 << (5*2)));
    GPIOC->MODER |=  ((1 << (4*2)) | (1 << (5*2))); // PC4, PC5 çıkış
    GPIOC->ODR &= ~((1 << 4) | (1 << 5));           // Başlangıçta sönük
}

int main(void) {
    GPIO_Init_Kisim1();
    Status_LED_Init();

    while (1) {
        int8_t key = Keypad_Scan();
        if (key != -1) {
            Keypad_Wait_Release();

            if (key == 10) { // '*' tuşuna basıldı: Başlangıç
                yildiz_basildi = true;
                input_count = 0;
                GPIOC->ODR &= ~((1 << 4) | (1 << 5)); // LED'leri sıfırla
            }
            else if (key == 11 && yildiz_basildi) { // '#' tuşuna basıldı: Bitir ve Değerlendir
                yildiz_basildi = false;

                if (input_count == 3) {
                    // ŞİFRE TEST MODU
                    if (input_buffer[0] == sifre[0] &&
                        input_buffer[1] == sifre[1] &&
                        input_buffer[2] == sifre[2]) {
                        // ŞİFRE DOĞRU
                        GPIOC->ODR |= (1 << 5); // Yeşil LED Aç
                        delay_s(3);
                        GPIOC->ODR &= ~(1 << 5);
                    } else {
                        // ŞİFRE YANLIŞ
                        GPIOC->ODR |= (1 << 4); // Kırmızı LED Aç
                        delay_s(10);            // 10 saniye bekle
                        GPIOC->ODR &= ~(1 << 4);
                    }
                }
                else if (input_count == 6) {
                    // ŞİFRE GÜNCELLEME MODU (* eski1 eski2 eski3 yeni1 yeni2 yeni3 #)
                    if (input_buffer[0] == sifre[0] &&
                        input_buffer[1] == sifre[1] &&
                        input_buffer[2] == sifre[2]) {
                        // Eski şifre doğru -> Yeni şifreyi kaydet
                        sifre[0] = input_buffer[3];
                        sifre[1] = input_buffer[4];
                        sifre[2] = input_buffer[5];

                        // Başarılı güncelleme: Yeşil LED 2 kez yanıp sönsün
                        for (int k = 0; k < 2; k++) {
                            GPIOC->ODR |= (1 << 5);
                            delay_ms(500);
                            GPIOC->ODR &= ~(1 << 5);
                            delay_ms(500);
                        }
                    } else {
                        // Eski şifre yanlış -> Hata
                        GPIOC->ODR |= (1 << 4);
                        delay_s(10);
                        GPIOC->ODR &= ~(1 << 4);
                    }
                }
                // 3 veya 6 rakam dışında girildiyse işlem yapma
                input_count = 0;
            }
            else if (yildiz_basildi && key >= 0 && key <= 9) {
                // Rakam tuşuna basıldı, tampona ekle
                if (input_count < MAX_BUFFER) {
                    input_buffer[input_count++] = (uint8_t)key;
                }
            }
        }
    }
}
```

---

## 💡 Sınavlarda Çıkabilecek Deney 2 Tip Sorular

1. **Soru (Tarama Mantığı):** Matris tuş takımında aynı anda birden fazla tuşa basıldığında mikrodenetleyicinin hatalı okuma yapmasını engellemek için hangi yöntem kullanılır? (Tuş bırakma bekleme `Keypad_Wait_Release`, yazılımsal debounce, diyot izolasyonu).
2. **Soru (Yazmaç Yapılandırması):** RB0-RB3 pinlerinin Push-Pull çıkış, RB4-RB7 pinlerinin ise Dahili Pull-Down giriş olarak ayarlanması için `GPIOB->MODER` ve `GPIOB->PUPDR` yazmaçlarına yazılması gereken 32-bitlik onaltılık (hex) değerleri hesaplayınız.
   - `MODER`: RB0-RB3 için `01` $\rightarrow$ `0x00000055`, RB4-RB7 için `00` $\implies `0x00000055`$.
   - `PUPDR`: RB4-RB7 için `10` (Pull-Down) $\rightarrow$ Bit 8-15: `10 10 10 10_2 = 0xAA` $\implies `0x0000AA00`$.
