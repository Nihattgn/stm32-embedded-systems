# TOBB ETÜ - ELE 362 / BİL 362L Deney 4 Çözümleri ve Laboratuvar Rehberi
## Konu: Zamanlayıcı (Timer) ve Seri Haberleşme (UART/USART) Çevre Birimleri ile Donanımsal & Yazılımsal (Bit-Banging) Veri İletimi

**Ders:** ELE 362 / BİL 362L Mikrodenetleyiciler ve Uygulamaları Laboratuvarı  
**Dönem:** 2026-2027 Güz Dönemi  
**Donanım:** STM32 Nucleo-F091RC Geliştirme Kartı (ARM Cortex-M0+, 48 MHz) & Uygulama Kartı  
**Föy Referansı:** [`Deney4_Timer_ve_UART.pdf`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/01_Deney_Foyleri/Deney4_Timer_ve_UART.pdf)  
**İlgili Ders Slaytları:** D09 (Zamanlayıcılar / Timer Mimarisi), D10 (UART / USART Seri Haberleşme)

---

## 🎯 Deneyin Amacı ve Kritik Kurallar

1. **Seri Haberleşme & Zamanlayıcı Birlikteliği:**
   Bu deneyde iki temel çevre birimi birlikte çalıştırılır:
   - **UART / USART:** Asenkron seri veri paketleme (Start bit, veri bitleri, Parity biti, Stop bit).
   - **Timer:** Veri çerçevesi iletim aralığını (2 saniye) ve yazılımsal veri iletiminde bit aralıklarını (1 ms = 1000 Baud) donanımsal olarak üretmek.
