# TOBB ETÜ - ELE 362 / BİL 362L Deney 3 Çözümleri ve Laboratuvar Rehberi
## Konu: Zamanlayıcı (Timer) Çevre Birimleri, Frekans/Darbe Hesapları ve PWM / Input Capture Uygulamaları

**Ders:** ELE 362 / BİL 362L Mikrodenetleyiciler ve Uygulamaları Laboratuvarı  
**Dönem:** 2026-2027 Güz Dönemi  
**Donanım:** STM32 Nucleo-F091RC Geliştirme Kartı (ARM Cortex-M0+) & Uygulama Kartı  
**Föy Referansı:** [`Deney_03_Zamanlayicilar_Timer_ve_PWM.pdf`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/01_Deney_Foyleri/Deney3_Zamanlayicilar_Timer_ve_PWM.pdf)  
**İlgili Ders Slaytları:** D08 (HAL Kesmeler), D09 (Zamanlayıcılar, PWM ve Input Capture)

---

## 🎯 Deneyin Amacı ve Kritik Kurallar

1. **Zamanlayıcıların (Timer) Temel Prensibi:**
   İşlemciyi `for` döngüleriyle veya `HAL_Delay()` gibi yazılımsal fonksiyonlarla meşgul etmek yerine; saat frekansını `PSC` (Prescaler) ile bölüp `CNT` (Counter) sayacı ve `ARR` (Auto-Reload) yazmacı ile donanımsal zamanlama üretmektir.
2. **KATI KURAL:** Föy yönergesi gereği **`HAL_Delay()` vb. fonksiyonlar kesinlikle KULLANILAMAZ!** Tüm gecikmeler ve periyotlar Timer kesmeleri (`PeriodElapsedCallback`, `PulseFinishedCallback`, `IC_CaptureCallback`) ile yönetilmelidir.
3. **Register Boyut Kuralları:** `PSC`, `ARR` ve `CCR` yazmaçları STM32F091RC'de genel amaçlı timer'lar için 16-bittir (Maksimum $65535$).

---

## 📐 Altın Formüller ve Frekans Hesap Tablosu

Saat frekansı varsayılan Nucleo iç saati için $f_{\text{CK\_INT}} = 8\text{ MHz}$ (veya sistem PLL ile $48\text{ MHz}$):

$$\text{Sayaç Frekansı: } f_{\text{CNT}} = \frac{f_{\text{CK\_INT}}}{PSC + 1}$$

$$\text{Sayaç Adım Periyodu: } T_{\text{CNT}} = \frac{PSC + 1}{f_{\text{CK\_INT}}}$$

$$\text{Taşma / Kesme Periyodu (Overflow): } T_{\text{overflow}} = \frac{(PSC + 1) \times (ARR + 1)}{f_{\text{CK\_INT}}}$$

$$\text{PWM Frekansı: } f_{\text{PWM}} = \frac{1}{T_{\text{overflow}}} = \frac{f_{\text{CK\_INT}}}{(PSC + 1) \times (ARR + 1)}$$

$$\text{PWM Darbe Oranı (Duty Cycle \%): } \text{Duty Cycle} = \frac{CCR}{ARR + 1} \times 100\%$$

---

## 💻 1. Kısım: Öğrenci Numarasını İkilik LED'lerde Gösterme (Zamanlayıcı Tabanlı)

### Görev Tanımı:
- `HAL_Delay()` kullanmadan, Timer periyodik kesmesi ile öğrenci numarasının rakamları en soldan başlanarak 4 LED'de (`PC0, PC1, PC2, PC3` veya `PA4..PA7`) ikilik tabanda gösterilecektir.
- Her rakam **kendi sayısal değeri kadar saniye** boyunca yanacak; `0` olan basamaklar ise **1 saniye** gösterilecektir.
- Mavi kullanıcı butonu (`PC13`):
  - Düşen kenarda ($1 \to 0$) tüm LED'ler söndürülecek ve gösterim döngüsü duraklatılacaktır.
  - Duraklatılmışken tekrar basılırsa döngü en baştan başlatılacaktır.
- `digit_idx` global sayaç değişkeni Live Expressions'da izlenecektir.

### Donanım ve Timer Yapılandırması:
- **Timer Frekansı:** Sayacın her $1\text{ saniye}$de bir güncelleme kesmesi (UIF) üretmesi için:
  - $f_{\text{CK\_INT}} = 8\text{ MHz}$
  - $PSC = 7999 \implies f_{\text{CNT}} = 1\text{ kHz}$
  - $ARR = 999 \implies T_{\text{overflow}} = \frac{(7999 + 1)(999 + 1)}{8\times 10^6} = \mathbf{1.0\text{ saniye}}$.
- **PC13 Buton:** EXTI düşen kenar kesmesi (D08 prensibi).

### C Kodu (CubeIDE / HAL Uyumlu):

