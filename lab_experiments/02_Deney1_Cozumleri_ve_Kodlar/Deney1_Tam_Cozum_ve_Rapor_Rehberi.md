# TOBB ETÜ - ELE 362 / BİL 326L Güz 2026-2027 Deney 1 Çözüm ve Laboratuvar Rehberi

Bu belge, **ELE 362 / BİL 326L Mikrodenetleyiciler ve Uygulamaları** dersinin **2026-2027 Güz** dönemi için yayınlanan [`Deney 1`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/01_Deney_Foyleri/Deney1.pdf) föyündeki tüm görevlerin (Kısım 1, Kısım 2 ve Kısım 3) eksiksiz çözümlerini, devre bağlantılarını, pin tablolarını ve STM32CubeIDE Live Expressions debug adımlarını içermektedir.

---

## 🎯 Deneyin Amacı ve Genel Kuralları
1. **Geliştirme Ortamı:** STM32CubeMX ile donanım çevre birimlerini yapılandırmak ve STM32CubeIDE üzerinden kod yazıp derlemek.
2. **Kullanılan Kütüphane:** Sadece **STM32 HAL (Hardware Abstraction Layer)** kütüphanesi kullanılacaktır.
   * `HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState)`
   * `HAL_GPIO_TogglePin(GPIOx, GPIO_Pin)`
   * `HAL_GPIO_ReadPin(GPIOx, GPIO_Pin)`
   * `HAL_Delay(ms)`
3. **Kritik Kural:** Tüm değişkenler `uint8_t`, `int8_t` veya `uint32_t` tipinde tanımlanmalı ve bit düzeyinde işlemler (bitwise and `&`, or `|`, xor `^`, not `~`, shift `<<`, `>>`) kullanılmalıdır.
4. **Debug Şartı:** Değişkenler global tanımlanarak STM32CubeIDE **Live Expressions** penceresinde gerçek zamanlı izlenmelidir.

---

## 🔌 Donanım ve Pin Bağlantı Haritası (Nucleo-F091RC & Uygulama Kartı)

Föyde verilen [`Nucleo-F091RC Bağlantı Noktaları.pdf`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/01_Deney_Foyleri/Nucleo-F091RC%20Ba%C4%9Flant%C4%B1%20Noktalar%C4%B1.pdf) şemasına göre önerilen güvenli ve çakışmasız pin atamaları:

| Sinyal Adı | İşlevi | STM32 Nucleo Pini | CubeMX Modu | Pull Durumu |
| :--- | :--- | :---: | :---: | :---: |
| **Giriş 1** | Sayı 1 - 1. Basamak (Bit 0, LSB) | **PC0** | GPIO_Input | Pull-Down |
| **Giriş 2** | Sayı 1 - 2. Basamak (Bit 1) | **PC1** | GPIO_Input | Pull-Down |
| **Giriş 3** | Sayı 1 - 3. Basamak (Bit 2, MSB) | **PC2** | GPIO_Input | Pull-Down |
| **Giriş 4** | Sayı 2 - 1. Basamak (Bit 0, LSB) | **PC3** | GPIO_Input | Pull-Down |
| **Giriş 5** | Sayı 2 - 2. Basamak (Bit 1) | **PC4** | GPIO_Input | Pull-Down |
| **Giriş 6** | Sayı 2 - 3. Basamak (Bit 2, MSB) | **PC5** | GPIO_Input | Pull-Down |
| **Çıkış 1** | Kısım 1/3: Sayı 1 > Sayı 2 LED'i \| Kısım 2: Sayaç Bit 0 | **PA8** | GPIO_Output | No-Pull |
| **Çıkış 2** | Kısım 1/3: Sayı 2 > Sayı 1 LED'i \| Kısım 2: Sayaç Bit 1 | **PA9** | GPIO_Output | No-Pull |
| **Çıkış 3** | Kısım 1/3: Sayı 1 == Sayı 2 LED'i \| Kısım 2: Sayaç Bit 2 | **PA10** | GPIO_Output | No-Pull |
| **Çıkış 4** | Kısım 2: Sayı 1 > Sayaç LED'i | **PB10** | GPIO_Output | No-Pull |
| **Çıkış 5** | Kısım 2: Sayaç > Sayı 1 LED'i | **PB11** | GPIO_Output | No-Pull |
| **Çıkış 6** | Kısım 2: Sayı 1 == Sayaç LED'i | **PB12** | GPIO_Output | No-Pull |

