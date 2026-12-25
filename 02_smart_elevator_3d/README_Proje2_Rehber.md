# Proje 2: Akıllı Asansör Sistemi (Ayakkabı Kutusu + `S1–S16` Keypad Kılavuzu)

**Ders:** TOBB ETÜ ELE 362 / BİL 326 - Güz 2026-2027  
**Bileşen:** Proje 2 (30 Puan)  
**Hedef Kart:** STM32 Nucleo-F091RC  

🖼️ **Tam Kurulum Şeması (Ayakkabı Kutusu + Ev Yapımı Makara + `S1–S16` Keypad):**  
[ayakkabi_kutusu_asansor_ve_keypad_semasi.png](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/02_Proje2_Akilli_Asansor/ayakkabi_kutusu_asansor_ve_keypad_semasi.png)

---

## 1. Donanım ve Ardışık Arduino Pin Bağlantı Tablosu

> **Önemli Motor Notu:** Şartname gereği konum kontrolü için **`28BYJ-48` (`5V DC` Step Motor) + `ULN2003` sürücü** kullanılır. Motorun üzerinde `"5V DC"` yazdığı için bazen kısaca DC motor diye anılır; 5 kablolu ve mavi `ULN2003` sürücü kartlı ise kod doğrudan çalışır.

### Step Motor ve Durum Göstergesi
| Modül / Eleman | Pin | Nucleo Arduino / STM32 Pini | Açıklama |
| :--- | :--- | :--- | :--- |
| **ULN2003 Motor Sürücü** | `IN1` | `A0` (`PA0`) | Step Motor Faz A (2-fazlı tam adım) |
| **ULN2003 Motor Sürücü** | `IN2` | `A1` (`PA1`) | Step Motor Faz B |
| **ULN2003 Motor Sürücü** | `IN3` | `D11` (`PA7`) | Step Motor Faz C (Proje 1 DAC `A2` ile çakışmaması için `D11`) |
| **ULN2003 Motor Sürücü** | `IN4` | `D12` (`PA6`) | Step Motor Faz D |
| **ULN2003 Güç** | `+` / `-` | `5V` / `GND` | Motor beslemesi ve ortak toprak |
| **LD2 Durum LED'i** | Dahili | `PA5` | Yükselme: 0.5 s Toggle · Alçalma: 0.2 s Toggle · Durma: Sabit YANIK |

### 8 Pinli Yeşil `S1–S16` (4×4) Tuş Takımı (Sol Dikey Header) → Arduino `D2..D9`
`S1` sol üstte ve 8 pinli dikey konnektör **sol kenarda** olacak şekilde en üst pinden en alt pine sırayla takılır. Canlı donanım testiyle doğrulanan gerçek pin sırası üstten alta **`C4, C3, C2, C1, R1, R2, R3, R4`** biçimindedir. Yazılım kısa devreye karşı `Open-Drain + Pull-Up` tarama ile **`S1 = Kat 0`**, **`S2 = Kat 1`**, **`S3 = Kat 2`**, **`S4 = Kat 3`** olacak şekilde eşlenmiştir.

| Keypad Sol Pin (Üst → Alt) | Gerçek PCB İşlevi | Nucleo Arduino Header | STM32 Pini | Yapılandırma |
| :--- | :--- | :--- | :--- | :--- |
| **Pin 1 (En Üst)** (`C4`) | Sütun 4 (`S4` → **Kat 3**) | **`D2`** | `PA10` | Giriş `Pull-Up` |
| **Pin 2** (`C3`) | Sütun 3 (`S3` → **Kat 2**) | **`D3`** | `PB3` | Giriş `Pull-Up` |
| **Pin 3** (`C2`) | Sütun 2 (`S2` → **Kat 1**) | **`D4`** | `PB5` | Giriş `Pull-Up` |
| **Pin 4** (`C1`) | Sütun 1 (`S1` → **Kat 0**) | **`D5`** | `PB4` | Giriş `Pull-Up` |
| **Pin 5** (`R1`) | Satır 1 (`S1, S2, S3, S4`) | **`D6`** | `PB10` | Çıkış `Open-Drain` |
| **Pin 6** (`R2`) | Satır 2 (`S5–S8`) | **`D7`** | `PA8` | Çıkış `Open-Drain` |
| **Pin 7** (`R3`) | Satır 3 (`S9–S12`) | **`D8`** | `PA9` | Çıkış `Open-Drain` |
| **Pin 8 (En Alt)** (`R4`) | Satır 4 (`S13–S16`) | **`D9`** | `PC7` | Çıkış `Open-Drain` |

*(Not: Yedek olarak Nucleo üzerindeki `PC13` mavi buton ve `USART2` 115200 Baud `'0'..'3'` ile de test edilebilir.)*

---

## 2. Ayakkabı Kutusu Maketi ve Ev Yapımı Makara Yapımı

1. **Kule (Ayakkabı Kutusu):** Kutuyu dik koyup kapağını çıkarın. İç duvara alttan yukarı **`7 cm` ara ile `Kat 0, Kat 1, Kat 2, Kat 3`** çizgileri çizin.
2. **Motor ve Ev Yapımı Makara:**
   * Kapağın kartonundan L şeklinde küçük bir parça katlayıp kutunun tepesine sıcak silikon/bantla sabitleyin, `28BYJ-48` motoru buna **mili yatay bakacak şekilde** bağlayın.
   * **Makara Seçenekleri:**
     * *Yöntem A (2 Pet Şişe Kapağı):* İki pet şişe kapağını düz sırtları birbirine gelecek şekilde yapıştırın (makara kanalı oluşur), tam ortasını delip motor miline sıkıca/sıcak silikonla geçirin.
     * *Yöntem B (Boş Dikiş İpliği Makarası):* Boş makaranın ortasındaki deliği kağıt/bantla daraltarak veya sıcak silikon doldurarak motor miline sabitleyin.
3. **Kabin + Kılavuz Ray:** Kibrit kutusu (veya karton) kabinin içine ip gergin kalsın diye **1–2 adet 1 TL** koyun. Kutu içi tabandan tavana dikilen 1 **çöp şişi** kabinin yanına bantlanmış **pipet** parçasından geçirin.

---

## 3. LD2 Durum LED'i ve Adım Kalibrasyonu (`ADIMPERKAT`)

| Asansör Durumu | LD2 Davranışı | Periyot / Frekans | Donanımsal Gerçekleme |
| :--- | :--- | :--- | :--- |
| **Yükseliyor** | **0.5 s** aralıklarla yanıp söner | `1.0 Hz` (500 ms ON / 500 ms OFF) | `TIM3` ISR sayacı `>= 500` |
| **Alçalıyor** | **0.2 s** aralıklarla yanıp söner | `2.5 Hz` (200 ms ON / 200 ms OFF) | `TIM3` ISR sayacı `>= 200` |
| **Duruyor / Katta Bekleme** | **Sürekli YANIK** | Statik `HIGH` (`0 Hz`) | `HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET)` |

`28BYJ-48` motor `2048` adımda tam `1` tur döner. Ayakkabı kutusunda `7 cm (70 mm)` kat yüksekliği için:
* **Pet şişe kapağı (`Ø30 mm` → çevre `94.2 mm`):** `main.c` içindeki `ADIMPERKAT` değerini **`1520U`** yapın.
* **Küçük iplik makarası (`Ø20 mm` → çevre `62.8 mm`):** `ADIMPERKAT` değerini **`2280U`** yapın.
* **3D Baskı Kiti V4 (`Ø16 mm` makara, `50 mm` kat):** Varsayılan **`2048U`** değerini koruyun.