```c
#include "main.h"

// Öğrenci numarası dizisi (Örnek: 201971031)
const uint8_t student_id[] = {2, 0, 1, 9, 7, 1, 0, 3, 1};
#define ID_LEN (sizeof(student_id) / sizeof(student_id[0]))

// Global izleme değişkenleri (Live Expressions)
volatile uint8_t digit_idx = 0;       // Kaçıncı basamakta olunduğu
volatile uint8_t current_timer = 0;   // O basamakta geçen saniye
volatile uint8_t is_running = 1;      // Gösterim aktif mi duraklatıldı mı?

extern TIM_HandleTypeDef htim1;

// 4-bit İkilik LED Çıkışı (Örn: PC0 - PC3)
void Display_Binary(uint8_t val) {
    GPIOC->ODR &= ~0x000F;           // PC0..PC3 temizle
    GPIOC->ODR |= (val & 0x0F);       // İkilik değeri yaz
}

void All_LEDs_Off(void) {
    GPIOC->ODR &= ~0x000F;
}

// 1 Saniyede bir tetiklenen Timer Kesmesi
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        if (!is_running) return;

        uint8_t target_sec = student_id[digit_idx];
        if (target_sec == 0) target_sec = 1; // 0 rakamı için 1 saniye kuralı

        // LED'lere aktif rakamı yaz
        Display_Binary(student_id[digit_idx]);

        current_timer++;
        if (current_timer >= target_sec) {
            current_timer = 0;
            digit_idx++;
            if (digit_idx >= ID_LEN) {
                digit_idx = 0; // Başa dön
            }
        }
    }
}

// PC13 Mavi Buton Kesmesi (D08 EXTI Callback)
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == GPIO_PIN_13) {
        if (is_running) {
            is_running = 0;
            All_LEDs_Off();
        } else {
            // Baştan başlat
            digit_idx = 0;
            current_timer = 0;
            is_running = 1;
            Display_Binary(student_id[0]);
        }
    }
}
```

---

## 💻 2. Kısım: 1 KHz PWM Üretimi ve Cooldown Korumalı Buton Kontrolü

### Görev Tanımı:
- $1\text{ kHz}$ frekansında PWM sinyali üretilecek.
- Başlangıç darbe periyot oranı (Duty Cycle): **%40**.
- Mavi butona (`PC13`) her basıldığında duty cycle **%5** artırılacak.
- Duty cycle **%100** iken basılırsa **%5**'e dönecektir.
- **Kritik Kural:** Bir duty cycle güncellemesi sonrasındaki **5 saniye boyunca** `PC13`'teki basımlar dikkate alınmayacaktır (Debounce / Cooldown).
- `duty_cycle` global sayaç değişkeni Live Expressions'da izlenecektir.

### Formül ve Register Değerleri:
- Hedef: $f_{\text{PWM}} = 1\text{ kHz} = 1000\text{ Hz}$, $f_{\text{CK\_INT}} = 8\text{ MHz}$.
  $$\frac{8.000.000}{(PSC + 1)(ARR + 1)} = 1000 \implies (PSC + 1)(ARR + 1) = 8000$$
- Hassas %1 adımlar için:
  - $PSC = 7 \implies f_{\text{CNT}} = \frac{8\text{ MHz}}{8} = 1\text{ MHz}$.
  - $ARR = 999 \implies T_{\text{overflow}} = \frac{1000}{1\text{ MHz}} = 1\text{ ms} \implies f = 1\text{ kHz}$.
- **CCR Değerleri:**
  - $\%40 \text{ Duty Cycle} \implies CCR = 400$
  - $\%5 \text{ Artış} \implies \Delta CCR = 50$
  - $\%100 \text{ Duty Cycle} \implies CCR = 1000$ (Basılınca $\%5 \to CCR = 50$).
- **5 Saniye Cooldown Mantığı:**
  $1\text{ kHz}$ PWM taşmasında her 1 ms'de `HAL_TIM_PeriodElapsedCallback` tetiklenir. 5000 periyot sayıldığında 5 saniye dolmuş olur.

### C Kodu (CubeIDE / HAL Uyumlu):

```c
#include "main.h"

extern TIM_HandleTypeDef htim1;

volatile uint8_t duty_cycle = 40;       // %40 başlangıç (Live Expressions)
volatile uint16_t cooldown_timer = 0;   // 5 saniye kilitleme sayacı (ms cinsinden)
volatile uint8_t cooldown_active = 0;

void Update_PWM_Duty(uint8_t duty) {
    // ARR = 999 olduğundan: CCR = duty * 10
    uint32_t ccr_val = (uint32_t)duty * 10;
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, ccr_val);
}

// Timer Periyot Taşma Kesmesi (1 ms'de bir çalışır)
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        if (cooldown_active) {
            cooldown_timer++;
            if (cooldown_timer >= 5000) { // 5000 ms = 5 saniye
                cooldown_active = 0;
                cooldown_timer = 0;
            }
        }
    }
}

// PC13 Buton Kesmesi
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == GPIO_PIN_13) {
        // Eğer 5 saniyelik cooldown aktifse basımı yok say!
        if (cooldown_active) return;

        // Duty cycle güncelle
        if (duty_cycle >= 100) {
            duty_cycle = 5;
        } else {
            duty_cycle += 5;
        }
        Update_PWM_Duty(duty_cycle);

        // 5 saniyelik kilitlemeyi başlat
        cooldown_active = 1;
        cooldown_timer = 0;
    }
}

// main() içinde başlatma:
// __HAL_TIM_SET_PRESCALER(&htim1, 7);
// __HAL_TIM_SET_AUTORELOAD(&htim1, 999);
// Update_PWM_Duty(40);
// HAL_TIM_Base_Start_IT(&htim1);
// HAL_TIM_PWM_Start_IT(&htim1, TIM_CHANNEL_1);
```