2. **KATI KURAL:** Föy yönergesi gereği **`HAL_Delay()`, `HAL_GetTick()` vb. yazılımsal meşguliyet fonksiyonları KESİNLİKLE KULLANILAMAZ!** Tüm gecikmeler ve periyotlar Timer kesmeleri (`HAL_TIM_PeriodElapsedCallback`) ve UART kesmeleri (`HAL_UART_RxCpltCallback`, `HAL_UART_TxCpltCallback`) ile yönetilmelidir.
3. **Öğrenci Numarası:** `231210088`
   - Basamak dizisi: `[2, 3, 1, 2, 1, 0, 0, 8, 8]` (Toplam 9 basamak)
   - 4 LED üzerinde ikilik tabanda gösterim:
     - `2` $\to$ `0010` (LED2)
     - `3` $\to$ `0011` (LED1, LED2)
     - `1` $\to$ `0001` (LED1)
     - `0` $\to$ `0000` (Tüm LED'ler söner)
     - `8` $\to$ `1000` (LED4)

---

## 📐 UART Çerçevesi ve Frekans/Baud Rate Hesapları

### 1. UART Çerçeve Formatı (Frame Format)
- **Mod:** Asenkron (Asynchronous)
- **Baud Rate:** $1000\text{ bits/second} \implies \text{Bit Süresi } T_{\text{bit}} = \frac{1}{1000} = 1\text{ ms} = 1000\ \mu\text{s}$
- **Parite (Parity):** Çift Eşlik (Even Parity)
- **Donanımsal Akış Kontrolü:** Disable
- **Bit İletim Sırası:** LSB first (En sağdaki bitten başlanarak)
- **Çerçeve Yapısı (Toplam 11 Bit):**
  $$\text{Frame} = [\text{Start: } 0] + [D_0, D_1, D_2, D_3, D_4, D_5, D_6, D_7] + [\text{Even Parity}] + [\text{Stop: } 1]$$

### 2. Timer Zamanlama Hesapları (Sistem Saati $f_{\text{sys}} = 48\text{ MHz}$)
- **2 Saniyelik Gönderim Periyodu (TIM1):**
  $$T = \frac{(PSC + 1) \times (ARR + 1)}{f_{\text{CK\_INT}}} = \frac{(47999 + 1) \times (1999 + 1)}{48\times 10^6\text{ Hz}} = \frac{48000 \times 2000}{48\times 10^6} = 2.0\text{ saniye}$$
  - $PSC = 47999$ ($1\text{ kHz}$ sayaç frekansı, $1\text{ ms}$ adım)
  - $ARR = 1999$ ($2000\text{ adım} = 2\text{ saniye}$)

- **1 ms'lik Bit-Banging Zamanlaması (TIM3 - 1000 Baud için):**
  $$T_{\text{bit}} = \frac{(PSC + 1) \times (ARR + 1)}{f_{\text{CK\_INT}}} = \frac{(47 + 1) \times (999 + 1)}{48\times 10^6\text{ Hz}} = \frac{48 \times 1000}{48\times 10^6} = 1\text{ ms}$$
  - $PSC = 47$ ($1\text{ MHz}$ sayaç frekansı, $1\ \mu\text{s}$ adım)
  - $ARR = 999$ ($1000\ \mu\text{s} = 1\text{ ms}$)

---

## 🔌 Donanım ve Pin Bağlantı Şeması

| Fonksiyon | Nucleo-F091RC Pini | Konnektör / Hedef | Açıklama |
| :--- | :--- | :--- | :--- |
| **Donanımsal TX (USART4)** | `PC10` | Morpho CN7 Pin 1 | 1. Kısım Verici Çıkışı |
| **Yazılımsal TX (GPIO Çıkış)** | `PC10` | Morpho CN7 Pin 1 | 2. Kısım Bit-Banging Çıkışı |
| **Donanımsal RX (USART5)** | `PD2` | Morpho CN7 Pin 4 | 1. ve 2. Kısım Alıcı Girişi |
| **Jumper Bağlantısı** | `PC10` $\longleftrightarrow$ `PD2` | Tek Dişi-Dişi Jumper | TX kanalını doğrudan RX kanalına bağlar |
| **LED 1 (Bit 0)** | `PA8` | Uygulama Kartı J1 Pin 1 | İkilik değerin en anlamsız biti ($2^0$) |
| **LED 2 (Bit 1)** | `PA9` | Uygulama Kartı J1 Pin 2 | İkilik değerin $2^1$ biti |
| **LED 3 (Bit 2)** | `PA10` | Uygulama Kartı J1 Pin 3 | İkilik değerin $2^2$ biti |
| **LED 4 (Bit 3)** | `PB10` | Uygulama Kartı J1 Pin 4 | İkilik değerin en anlamlı biti ($2^3$) |

> [!TIP]
> 1. Kısım ile 2. Kısım arasında `PC10` $\to$ `PD2` jumper kablosunu değiştirmenize gerek yoktur! Her iki kısımda da aynı pinler kullanılmıştır.

---

## 💻 1. Kısım: Donanımsal USART4 (TX) ve USART5 (RX) Kesmeli Haberleşme

### Çalışma Mantığı:
1. `huart4` ve `huart5` çevre birimleri $1000\text{ Baud}$, Asenkron, 8 Data Bit, Even Parity olarak başlatılır.
2. `TIM1` her 2 saniyede bir kesme üreterek `ogrencino[gonderilenindeks]` değerini `HAL_UART_Transmit_IT(&huart4, ...)` ile hatta basar.
3. Alıcı `USART5` kesme modunda bekler (`HAL_UART_Receive_IT(&huart5, &gelenveri, 1)`).
4. Veri geldiğinde `HAL_UART_RxCpltCallback` tetiklenir:
   - Gelen veri `gelenveri` değişkenine yazılır.
   - `ikilikgoster(gelenveri)` çağrılarak 4 LED güncellenir.
   - Sonraki bayt için alıcı kesmesi tekrar kurulur.
5. Live Expressions penceresinde `gelenveri` (okunan değer) ve `gonderilenindeks` canlı izlenir.

**Kaynak Kod:** [`Deney4_Kisim1_USART4_TX_USART5_RX_main.c`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/07_Deney4_Cozumleri_ve_Kodlar/Deney4_Kisim1_USART4_TX_USART5_RX_main.c)

---

## 💻 2. Kısım: Yazılımsal Bit-Banging UART (TX) ve Donanımsal USART5 (RX)

### Çalışma Mantığı:
1. `PC10` pini standart GPIO Output (Push-Pull, High-Speed) olarak ayarlanır. Boşta (Idle) iken hat `HIGH` seviyesindedir.
2. `TIM1` her 2 saniyede bir yeni çerçevenin iletimini tetikler:
   - Sıradaki rakam için 11 bitlik çerçeve dizisi oluşturulur:
     - `bitdizisi[0] = 0` (Start Biti)
     - `bitdizisi[1..8] = (veri >> i) & 1` (LSB'den MSB'ye 8 Veri Biti)
     - `bitdizisi[9] = parity` (Çift Eşlik Biti: 1 sayısı tekse 1, çiftse 0)
     - `bitdizisi[10] = 1` (Stop Biti)
   - `TIM3` ($1\text{ ms}$ periyotlu zamanlayıcı) başlatılır (`HAL_TIM_Base_Start_IT(&htim3)`).
3. `TIM3` kesmesinde her $1\text{ ms}$'de bir sıradaki bit `HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, ...)` ile hatta yazılır.
4. 11 bit tamamlandığında `TIM3` durdurulur ve hat `HIGH` bırakılır.
5. Standart donanımsal `USART5` alıcısı, gelen bitleri donanımsal olarak çözümler, parity doğrulaması yapar ve `HAL_UART_RxCpltCallback` fonksiyonunda LED'lere aktarır.

**Kaynak Kod:** [`Deney4_Kisim2_BitBanging_TX_USART5_RX_main.c`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/07_Deney4_Cozumleri_ve_Kodlar/Deney4_Kisim2_BitBanging_TX_USART5_RX_main.c)

---

## 🌟 Master Seçimli Proje (`Deney4_Master_Secimli_main.c`)

Her iki kısmı tek bir projede çalıştırmak için `#define AKTIF_KISIM` makrosu tanımlanmıştır:
```c
#define AKTIF_KISIM 1  // 1: Donanımsal USART4 TX & USART5 RX
                       // 2: Yazılımsal Bit-Banging TX & USART5 RX
```
Bu makro `1` yapıldığında Kısım 1, `2` yapıldığında Kısım 2 derlenir ve doğrudan çalışır.

**Master Kod:** [`Deney4_Master_Secimli_main.c`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/07_Deney4_Cozumleri_ve_Kodlar/Deney4_Master_Secimli_main.c)

---

## 🔍 Hızlı Test ve Doğrulama Adımları

1. STM32CubeIDE'yi açınız, `LAB4` (veya `LAB4_Kisim1` / `LAB4_Kisim2`) projesini seçiniz.
2. Jumper kablosunun `PC10` ile `PD2` arasında takılı olduğundan emin olunuz.
3. Kodu karta yükleyiniz (`Run` $\to$ `Debug`).
4. **Live Expressions** sekmesine `gelenveri` değişkenini ekleyiniz.
5. Kodu koşturduğunuzda (`F8` / Resume):
   - Her 2 saniyede bir `gelenveri` değişkeninin `2, 3, 1, 2, 1, 0, 0, 8, 8` sırasıyla güncellendiğini,
   - Eşzamanlı olarak LED1..LED4 kombinasyonunun bu sayıları ikilik tabanda doğru yansıttığını gözlemleyiniz.