> ⚠️ **Önemli İpucu (Pull-Down):** Uygulama kartındaki anahtarlar açıldığında giriş pinleri havada (*floating*) kalıp gürültüden etkilenmesin diye GPIO konfigürasyonunda `GPIO_PULLDOWN` seçilmesi tavsiye edilir.

---

## 📌 1. Kısım: 3-Bit İşaretsiz Sayı Karşılaştırıcı

* **Dosya:** [`Deney1_Kisim1_main.c`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/02_Deney1_Cozumleri_ve_Kodlar/Deney1_Kisim1_main.c)
* **Mantık:** 
  6 anahtardan okunan ikilik basamaklar bitwise kaydırma (`<<`) ve VEYA (`|`) operatörleri ile birleştirilir:
  $$\text{Sayı 1} = (G_3 \ll 2) \ | \ (G_2 \ll 1) \ | \ (G_1 \ll 0)$$
  $$\text{Sayı 2} = (G_6 \ll 2) \ | \ (G_5 \ll 1) \ | \ (G_4 \ll 0)$$
* **Karşılaştırma ve LED Durumları:**
  * $\text{Sayı 1} > \text{Sayı 2} \implies \text{Çıkış 1} = 1, \text{Çıkış 2} = 0, \text{Çıkış 3} = 0$
  * $\text{Sayı 1} < \text{Sayı 2} \implies \text{Çıkış 1} = 0, \text{Çıkış 2} = 1, \text{Çıkış 3} = 0$
  * $\text{Sayı 1} == \text{Sayı 2} \implies \text{Çıkış 1} = 0, \text{Çıkış 2} = 0, \text{Çıkış 3} = 1$
* **Örnek Test Senaryoları:**
  * $G_1..G_3 = [1, 0, 1] \implies \text{Sayı 1} = 5$
  * $G_4..G_6 = [1, 1, 0] \implies \text{Sayı 2} = 3$
  * $5 > 3$ olduğundan **Çıkış 1 (PA8) yanar**, diğerleri söner.

---

## 📌 2. Kısım: 3-Saniye İkilik Sayaç ve Karşılaştırıcı

* **Dosya:** [`Deney1_Kisim2_main.c`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/02_Deney1_Cozumleri_ve_Kodlar/Deney1_Kisim2_main.c)
* **Mantık:**
  * 3 adet anahtardan okunan Sayı 1 (0..7) elde edilir.
  * 3 saniyede bir (`HAL_GetTick() - last_tick >= 3000`) 0'dan 7'ye kadar sayıp sonra 0'a dönen sayaç işletilir:
    $$\text{sayac} = (\text{sayac} + 1) \ \& \ 0\text{x}07$$
  * Çıkış 1, 2, 3 LED'leri sayacın ikilik basamaklarını ($b_0, b_1, b_2$) anlık gösterir.
  * Çıkış 4, 5, 6 LED'leri ise Sayı 1 ile Sayaç arasındaki büyüklük ilişkisini gösterir:
    * $\text{Sayı 1} > \text{Sayaç} \implies \text{Çıkış 4} = 1, \text{Çıkış 5} = 0, \text{Çıkış 6} = 0$
    * $\text{Sayı 1} < \text{Sayaç} \implies \text{Çıkış 4} = 0, \text{Çıkış 5} = 1, \text{Çıkış 6} = 0$
    * $\text{Sayı 1} == \text{Sayaç} \implies \text{Çıkış 4} = 0, \text{Çıkış 5} = 0, \text{Çıkış 6} = 1$

---

## 📌 3. Kısım: 3-Bit İkinin Tümleyeni (Two's Complement) Karşılaştırıcı

