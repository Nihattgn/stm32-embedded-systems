# ELE 362 / BİL 362 - 2026-2027 Güz Dönem Projesi Kapsamlı Analizi ve Uygulama Rehberi

**Ders:** TOBB ETÜ ELE 362 / BİL 362 / BİL 326 Mikrodenetleyiciler ve Uygulamaları  
**Dönem:** 2026-2027 Güz Dönemi  
**Kaynak Şartname:** [`Projeguz2026.pdf`](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/ELE_BIL362_2026_2027_Guz_Donem_Projesi_Sartnamesi.pdf)  
**Toplam Puan:** 110 Puan (Proje 1: 50 P, Proje 2: 30 P, Proje 3: 30 P)  
**Ders Notu Ağırlığı:** %10 Genel Not Etkisi (**Kritik Baraj:** Projeden en az 40 alma şartı vardır!)  
**Teslim Formatı:** Canlı Demo Gösterimi + 1-2 Sayfalık Kısa Rapor (En fazla 3 sayfa, Turnitin denetimli) + 3 Ayrı Bağımsız STM32 Projesi  
**Asistan İletişim:** `taylaniren@gmail.com`, `o.degirmenci@etu.edu.tr`, `a.baris@etu.edu.tr`

---

## 📌 İçindekiler
1. [Genel Kurallar, Değerlendirme ve Teslim Şartları](#1-genel-kurallar-değerlendirme-ve-teslim-şartları)
2. [Proje 1: UART, DAC ve Donanımsal Tetiklemeli ADC (50 Puan)](#2-proje-1-uart-dac-ve-donanımsal-tetiklemeli-adc-50-puan)
   - [2.1 Sistem Mimarisi ve Çevre Birimleri Dağılımı](#21-sistem-mimarisi-ve-çevre-birimleri-dağılımı)
   - [2.2 Sayaç Mantığı (Timer 5s + PC13 EXTI Falling Edge)](#22-sayaç-mantığı-timer-5s--pc13-exti-falling-edge)
   - [2.3 Çift UART Loopback Haberleşmesi (2s Periyot)](#23-çift-uart-loopback-haberleşmesi-2s-periyot)
   - [2.4 12-Bit DAC Gerilim Üretimi (1V, 2V, 3V Eşikleri)](#24-12-bit-dac-gerilim-üretimi-1v-2v-3v-eşikleri)
   - [2.5 Timer TRGO Donanımsal Tetiklemeli 8-Bit ADC Okuması (0.5s Periyot)](#25-timer-trgo-donanımsal-tetiklemeli-8-bit-adc-okuması-05s-periyot)
   - [2.6 Beklenen ADC Değerleri ve Hata Payı Analizi](#26-beklenen-adc-değerleri-ve-hata-payı-analizi)
   - [2.7 Debugger (Live Expressions) Kurulumu](#27-debugger-live-expressions-kurulumu)
3. [Proje 2: Akıllı Asansör ve Step Motor Kontrolü (30 Puan)](#3-proje-2-akıllı-asansör-ve-step-motor-kontrolü-30-puan)
   - [2.1 Donanım Bileşenleri ve Pin Eşleşmeleri](#31-donanım-bileşenleri-ve-pin-eşleşmeleri)
   - [2.2 LD2 (PA5) Durum LED Göstergesi (Flaş Frekansları)](#32-ld2-pa5-durum-led-göstergesi-flaş-frekansları)
   - [2.3 Akıllı Kuyruk ve Yön Algoritması (SCAN FSM)](#33-akıllı-kuyruk-ve-yön-algoritması-scan-fsm)
   - [2.4 Step Motor Sürüş Mantığı ve Kat Zamanlaması](#34-step-motor-sürüş-mantığı-ve-kat-zamanlaması)
4. [Proje 3: 6×6 LED Matrisi ile Bayrak Gösterimi (30 Puan)](#4-proje-3-66-led-matrisi-ile-bayrak-gösterimi-30-puan)
   - [4.1 6×6 LED Matris Donanım Şeması ve Polarite Analizi](#41-66-led-matris-donanım-şeması-ve-polarite-analizi)
   - [4.2 Multiplexing ve Gözün Algılama Eşiği (POV) Zamanlaması](#42-multiplexing-ve-gözün-algılama-eşiği-pov-zamanlaması)
   - [4.3 PC13 Butonu ile Bayrak Değişimi (EXTI Kesmesi)](#43-pc13-butonu-ile-bayrak-değişimi-exti-kesmesi)
   - [4.4 5 Zorunlu Bayrağın 6×6 Matris Desen Tasarımı ve Gerekçeleri](#44-5-zorunlu-bayrağın-66-matris-desen-tasarımı-ve-gerekçeleri)
5. [Turnitin Rapor Hazırlama Rehberi ve Kontrol Listesi](#5-turnitin-rapor-hazırlama-rehberi-ve-kontrol-listesi)

---

## 1. Genel Kurallar, Değerlendirme ve Teslim Şartları

* **Bireysel Çalışma:** Proje kesinlikle tek kişi yapılacaktır. Grup çalışması veya dışarıdan hazır kod kullanımı yasaktır.
* **3 Bağımsız Proje:** Her bölüm için ayrı bir STM32CubeIDE projesi oluşturulacak ve 3 farklı kaynak kod (`main.c`) teslim edilecektir.
* **Turnitin ve Akademik Dürüstlük:** Raporlar ve kodlar Turnitin intihal kontrolünden geçirilecektir. Kendi özgün cümlelerinizle yazınız.
* **Rapor Boyutu:** En fazla 3 sayfa, ideal olarak **1-2 sayfa** olmalıdır. Neyi başardığınızı, karşılaştığınız sorunları ve çözüm yöntemlerinizi özetlemelidir.
* **Canlı Demo (Gösterim):** Final sınavları döneminde laboratuvar ortamında asistanlara donanım üzerinde çalışır halde sunulacaktır.

---

## 2. Proje 1: UART, DAC ve Donanımsal Tetiklemeli ADC (50 Puan)

### 2.1 Sistem Mimarisi ve Çevre Birimleri Dağılımı

Bu projenin amacı, mikrodenetleyicinin analog ve dijital çevrebirimlerini (Timer, UART, DAC, ADC) bir zincir halinde tam senkronize çalıştırmaktır.

```
       +-----------------------------------------------------------+
       | STM32F091RC Mikrodenetleyici                              |
       |                                                           |
PC13 ->| EXTI13 Kesmesi (+75)                                     |
       |                                                           |
TIM2 ->| 5 saniye kesmesi (+50)                                    |
       |  \--> sayac = (sayac + artis) % 255                       |
       |                                                           |
TIM3 ->| 2 saniye kesmesi --> UART_TX (sayac verisini gönderir)    |
       |                         | (Fiziksel Jumper Kablosu)       |
       |                         v                                 |
       |                     UART_RX (Gelen veriyi okur)           |
       |                         |                                 |
       |                         v                                 |
       |                     DAC (PA4) Çıkış Voltajı:              |
       |                       0 - 100  --> 1.0 V                  |
       |                       101- 200 --> 2.0 V                  |
       |                       > 200    --> 3.0 V                  |
       |                         | (Fiziksel Jumper Kablosu)       |
       |                         v                                 |
TIM6 ->| 0.5 saniye TRGO ------> ADC (PA0) Donanımsal Tetikleme    |
       |                         8-bit Okuma (77, 155, 232)        |
       +-----------------------------------------------------------+
```

### 2.2 Sayaç Mantığı (Timer 5s + PC13 EXTI Falling Edge)

* **Başlangıç Değeri:** `uint8_t sayac = 0;` (veya `uint32_t sayac = 0;`)
* **5 Saniye Periyodu (Zamanlayıcı Kesmesi):** Seçilen bir timer (örn. `TIM2`), 5 saniyede bir `HAL_TIM_PeriodElapsedCallback` kesmesi üreterek sayacı **50 artırır**.
* **Mavi Buton (PC13 - EXTI13 Falling Edge):** Butona basıldığında (1'den 0'a geçiş), kesme fonksiyonu (`HAL_GPIO_EXTI_Callback`) sayacı **75 artırır**.
* **Sınırlandırma Kuralı (Modulo 255):** Değer 255'i aştığında `sayac = toplam % 255;` uygulanır:

```c
void sayac_artir(uint32_t artis) {
    uint32_t yeni = sayac + artis;
    if (yeni > 255) {
        sayac = yeni % 255;
    } else {
        sayac = (uint8_t)yeni;
    }
}
```

### 2.3 Çift UART Loopback Haberleşmesi (2s Periyot)

* **Kullanılan Birimler:** Örneğin `USART1` (TX) ve `USART2` (RX) ya da `USART2` (TX) ve `USART3` (RX).
* **Donanım Bağlantısı:** Verici UART'ın TX pini, alıcı UART'ın RX pinine doğrudan jumper kablo ile bağlanır. Kart GND hatları ortak olmalıdır.
* **İletim:** Başka bir Timer (örn. `TIM3`), her 2 saniyede bir kesme üreterek sayacın güncel değerini TX üzerinden gönderir:
  ```c
  HAL_UART_Transmit(&huart1, &sayac, 1, 100);
  ```
* **Alım:** Alıcı UART, kesme (`HAL_UART_Receive_IT`) veya DMA ile veriyi karşılayıp global `rx_data` değişkenine kaydeder:
  ```c
  void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
      if (huart->Instance == USART2) {
          // Gelen rx_data'ya göre DAC gerilimini güncelle
          dac_guncelle(rx_data);
          HAL_UART_Receive_IT(&huart2, &rx_data, 1);
      }
  }
  ```

### 2.4 12-Bit DAC Gerilim Üretimi (1V, 2V, 3V Eşikleri)

DAC çözünürlüğü $B = 12\text{ bit}$ olduğundan, dijital tam skala $2^{12} - 1 = 4095$'tir.  
$V_{REF+} = 3.3\text{ V}$ ve $V_{REF-} = 0\text{ V}$ referansında çıkış gerilimi formülü:

$$V_{\text{out}} = \frac{\text{DAC\_VAL}}{4095} \times 3.3\text{ V} \implies \text{DAC\_VAL} = \text{round}\left(\frac{V_{\text{hedef}}}{3.3} \times 4095\right)$$

| UART RX Veri Aralığı | Hedef Voltaj | DAC 12-bit Dijital Değeri | Hesaplama |
| :--- | :--- | :--- | :--- |
| **0 – 100** | **1.0 V** | **1241** | $\frac{1.0}{3.3} \times 4095 \approx 1240.9$ |
| **101 – 200** | **2.0 V** | **2482** | $\frac{2.0}{3.3} \times 4095 \approx 2481.8$ |
| **> 200** | **3.0 V** | **3723** | $\frac{3.0}{3.3} \times 4095 \approx 3722.7$ |

DAC Çıkış Pini: STM32F091RC'de `PA4` (DAC_OUT1). Kod içerisinden:
```c
if (rx_data <= 100) {
    HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, 1241);
} else if (rx_data <= 200) {
    HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, 2482);
} else {
    HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, 3723);
}
```

### 2.5 Timer TRGO Donanımsal Tetiklemeli 8-Bit ADC Okuması (0.5s Periyot)

> [!IMPORTANT]
> **Kritik Şartname Kuralı:** ADC dönüşümü CPU döngüsüyle (yazılımsal `HAL_ADC_Start`) değil; **bir zamanlayıcının donanımsal tetiklemesi (Hardware Trigger)** ile başlatılmalıdır!

* **Zamanlayıcı Yapılandırması (örn. TIM6 veya TIM15):**
  * Periyot: $0.5\text{ saniye}$ ($f = 2\text{ Hz}$).
  * 48 MHz saat frekansında: $\text{PSC} = 47999 \implies f_{\text{cnt}} = 1\text{ kHz}$. $\text{ARR} = 499 \implies T = 500\text{ ms}$.
  * **Trigger Event Selection (TRGO):** `Update Event` seçilir.
* **ADC Yapılandırması:**
  * Çözünürlük: **8-bit** (`ADC_RESOLUTION_8B`).
  * External Trigger Conversion Source: `Timer X Trigger Out Event` seçilir.
  * External Trigger Edge: `Trigger detection on the rising edge`.
  * Giriş Kanalı: `PA0` (ADC_IN0).
* **Fiziksel Bağlantı:** DAC çıkış pini (`PA4`), bir jumper kablo ile ADC giriş pinine (`PA0`) bağlanır.

### 2.6 Beklenen ADC Değerleri ve Hata Payı Analizi

ADC çözünürlüğü $B = 8\text{ bit}$ ($0 - 255$ arası) olduğundan:

$$\text{ADC\_VAL} = \text{round}\left(\frac{V_{\text{in}}}{3.3\text{ V}} \times 255\right)$$

1. **$V_{\text{in}} = 1.0\text{ V}$ için Beklenen Değer:**
   $$\text{ADC\_VAL} = \frac{1.0}{3.3} \times 255 \approx 77.27 \implies \mathbf{77} \quad (\text{Hex: } 0\text{x4D})$$
2. **$V_{\text{in}} = 2.0\text{ V}$ için Beklenen Değer:**
   $$\text{ADC\_VAL} = \frac{2.0}{3.3} \times 255 \approx 154.55 \implies \mathbf{155} \quad (\text{Hex: } 0\text{x9B})$$
3. **$V_{\text{in}} = 3.0\text{ V}$ için Beklenen Değer:**
   $$\text{ADC\_VAL} = \frac{3.0}{3.3} \times 255 \approx 231.81 \implies \mathbf{232} \quad (\text{Hex: } 0\text{xE8})$$

*Raporda Açıklanacak Detay:* Gerçek donanım üzerinde kablo direnci, analog referans voltajındaki hafif oynamalar ($\pm 20\text{ mV}$) ve kuantalama hatası ($\pm 1\text{ LSB}$) sebebiyle okunan değerler teorik değerlerin $\pm 1 - 2$ birim civarında sapabilir.

### 2.7 Debugger (Live Expressions) Kurulumu

Şartnamenin 7. maddesi uyarınca şu değişkenler global olarak tanımlanmalı ve STM32CubeIDE Debug görünümünde **Live Expressions** penceresine eklenmelidir:
* `sayac` (0-255 arası periyodik artan sayaç)
* `rx_data` (UART alıcısının okuduğu değer)
* `adc_reading` (0.5 saniyede bir donanımsal TRGO ile okunan 8-bit ADC değeri)
* `dac_voltage_state` (1V, 2V veya 3V durumu)

---

## 3. Proje 2: Akıllı Asansör ve Step Motor Kontrolü (30 Puan)

### 3.1 Donanım Bileşenleri ve Pin Eşleşmeleri

* **Mikrodenetleyici:** STM32 Nucleo-F091RC
* **Giriş (Keypad):** 4×4 veya 4×3 Matris Keypad (0, 1, 2, 3 tuşları kat seçiminde kullanılır). Deney 2 föyündeki satır-sütun tarama yöntemi uygulanır.
* **Çıkış (Step Motor Sürücüsü):** ULN2003 sürücü kartı ve 28BYJ-48 redüktörlü step motor (4 GPIO pini: IN1, IN2, IN3, IN4).
* **Durum Göstergesi (LD2):** `PA5` pini üzerindeki yerleşik yeşil LED.
* **Platform:** Kat seviyeleri (0, 1, 2, 3) işaretlenmiş basit bir maket/kutu platformu.

### 3.2 LD2 (PA5) Durum LED Göstergesi (Flaş Frekansları)

| Asansör Durumu | LD2 LED Davranışı | Timer Periyodu / Frekans |
| :--- | :--- | :--- |
| **Yükseliyor** | **0.5 saniye** aralıklarla yanıp sönüyor (Toggle) | 500 ms HIGH, 500 ms LOW ($1\text{ Hz}$ flaş) |
| **Alçalıyor** | **0.2 saniye** aralıklarla yanıp sönüyor (Toggle) | 200 ms HIGH, 200 ms LOW ($2.5\text{ Hz}$ flaş) |
| **Duruyor** | **Sürekli AÇIK (HIGH)** | Sabit yanar (`HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET)`) |

### 3.3 Akıllı Kuyruk ve Yön Algoritması (SCAN FSM)

> [!IMPORTANT]
> **Kritik Algoritmik Kural:** Asansör basit bir "ilk gelen ilk yapılır" (FIFO) kuyruğuyla **çalışamaz**. Gerçek asansör algoritması (SCAN / Elevator Algorithm) uygulanmalıdır:

1. **Yol Üstü Önceliklendirme:** Asansör 0. kattan 3. kata çıkarken 1. kata ulaştığı anda kullanıcı Keypad'den 2'ye basarsa:
   * 2. kat, gidiş yönü (yukarı) üzerinde ve nihai hedeften (3) öncedir.
   * Asansör 2. kata ulaştığında durur, kapı açılma/yolcu iniş-biniş simülasyonu olarak **tam 3 saniye bekler** (bu sürede LD2 sürekli yanar).
   * 3 saniye dolduktan sonra kalan hedefe (3. kat) doğru hareketine devam eder.
2. **Geçilmiş Katların Ertelenmesi:** Asansör yukarı çıkarken geçilmiş bir kata (örneğin 2. kattayken 1. kata) basılırsa:
   * Asansör yukarı yönlü seyahatini bitirmeden geri dönmez.
   * Önce 3. kattaki hedefini tamamlar, ardından aşağı yöne geçerek 1. kata alçalır.

```mermaid
stateDiagram-v2
    [*] --> BEKLEME_KAT0
    
    BEKLEME_KAT0 --> YUKSELIYOR: Keypad Hedef > Mevcut
    BEKLEME_KAT3 --> ALCALIYOR: Keypad Hedef < Mevcut
    
    state YUKSELIYOR {
        [*] --> ADIMLA_YUKARI
        ADIMLA_YUKARI --> ARA_KAT_KONTROL: Her Katta
        ARA_KAT_KONTROL --> DURAKLAMA_3SN: Yol Üstü Talep Var
        ARA_KAT_KONTROL --> ADIMLA_YUKARI: Yol Üstü Talep Yok
        DURAKLAMA_3SN --> ADIMLA_YUKARI: 3 sn Doldu & Hedef > Mevcut
    }
    
    state ALCALIYOR {
        [*] --> ADIMLA_ASAGI
        ADIMLA_ASAGI --> ARA_KAT_KONTROL_ASAGI: Her Katta
        ARA_KAT_KONTROL_ASAGI --> DURAKLAMA_3SN_ASAGI: Yol Üstü Talep Var
        ARA_KAT_KONTROL_ASAGI --> ADIMLA_ASAGI: Yol Üstü Talep Yok
        DURAKLAMA_3SN_ASAGI --> ADIMLA_ASAGI: 3 sn Doldu & Hedef < Mevcut
    }
    
    YUKSELIYOR --> HEDEF_KAT_DURDU: Nihai Hedefe Ulaşıldı
    ALCALIYOR --> HEDEF_KAT_DURDU: Nihai Hedefe Ulaşıldı
    HEDEF_KAT_DURDU --> BEKLEME_KAT0: Ters Yönde Yeni Talep Beklenir
```

### 3.4 Step Motor Sürüş Mantığı ve Kat Zamanlaması

28BYJ-48 motoru için 4-adımlı tam adım (Full-Step) sürüş tablosu:
* Adım 1: `IN1=1, IN2=0, IN3=0, IN4=0`
* Adım 2: `IN1=0, IN2=1, IN3=0, IN4=0`
* Adım 3: `IN1=0, IN2=0, IN3=1, IN4=0`
* Adım 4: `IN1=0, IN2=0, IN3=0, IN4=1`

İki kat arasındaki mesafe belirli sayıda adıma (örneğin 1024 adım) kalibre edilir. Zamanlayıcı ile adımlar arası bekleme $2 - 3\text{ ms}$ verilerek titreşimsiz pürüzsüz hareket sağlanır.

---

## 4. Proje 3: 6×6 LED Matrisi ile Bayrak Gösterimi (30 Puan)

### 4.1 6×6 LED Matris Donanım Şeması ve Polarite Analizi

![6x6 LED Matris Şeması](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/sekil1_6x6_led_matris_temiz.png)

Şartnamede verilen Şekil 1 detaylı analiz edildiğinde:
* **Yatay Hatlar (Satırlar):** Soldaki 6 pin $R_0, R_1, R_2, R_3, R_4, R_5$. Diyotların **ANOT (+)** uçlarına bağlıdır.
* **Dikey Hatlar (Sütunlar):** Üstteki 6 pin $C_0, C_1, C_2, C_3, C_4, C_5$. Diyotların **KATOT (-)** uçlarına bağlıdır.
* **Toplam Pin:** Tam olarak **12 GPIO pini** doğrudan Nucleo'ya bağlanmalıdır. Harici entegre (74HC595, MAX7219 vb.) kullanımı **yasaktır**.
* **Akım Sınırlama:** Her satıra veya her sütuna $220\,\Omega - 330\,\Omega$ akım sınırlama direnci seri bağlanmalıdır (MCU pinlerinin aşırı akım çekmesini önlemek için).

### 4.2 Multiplexing ve Gözün Algılama Eşiği (POV) Zamanlaması

Tüm 36 LED aynı anda bağımsız sürülemez (çünkü satır ve sütunlar ortaktır). Bu sebeple **Zaman Bölüşümlü Çoğullama (Time-Division Multiplexing)** uygulanır:
1. Bir anda yalnızca **1 satır** aktif yapılır ($R_i = \text{HIGH}$, diğer tüm satırlar $\text{LOW}$).
2. O satırda yanması gereken sütunlar $\text{LOW}$, sönük kalacak sütunlar $\text{HIGH}$ yapılır.
3. Her satır yaklaşık **2 – 3 ms** boyunca aktif tutulur.
4. 6 satırın taranması: $6 \times 2.5\text{ ms} = 15\text{ ms}$ sürer.
5. Kare hızı (Frame Rate): $f = \frac{1}{15\text{ ms}} \approx 66.7\text{ Hz}$.  
   İnsan gözünün algılama eşiği ($> 50\text{ Hz}$) aşıldığı için insan gözü titreme (flicker) görmez ve 36 LED'in tamamı sabit yanıyormuş gibi algılanır.

### 4.3 PC13 Butonu ile Bayrak Değişimi (EXTI Kesmesi)

* Mavi buton (`PC13`) her basılıp bırakıldığında (Falling Edge), `aktif_bayrak` indeksi dairesel olarak artırılır:
  ```c
  void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
      if (GPIO_Pin == GPIO_PIN_13) {
          aktif_bayrak = (aktif_bayrak + 1) % 5; // 0, 1, 2, 3, 4, tekrar 0
      }
  }
  ```

### 4.4 5 Zorunlu Bayrağın 6×6 Matris Desen Tasarımı ve Gerekçeleri

6×6 çözünürlük kısıtlı olduğundan, bayrakların tanınabilir geometrik sembolleri en yüksek kontrastla matrise işlenmiştir:

```
  1: TÜRKİYE (Ay-Yıldız)      2: JAPONYA (Hinomaru)       3: ARJANTİN (Triband)
   C0 C1 C2 C3 C4 C5          C0 C1 C2 C3 C4 C5          C0 C1 C2 C3 C4 C5
R0  .  X  X  .  .  .      R0  .  .  .  .  .  .      R0  X  X  X  X  X  X
R1  X  .  .  .  X  .      R1  .  X  X  X  X  .      R1  X  X  X  X  X  X
R2  X  .  .  X  .  .      R2  .  X  X  X  X  .      R2  .  .  X  X  .  .
R3  X  .  .  .  X  .      R3  .  X  X  X  X  .      R3  .  .  X  X  .  .
R4  .  X  X  .  .  .      R4  .  X  X  X  X  .      R4  X  X  X  X  X  X
R5  .  .  .  .  .  .      R5  .  .  .  .  .  .      R5  X  X  X  X  X  X

  4: İNGİLTERE (St. George)   5: DANİMARKA (Dannebrog)
   C0 C1 C2 C3 C4 C5          C0 C1 C2 C3 C4 C5
R0  .  .  X  X  .  .      R0  .  X  .  .  .  .
R1  .  .  X  X  .  .      R1  .  X  .  .  .  .
R2  X  X  X  X  X  X      R2  X  X  X  X  X  X
R3  X  X  X  X  X  X      R3  .  X  .  .  .  .
R4  .  .  X  X  .  .      R4  .  X  .  .  .  .
R5  .  .  X  X  .  .      R5  .  X  .  .  .  .
```

#### Bayrak Tasarım ve Rapor Gerekçelendirmeleri:
1. **Türkiye 🇹🇷:**
   * Hilal formu: C1-C2 sütunlarında dış kavis, C0'da sol uçlar, R1..R3 arasında hilal boşluğu.
   * Yıldız formu: C3 ve C4 kesişiminde hilalin merkezine bakan sembolik yıldız deseni.
2. **Japonya 🇯🇵:**
   * Beyaz zemin ortasında kırmızı daire (Hinomaru).
   * 6×6 matriste dış kenarlar (R0, R5 ve C0, C5) tamamen söndürülerek merkezdeki 4×4 alan homojen olarak aydınlatılmış, mükemmel dairesel odak elde edilmiştir.
3. **Arjantin 🇦🇷:**
   * 3 yatay şerit (Üst mavi, orta beyaz, alt mavi).
   * R0-R1 (2 satır) ve R4-R5 (2 satır) tam dolu yakılarak mavi şeritler simüle edilmiş; ortadaki R2-R3 satırlarında yalnızca merkezdeki 2 LED (Mayıs Güneşi - Sol de Mayo) yakılmıştır.
4. **İngiltere 🇬🇧 (St. George Haçı):**
   * Beyaz zemin üzerinde simetrik ortalanmış kırmızı haç.
   * Dikey hat C2 ve C3'ten; yatay hat R2 ve R3'ten tam geçerek 2 LED kalınlığında belirgin bir haç oluşturulmuştur.
5. **Danimarka 🇩🇰 (Dannebrog - İskandinav Haçı):**
   * Danimarka bayrağının en ayırt edici özelliği haçın merkeze değil, **gönder tarafına (sola) kaydırılmış olmasıdır (Nordic Cross)**.
   * Dikey hat C1 sütununa kaydırılmış, yatay hat R2'den geçirilerek Danimarka bayrağının asimetrik formu 6×6 matriste birebir korunmuştur.

#### C Kodu Matris Veri Yapısı:
```c
// 1: Yanacak LED, 0: Sönecek LED (Satır bitleri: R0..R5)
const uint8_t bayraklar[5][6] = {
    // 0: Türkiye (Hilal ve Yıldız)
    { 0b000110, 0b010001, 0b001001, 0b010001, 0b000110, 0b000000 },
    // 1: Japonya (Merkez Daire)
    { 0b000000, 0b011110, 0b011110, 0b011110, 0b011110, 0b000000 },
    // 2: Arjantin (Yatay Şeritler + Güneş)
    { 0b111111, 0b111111, 0b001100, 0b001100, 0b111111, 0b111111 },
    // 3: İngiltere (St. George Haçı)
    { 0b001100, 0b001100, 0b111111, 0b111111, 0b001100, 0b001100 },
    // 4: Danimarka (Sola Kayık İskandinav Haçı)
    { 0b000010, 0b000010, 0b111111, 0b000010, 0b000010, 0b000010 }
};
```

---

## 5. Turnitin Rapor Hazırlama Rehberi ve Kontrol Listesi

Turnitin benzerlik skorunun düşük ve raporun yüksek puan alması için şu 4 bölümlük şablonu kullanmanız tavsiye edilir (Maksimum 2 sayfa):

1. **Giriş ve Sistem Mimarisi (Yarım Sayfa):**
   * 3 projenin STM32F091RC üzerindeki donanımsal çevrebirim dağılımı tablosu.
2. **Donanımsal Tetikleme ve Analog Performans (Proje 1):**
   * Timer TRGO ve ADC senkronizasyonunun kesintisiz çalışma prensibi.
   * DAC 1V, 2V, 3V gerilimleri için teorik ADC kuantalama hesabı ile Live Expressions üzerinden gözlemlenen pratik değerlerin karşılaştırması.
3. **Akıllı Durum Makinesi ve Sıralama Algoritması (Proje 2):**
   * Asansör FSM akış diyagramı.
   * Ara kata basıldığında gidiş yönü önceliğinin nasıl yönetildiği ve 3 saniyelik duraklama mantığı.
4. **Matris Çoğullama ve Bayrak Tasarımları (Proje 3):**
   * POV frekans hesabı (66 Hz) ve akım koruma dirençleri.
   * 5 bayrağın 6×6 kısıtında neden bu desenlerle temsil edildiğinin gerekçeleri (özellikle Danimarka'nın sola kayık haçı ve Arjantin şeritleri).
