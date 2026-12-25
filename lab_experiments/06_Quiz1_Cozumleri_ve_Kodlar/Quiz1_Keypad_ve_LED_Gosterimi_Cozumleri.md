# ELE 362 / BİL 362L - 2026-2027 Güz Quiz 1 Çözümleri ve Uygulama Rehberi

**Ders:** ELE 362 / BİL 362L Mikrodenetleyiciler ve Uygulamaları Laboratuvarı  
**Dönem:** 2026-2027 Güz Dönemi  
**Quiz Tarihi:** 2 Kasım 2026  
**Öğrenci No:** `231210088` (Mohammed Nihad Mahmood)  
**Kaynak Proje:** [`Quiz1_Keypad_ve_5bit_LED_main.c`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/06_Quiz1_Cozumleri_ve_Kodlar/Quiz1_Keypad_ve_5bit_LED_main.c) (Derlenmiş CubeIDE Projesi: `ELE362/Quiz11`)

---

## 📌 İçindekiler
1. [Quiz 1 Soru Tanımı ve İstenen Fonksiyonellik](#1-quiz-1-soru-tanımı-ve-istenen-fonksiyonellik)
2. [Donanım ve Pin Bağlantıları](#2-donanım-ve-pin-bağlantıları)
   - [2.1 4×4 Matris Keypad Bağlantıları (GPIOB & GPIOC)](#21-44-matris-keypad-bağlantıları-gpiob--gpioc)
   - [2.2 5-Bit Binary LED Çıkışları (GPIOA & GPIOB)](#22-5-bit-binary-led-çıkışları-gpioa--gpiob)
3. [Algoritma ve Kod Mimarisi](#3-algoritma-ve-kod-mimarisi)
   - [3.1 Keypad Tarama ve Debounce Fonksiyonu](#31-keypad-tarama-ve-debounce-fonksiyonu)
   - [3.2 5-Bit Binary LED Sürüş Fonksiyonu (`ledgoster`)](#32-5-bit-binary-led-sürüş-fonksiyonu-ledgoster)
   - [3.3 Hesap Makinesi FSM Durum Makinesi](#33-hesap-makinesi-fsm-durum-makinesi)
4. [2. Vize Açısından Kritik Kazanımlar ve Sınav İpuçları](#4-2-vize-açısından-kritik-kazanımlar-ve-sınav-ipuçları)

---

## 1. Quiz 1 Soru Tanımı ve İstenen Fonksiyonellik

Quiz 1, **4×4 Matris Tuş Takımı (Keypad)** ile girilen sayılar üzerinde dört işlem yapabilen ve sonucu **5 adet LED üzerinde binary (ikili)** formatta gösteren mini bir hesap makinesi uygulamasıdır:

1. **Tuş Eşleşmeleri:**
   * `0 – 9`: Sayısal girişler.
   * `A (10)`: Toplama işlemi ($+$).
   * `B (11)`: Çıkarma işlemi ($-$).
   * `C (12)`: Çarpma işlemi ($\times$).
   * `D (13)`: Eşittir işlemi ($=$).
   * `* (14)` ve `# (15)`: Bu uygulamada yoksayılır.
2. **Çalışma Akışı:**
   * Kullanıcı birinci sayıyı (`num1`) girer $\rightarrow$ Değer hemen 5-bit LED'de gösterilir.
   * Kullanıcı işlem tuşuna (`A`, `B` veya `C`) basar $\rightarrow$ Sistem işlem moduna geçer (`state = 1`).
   * Kullanıcı ikinci sayıyı (`num2`) girer $\rightarrow$ İşlem gerçekleştirilir ve sonuç (`result`) anında hesaplanarak 5-bit LED'e yansıtılır.
   * Kullanıcı `D` tuşuna basarsa son işlemi tekrar teyit eder.
3. **Doyum (Saturation) Kuralı:**
   * 5 adet LED ile gösterilebilecek en büyük sayı $2^5 - 1 = 31$'dir.
   * Eğer sonuç $> 31$ çıkarsa sonuç **31**'e sabitlenir (`result = 31`).
   * Eğer sonuç negatif çıkarsa ($< 0$) sonuç **0**'a sabitlenir (`result = 0`).

---

## 2. Donanım ve Pin Bağlantıları

### 2.1 4×4 Matris Keypad Bağlantıları

| Keypad Hattı | STM32 Pini | Modu | Açıklama |
| :--- | :--- | :--- | :--- |
| **Satır 1 (Row 1)** | `GPIOB Pin 0` | Output Push-Pull | Tarama için aktif 1 yapılır |
| **Satır 2 (Row 2)** | `GPIOB Pin 1` | Output Push-Pull | Tarama için aktif 1 yapılır |
| **Satır 3 (Row 3)** | `GPIOB Pin 2` | Output Push-Pull | Tarama için aktif 1 yapılır |
| **Satır 4 (Row 4)** | `GPIOB Pin 3` | Output Push-Pull | Tarama için aktif 1 yapılır |
| **Sütun 1 (Col 1)** | `GPIOC Pin 0` | Input Pull-Down | Okuma hattı (1, 4, 7, *) |
| **Sütun 2 (Col 2)** | `GPIOC Pin 1` | Input Pull-Down | Okuma hattı (2, 5, 8, 0) |
| **Sütun 3 (Col 3)** | `GPIOC Pin 2` | Input Pull-Down | Okuma hattı (3, 6, 9, #) |
| **Sütun 4 (Col 4)** | `GPIOC Pin 3` | Input Pull-Down | Okuma hattı (A, B, C, D) |

### 2.2 5-Bit Binary LED Çıkışları

| LED Ağırlığı | Bit Pozisyonu | STM32 Pini | Maske |
| :--- | :--- | :--- | :--- |
| **LED 1 (LSB)** | Bit 0 ($2^0 = 1$) | `GPIOA Pin 8` | `val & 0x01` |
| **LED 2** | Bit 1 ($2^1 = 2$) | `GPIOA Pin 9` | `val & 0x02` |
| **LED 3** | Bit 2 ($2^2 = 4$) | `GPIOA Pin 10` | `val & 0x04` |
| **LED 4** | Bit 3 ($2^3 = 8$) | `GPIOB Pin 10` | `val & 0x08` |
| **LED 5 (MSB)** | Bit 4 ($2^4 = 16$) | `GPIOB Pin 11` | `val & 0x10` |

---

## 3. Algoritma ve Kod Mimarisi

### 3.1 Keypad Tarama ve Debounce Fonksiyonu

Her satır sırayla 1 yapılır, kısa bir gecikme sonrası (`for (volatile int i = 0; i < 500; i++);`) sütun pinleri okunur:

```c
uint8_t keypadoku(void)
{
  uint8_t key = 0xFF;
  // 1. Bir tuşa basılana kadar bekle
  while ((key = keypadtara()) == 0xFF);
  
  // 2. Basma arkı için debouncing (25 ms)
  HAL_Delay(25);
  
  // 3. Tuş bırakılana kadar bekle
  while (keypadtara() != 0xFF);
  
  // 4. Bırakma arkı için debouncing (25 ms)
  HAL_Delay(25);
  
  return key;
}
```

### 3.2 5-Bit Binary LED Sürüş Fonksiyonu (`ledgoster`)

```c
void ledgoster(uint8_t val)
{
  if (val > 31) val = 31;

  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8,  (val & 1)  ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9,  (val & 2)  ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, (val & 4)  ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, (val & 8)  ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, (val & 16) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
```

### 3.3 Hesap Makinesi FSM Durum Makinesi

```c
int state = 0;
int num1 = 0, num2 = 0, op = 0, result = 0;

while (1)
{
  uint8_t key = keypadoku();
  if (key == 14 || key == 15) continue; // * ve # etkisiz

  if (key <= 9) { // Sayı basıldı
    if (state == 0) {
      num1 = key;
      ledgoster((uint8_t)num1);
    } else if (state == 1) {
      num2 = key;
      if (op == 10)      result = num1 + num2;
      else if (op == 11) result = num1 - num2;
      else if (op == 12) result = num1 * num2;

      // 0-31 aralığına doyurma
      if (result > 31) result = 31;
      if (result < 0)  result = 0;

      ledgoster((uint8_t)result);
      num1 = result;
      state = 0; // Bir sonraki işlem için hazır
    }
  }
  else if (key >= 10 && key <= 12) { // İşlem tuşu (A=10, B=11, C=12)
    op = key;
    state = 1;
  }
  else if (key == 13) { // D (Eşittir)
    // Mevcut işlemi tekrarla
    if (state == 1) {
      if (op == 10)      result = num1 + num2;
      else if (op == 11) result = num1 - num2;
      else if (op == 12) result = num1 * num2;

      if (result > 31) result = 31;
      if (result < 0)  result = 0;

      ledgoster((uint8_t)result);
      num1 = result;
      state = 0;
    }
  }
}
```

---

## 4. 2. Vize Açısından Kritik Kazanımlar ve Sınav İpuçları

1. **Pull-Down Giriş Pini ve Tuş Algılama:** Keypad okumalarında boşta olan pinlerin dalgalanmaması için sütun pinleri mutlaka **Pull-Down** seçilir. Satıra 1 (HIGH) verildiğinde, basılan tuşun sütunu 1'e yükselir.
2. **Debouncing Zamanlaması:** Mekanik tuşlar basıldığında ve bırakıldığında $5 - 20\text{ ms}$ boyunca mikro arklar oluşturur. İki aşamalı `HAL_Delay(25)` kuralı sınav sorularında tam puan kriteridir.
3. **Bit Maskeleme (`&`):** Bir değişkenin belirli bir bitini test etmek için `(val & (1 << n))` kalıbı kullanılır. Dr. Ertan Kazıklı'nın 2. Vize sınavında C kod yazma sorularında bu operatörün doğru kullanımı beklenir.