* **Dosya:** [`Deney1_Kisim3_main.c`](file:///home/nihad/Downloads/ele362/04_Laboratuvar_BIL362L/2026-2027_Guz_Laboratuvar_Calismalari/02_Deney1_Cozumleri_ve_Kodlar/Deney1_Kisim3_main.c)
* **Matematiksel Teori (3-Bit İkinin Tümleyeni):**
  3 bitlik bir ikinin tümleyeni sayısında ağırlıklar: $-2^2, +2^1, +2^0$ yani $-4, +2, +1$'dir:

  | İkilik Kod ($b_2 b_1 b_0$) | İşaretsiz (Unsigned) Karşılığı | İkinin Tümleyeni (Signed) Karşılığı |
  | :---: | :---: | :---: |
  | `000` | 0 | **0** |
  | `001` | 1 | **+1** |
  | `010` | 2 | **+2** |
  | `011` | 3 | **+3 (En büyük pozitif)** |
  | `100` | 4 | **-4 (En küçük negatif)** |
  | `101` | 5 | **-3** |
  | `110` | 6 | **-2** |
  | `111` | 7 | **-1** |

* **Bit Düzeyinde (Bitwise) ve Saf uint8_t Çözüm Mantığı:**
  Föydeki *"Değişkenlerinizi uint8_t veya uint32_t türünde tanımlayınız. Karşılaştırmalarda D02’de gördüğümüz mantıksal işlemleri kullanınız"* kuralına %100 uyum sağlamak için işaret bitleri ve ikilik büyüklük ilişkisi bitwise işlemlerle analiz edilir:
  1. **İşaret Biti Maskeleme:**
     ```c
     uint8_t sign1 = (uint8_t)((sayi1 >> 2) & 0x01);
     uint8_t sign2 = (uint8_t)((sayi2 >> 2) & 0x01);
     ```
  2. **İşaretler Farklıysa (`sign1 != sign2`):**
     İşaret biti `0` olan sayı pozitif, `1` olan sayı negatiftir. Dolayısıyla işaret biti `0` olan sayı **daima büyüktür**!
  3. **İşaretler Aynıysa (`sign1 == sign2`):**
     Hem pozitiflerde ($0 < 1 < 2 < 3$) hem de negatiflerde ($100_2=-4 < 101_2=-3 < 110_2=-2 < 111_2=-1$) ikilik sayısal büyüklük sırası birebir korunduğu için doğrudan `sayi1 > sayi2` karşılaştırması geçerlidir!
  4. **Sayılar Eşitse (`sayi1 == sayi2`):** Eşitlik LED'i (Çıkış 3) yanar.

* **Kritik Test Örneği:**
  * Sayı 1 = `001` ($+1$, $sign1=0$)
  * Sayı 2 = `111` ($-1$, $sign2=1$)
  * $sign1 \neq sign2$ ve $sign1 == 0$ olduğundan **Sayı 1 büyüktür** $\implies$ **Çıkış 1 (PA8) yanar!** (Unsigned bakılsaydı $1 < 7$ sanılırdı, bitwise çözüm hatayı tamamen önler).

---

## 🛠️ STM32CubeIDE'de Canlı Değişken İzleme (Live Expressions) Rehberi

1. Projeyi derleyin (**Ctrl + B**) ve Nucleo kartınızı USB ile bilgisayara bağlayın.
2. Debug modunu başlatın (**F11** veya böcek simgesi).
3. Sağ üst paneldeki **Live Expressions** sekmesine gelin (Görünmüyorsa: *Window -> Show View -> Live Expressions*).
4. `+ Add new expression` butonuna tıklayarak izlemek istediğiniz global değişkenleri ekleyin:
   * `sayi1`
   * `sayi2` (veya `sayac`)
   * `sayi1_signed`
   * `sayi2_signed`
   * `cikis1`, `cikis2`, `cikis3`
5. **Resume (F8)** tuşuna basıp kodu çalıştırın. Uygulama kartındaki anahtarları değiştirdikçe Live Expressions tablosundaki sayıların anlık olarak güncellendiğini hocaya gösterin.

---

## 💻 Kodları STM32CubeIDE Projesine Entegre Etme Seçenekleri

* **Seçenek A (Doğrudan main.c Değişimi - En Hızlı):**
  STM32CubeMX ile projeyi oluşturup kod ürettikten sonra, projenizdeki `Core/Src/main.c` dosyasının içeriğini ilgili kısmın dosyası (`Deney1_Kisim1_main.c` vb.) ile tamamen değiştirip doğrudan derleyebilirsiniz.
* **Seçenek B (Blok Kopyalama):**
  1. Pin ve port makrolarını ile global değişkenleri `/* USER CODE BEGIN PV */` alanına yapıştırın.
  2. `while (1)` içerisindeki algoritmayı projenizdeki `/* USER CODE BEGIN WHILE */` alanına yapıştırın.
  3. Kısım 3 için `decode_twos_complement_3bit` fonksiyonunu `/* USER CODE BEGIN 0 */` alanına ekleyin.