---

## 💻 3. Kısım: 10s PWM + PA5 Aynalama + 13s Input Capture ile Süre Ölçümü

### Görev Tanımı:
1. **Timer A (PWM Üretici):**
   - Periyot: **10 saniye** ($T = 10\text{ s}$).
   - Başlangıç Duty Cycle: **%10** ($1\text{ s}$ HIGH, $9\text{ s}$ LOW).
   - PC13 ile %5 artış (%100 olunca %5'e dönüş). 5 saniye engeli burada yok.
   - PWM sinyalinin aynısı kesme rutiniyle Nucleo dahili LED'i `PA5` üzerinde de üretilecek.
2. **Timer B (Input Capture Ölçücü):**
   - Overflow periyodu: **13 saniye**.
   - Seçilen kanalı Input Capture modunda hem **yükselen hem alçalan** kenarları ölçecek.
   - Hata payı $\le 1\text{ ms}$ olacak (Sayaç frekansı $\ge 1\text{ kHz}$).
   - İki değişiklik (kenar) arasındaki süreyi `pulse_width_ms` global değişkenine kaydedecek.
   - Bu giriş pini Timer A'nın PWM çıkış pinine fiziksel jumper kablo ile bağlanacak.

### Matematiksel Hesaplamalar:
1. **Timer A (10 s PWM):**
   - $f_{\text{CK\_INT}} = 8\text{ MHz}$.
   - $PSC = 7999 \implies f_{\text{CNT}} = 1000\text{ Hz}$ ($1\text{ ms}$ çözünürlük).
   - $ARR = 9999 \implies T_{\text{overflow}} = \frac{10000}{1000} = \mathbf{10.0\text{ saniye}}$.
   - $\%10\text{ Duty Cycle} \implies CCR = 1000$.
   - $\%5\text{ Artış} \implies \Delta CCR = 500$.
2. **Timer B (13 s Overflow & Input Capture):**
   - $\le 1\text{ ms}$ hata koşulu için $f_{\text{CNT}} = 1000\text{ Hz}$ seçilmelidir ($PSC = 7999$).
   - $T_{\text{overflow}} = 13\text{ s} \implies ARR = (13 \times 1000) - 1 = \mathbf{12999}$.

### C Kodu (CubeIDE / HAL Uyumlu):

```c
#include "main.h"

extern TIM_HandleTypeDef htim1; // PWM Timer (10s)
extern TIM_HandleTypeDef htim2; // Input Capture Timer (13s)

volatile uint8_t duty_part3 = 10;
volatile uint32_t first_capture = 0;
volatile uint32_t second_capture = 0;
volatile uint32_t pulse_width_ms = 0; // Live Expressions
volatile uint8_t capture_idx = 0;

// PA5 Aynalama Fonksiyonları
// PWM periyodu başladığında (Taşma / CNT=0) PA5 = 1 yapılır:
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
    }
}

// PWM darbesi bittiğinde (CNT=CCR) PA5 = 0 yapılır:
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    }
}

// Buton ile %5 Artırma
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == GPIO_PIN_13) {
        if (duty_part3 >= 100) duty_part3 = 5;
        else duty_part3 += 5;

        // ARR = 9999 olduğundan CCR = duty * 100
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, (uint32_t)duty_part3 * 100);
    }
}

// Input Capture Kesmesi (Her Yükselen ve Alçalan Kenarda Tetiklenir)
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
        uint32_t current_val = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);

        if (capture_idx == 0) {
            first_capture = current_val;
            capture_idx = 1;
        } else {
            second_capture = current_val;
            
            // Sayaç taşması (overflow) korumalı süre hesabı
            if (second_capture >= first_capture) {
                pulse_width_ms = second_capture - first_capture;
            } else {
                pulse_width_ms = (12999 + 1 - first_capture) + second_capture;
            }
            
            first_capture = second_capture;
        }
    }
}
```

---

## 🔍 Hata Ayıklama (Debug) & Live Expressions Kontrol Listesi

Laboratuvar sınavında asistanların kontrol ettiği değişkenler:
1. **`digit_idx`:** 1. Kısımda öğrenci numarasının hangi hanesinde olduğunu adım adım gösterir.
2. **`duty_cycle`:** 2. Kısımda butona basıldıkça $40 \to 45 \to 50 \dots 100 \to 5$ şeklinde değişir. Butona 5 saniye içinde ardışık basılsa dahi değişmediği doğrulanır.
3. **`pulse_width_ms`:** 3. Kısımda HIGH süresi olarak $1000\text{ ms}$, LOW süresi olarak $9000\text{ ms}$ değerleri $\pm 1\text{ ms}$ hassasiyetle Live Expressions ekranında okunur.
