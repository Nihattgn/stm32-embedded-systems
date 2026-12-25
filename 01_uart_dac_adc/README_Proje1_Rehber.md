# Proje 1: UART, DAC ve Donanımsal Tetiklemeli ADC Teknik Kılavuzu

**Ders:** TOBB ETÜ ELE 362 / BİL 326 - Güz 2026-2027  
**Bileşen:** Proje 1 (50 Puan)  
**Hedef Kart:** STM32 Nucleo-F091RC  

---

## 1. Çakışmasız Kalıcı Jumper Bağlantı Tablosu

Nucleo-F091RC kartında `PA2/PA3` (`USART2`) hatları ST-LINK sanal seri portuna bağlı olduğu ve Proje 2 asansör devresi (`A0`, `A1`, `D2–D9`, `D11`, `D12`) aynı kartta sökülmeden kalabileceği için tüm atamalar boş pinlerden seçilmiştir. Yalnızca **2 adet jumper kablo** yeterlidir:

| Sinyal Adı | Çıkış Pini (Kaynak) | Giriş Pini (Hedef) | Açıklama |
| :--- | :--- | :--- | :--- |
| **UART Loopback** | **`D10`** (`PB6` - `USART1 TX`, `AF0`) | **`A4`** (`PC1` - `USART6 RX`, `AF2`) | `TIM14` ile her 2 saniyede bir gönderilen sayaç baytını `USART6` kesmesine iletir. |
| **Analog Gerilim** | **`A2`** (`PA4` - `DAC_OUT1`) | **`A3`** (`PB0` - `ADC_IN8`) | 12-bit DAC gerilimini (`1V / 2V / 3V`) 8-bit ADC girişine besler. |
| **Mavi Buton** | **`PC13`** (Dahili `EXTI13`) | - | `1 -> 0` düşen kenar kesmesinde sayacı `+75` artırır (`TIM7` 150 ms donanımsal kilit ile). |

> **Not:** Tüm sinyaller aynı Nucleo kartı üzerinde çalıştığı için ekstra toprak (`GND`) kablosuna gerek yoktur. Ayrıca Proje 1 kodunda `HAL_Delay()` veya `HAL_GetTick()` kesinlikle kullanılmamıştır; buton ark koruması da dahil tüm zamanlamalar donanımsal zamanlayıcılarla yapılmıştır.

---

## 2. Zamanlayıcı ve Çevre Birimi Mimarisi (`48 MHz`)

1. **TIM2 (Sayaç Zamanlayıcısı — 5.0 Saniye):**
   * `PSC = 47999` → `1 kHz` (`1 ms`), `ARR = 4999` → **`5000 ms` (`5.0 s`)**.
   * Kesmede `sayacartir(50U)` çağrısı ile sayacı `+50` artırır.
2. **PC13 Mavi Buton (`EXTI4_15_IRQn`) + TIM7 (150 ms Donanımsal Ark Koruması):**
   * Pin `1`'den `0`'a geçtiğinde `butonkilit == 0` ise sayacı `+75` artırır ve `TIM7`'yi (`PSC = 47999`, `ARR = 149` → `150 ms`) tek seferlik başlatır; `TIM7` kesmesi dolduğunda kilidi açar.
3. **Modulo 255 Kuralı:**
   * `toplam <= 255` ise `sayac = toplam`; `toplam > 255` ise `sayac = toplam % 255`.
   * İki kesme (`TIM2` ve `EXTI13`) arasında yarış koşulunu önlemek için `sayacartir()` atomik `PRIMASK` korumalı blok içinde çalışır.
4. **TIM14 (UART İletim Zamanlayıcısı — 2.0 Saniye):**
   * `PSC = 47999`, `ARR = 1999` → **`2000 ms` (`2.0 s`)**.
   * Her 2 saniyede bir güncel `sayac` değerini `USART1 (PB6 / D10)` üzerinden kesmeli TX (`HAL_UART_Transmit_IT`) ile gönderir; `USART6 (PC1 / A4)` kesmeyle okuyup `gelenveri` içine yazar.
5. **12-bit DAC (`PA4 / A2`, $V_{ref}^- = 0\text{ V}$, $V_{ref}^+ = 3.3\text{ V}$):**
   * `0 <= gelenveri <= 100` → **1.0 V** (`dacdegeri = 1241`)
   * `101 <= gelenveri <= 200` → **2.0 V** (`dacdegeri = 2482`)
   * `gelenveri > 200` → **3.0 V** (`dacdegeri = 3723`)
6. **TIM3 TRGO Donanımsal Tetiklemeli 8-bit ADC (`PB0 / A3`, `ADC_CHANNEL_8`, 0.5 Saniye):**
   * ADC Saati: `ADC_CLOCK_SYNC_PCLK_DIV4` (`12 MHz`), başlangıçta `HAL_ADCEx_Calibration_Start(&hadc)` çalıştırılır.
   * `TIM3` (`PSC = 47999`, `ARR = 499`) her `0.5 s`'de `TIM_TRGO_UPDATE` darbesi üreterek ADC dönüşümünü CPU beklemeden donanımsal olarak tetikler ve sonucu `adcdegeri` içine yazar.

---

## 3. Beklenen ADC Değerleri ve Hata Payı

8-bit çözünürlükte ($2^8 - 1 = 255$) teorik dijital karşılıklar $\text{round}((V_{\text{giriş}} / 3.3) \times 255)$ formülüyle hesaplanır:

| `gelenveri` Aralığı | DAC Hedef Gerilimi | 12-bit DAC Kodu | Teorik 8-bit ADC | Hex | Beklenen Gerçek Okuma |
| :---: | :---: | :---: | :---: | :---: | :---: |
| `0 – 100` | `1.0 V` | `1241` | **`77`** ($77.27$) | `0x4D` | `76 – 78` |
| `101 – 200` | `2.0 V` | `2482` | **`155`** ($154.55$) | `0x9B` | `154 – 156` |
| `> 200` | `3.0 V` | `3723` | **`232`** ($231.82$) | `0xE8` | `230 – 233` |

$\pm 1\text{ LSB}$ kuantalama belirsizliği ve Nucleo USB beslemesi (`3.3 V`) üzerindeki $\pm 20\text{ mV}$'luk tolerans nedeniyle canlı okumada teorik değerin $\pm 1\text{–}2$ birim etrafında değer görülmesi doğaldır.

---

## 4. STM32CubeIDE İçe Aktarma ve Live Expressions Kurulumu

1. STM32CubeIDE içinde **File → Open Projects from File System...** → `06_Projeler/STM32_Proje_Kodlari/project1_adh` klasörünü seçip **Finish** deyin.
2. Projeyi **Build (`Ctrl+B`)** ile derleyin ve **Debug (`F11`)** ile karta yükleyin.
3. **Live Expressions** penceresine şu 4 global değişkeni ekleyin:
   * `sayac`
   * `gelenveri`
   * `dacdegeri`
   * `adcdegeri`
4. **Resume (`F8`)** ile çalıştırıp 5 sn `+50`, `PC13` `+75`, `>255` modulo `255` ve `77 / 155 / 232` geçişlerini canlı izleyin.
