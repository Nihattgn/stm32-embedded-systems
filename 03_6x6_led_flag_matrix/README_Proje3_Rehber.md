# Proje 3: 6×6 LED Matrisi ile Bayrak Gösterimi Teknik Kılavuzu

**Ders:** TOBB ETÜ ELE 362 / BİL 326 - Güz 2026-2027  
**Bileşen:** Proje 3 (30 Puan)  
**Hedef Kart:** STM32 Nucleo-F091RC  

---

## 1. Şekil 1 Polaritesi ve Donanım Kurulum Seçenekleri

Şartnamedeki Şekil 1 incelendiğinde diyot yönleri kesin olarak şu şekildedir:
* **Satırlar (`R0..R5`, soldan gelen yatay hatlar):** LED'lerin **KATOT (`-`, kısa bacak)** uçlarına bağlıdır → Satırı açmak için **`LOW (0V)`**, kapatmak için **`HIGH (3.3V)`** uygulanır.
* **Sütunlar (`C0..C5`, üstten gelen dikey hatlar):** LED'lerin **ANOT (`+`, uzun bacak)** uçlarına bağlıdır → LED'i yakmak için **`HIGH (3.3V)`**, söndürmek için **`LOW (0V)`** uygulanır.
* **Kural:** Matris doğrudan **12 GPIO** ile sürülür; shift register (`74HC595`) veya LED sürücü entegresi kullanılmaz.

### Önerilen Kurulum: Çakışmasız CN10 + Tek 830'luk Breadboard Geniş Yerleşim
🗺️ Çakışmasız CN10 Pin Haritası: [cn10_cakismasiz_pin_haritasi.png](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/03_Proje3_6x6_Bayrak_Matrisi/cn10_cakismasiz_pin_haritasi.png)
🖼️ Breadboard Yerleşim Şeması: [tek_breadboard_6x6_genis_kurulum_semasi.jpg](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/03_Proje3_6x6_Bayrak_Matrisi/tek_breadboard_6x6_genis_kurulum_semasi.jpg)
🎨 5 Bayrak Görsel Rehberi: [bayrak_desenleri_6x6_gorsel_rehber.png](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/03_Proje3_6x6_Bayrak_Matrisi/bayrak_desenleri_6x6_gorsel_rehber.png)

Tek 830'luk breadboard üzerinde LED gövdeleri gerçek `6×6` kare ızgara düzeninde durur (`R0=a, R1=c, R2=e` üst yarıda; `R3=f, R4=h, R5=j` alt yarıda), `C0..C5` uzun bacakları ise `4, 14, 24, 34, 44, 54` sütunlarına hizalanır (her sütunda `d→g` köprüsü + **330 Ω** akım sınırlama direnci).

**Proje 1 ve Proje 2 kablolarını hiç sökmeden** (`A0..A5`, `D2..D12` boş kalır), breadboard'dan çıkan 12 kablo ucu doğrudan sağ Morpho (**CN10**) üzerindeki boş pinlere bağlanır:

| Matris Hattı | Polarite | STM32 Pin | CN10 Morpho Pin | Arduino Hizası / Açıklama |
| :--- | :--- | :--- | :--- | :--- |
| `C0`..`C5` (Sütun 0..5) | **ANOT (+)** (Aktif HIGH) | `PC9, PB8, PB9, PC8, PC6, PC5` | `Pin 1, 3, 5, 2, 4, 6` | `CN10` en üst `3×2` blok (`PB8=D15`, `PB9=D14`), `330 Ω` seri |
| `R0` (Satır 0 — `a`) | **KATOT (-)** (Aktif LOW) | `PB11` | `Pin 18` (Dış sağ) | `D10` hizası dış sağ (**sonra Pin 20 `GND`'yi atla**) |
| `R1`..`R5` (Satır 1..5 — `c..j`) | **KATOT (-)** (Aktif LOW) | `PB2, PB1, PB15, PB14, PB13` | `Pin 22, 24, 26, 28, 30` | `D8` hizasından aşağı 5 ardışık dış pin (`Pin 32 AGND` üstü) |
| Bayrak Değişimi | Falling Edge EXTI | `PC13` | B1 (Dahili Mavi Buton) | `0 → 1 → 2 → 3 → 4 → 0` döngüsel |

> ⚠️ **Güvenlik:** `C0..C5` (`Pin 1..6`) bloğunun hemen altında `Pin 7 (AVDD)` ve `Pin 8 (U5V = +5V!)`; `R0 (Pin 18)` ile `R1 (Pin 22)` arasında `Pin 20 (GND)` ve `R5 (Pin 30)` altında `Pin 32 (AGND)` bulunur — bu güç/toprak pinlerine kesinlikle bağlamayın.

*(Eski genel kurulum şemaları: [breadboard_6x6_semasi.png](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/03_Proje3_6x6_Bayrak_Matrisi/breadboard_6x6_semasi.png) (3 breadboard), [breadboard_2li_830.png](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/03_Proje3_6x6_Bayrak_Matrisi/breadboard_2li_830.png) (2 breadboard), [breadboard_1li_830.png](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/03_Proje3_6x6_Bayrak_Matrisi/breadboard_1li_830.png) (blok dizilim). Güncel çakışmasız harita için [cn10_cakismasiz_pin_haritasi.png](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/03_Proje3_6x6_Bayrak_Matrisi/cn10_cakismasiz_pin_haritasi.png) ve 5 bayrak görseli için [bayrak_desenleri_6x6_gorsel_rehber.png](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/03_Proje3_6x6_Bayrak_Matrisi/bayrak_desenleri_6x6_gorsel_rehber.png) dosyalarına bakın.)*

---

## 2. Donanımsal TIM3 / TIM7 Zamanlaması ve POV

* **TIM3 (`2 ms` Kesmeli Tarama):** `PSC = 47999, ARR = 1` ile her `2 ms`'de bir satır değiştirilir; `HAL_Delay()` / `HAL_GetTick()` kullanılmaz.
* **Tam Kare Süresi:** `6 × 2 ms = 12 ms` → **`83.3 Hz`** yenileme hızı (gözün ~50 Hz titreşim eşiğinin üzerinde kesintisiz görüntü).
* **TIM7 (`200 ms` Ark Koruması):** `PC13` EXTI13 düşen kenar basışlarında donanımsal tek-seferlik debounce kilidi sağlar.
* **Ghosting Önleme (`satirlarikapat()`):** Bir sonraki satıra geçmeden önce tüm satır katotları `HIGH`, sütun anotları `LOW` yapılır.
* **Live Expressions:** `aktifbayrak` (`0..4`), `aktifsatir` (`0..5`).

---

## 3. Zorunlu 5 Bayrağın 6×6 Tasarım Gerekçeleri ve RGB Kısıtı

```text
  0: TÜRKİYE                 1: JAPONYA                 2: ARJANTİN
   C0 C1 C2 C3 C4 C5          C0 C1 C2 C3 C4 C5          C0 C1 C2 C3 C4 C5
R0  .  X  X  .  .  .      R0  .  .  .  .  .  .      R0  X  X  X  X  X  X
R1  X  .  .  .  X  .      R1  .  .  X  X  .  .      R1  X  X  X  X  X  X
R2  X  .  .  X  X  X      R2  .  X  X  X  X  .      R2  .  .  X  X  .  .
R3  X  .  .  .  X  .      R3  .  X  X  X  X  .      R3  .  .  X  X  .  .
R4  .  X  X  .  .  .      R4  .  .  X  X  .  .      R4  X  X  X  X  X  X
R5  .  .  .  .  .  .      R5  .  .  .  .  .  .      R5  X  X  X  X  X  X

  3: İNGİLTERE               4: DANİMARKA
   C0 C1 C2 C3 C4 C5          C0 C1 C2 C3 C4 C5
R0  .  .  X  X  .  .      R0  .  X  .  .  .  .
R1  .  .  X  X  .  .      R1  .  X  .  .  .  .
R2  X  X  X  X  X  X      R2  X  X  X  X  X  X
R3  X  X  X  X  X  X      R3  .  X  .  .  .  .
R4  .  .  X  X  .  .      R4  .  X  .  .  .  .
R5  .  .  X  X  .  .      R5  .  X  .  .  .  .
```

> **RGB LED Kısıtı Notu:** Şekil 1 yalnızca 6+6=12 pinli tek-diyotlu (monokrom) bir matris yapısını zorunlu tutmaktadır; 36 adet tam RGB LED ayrı ayrı R-G-B kanallarıyla sürülseydi 24 GPIO gerekirdi (`12 GPIO` sınırını aşar). Bu nedenle her bayrağın temel geometrik kimliği 6×6 tek renk matrise uyarlanmış (Arjantin yatay şerit + Mayıs Güneşi, İngiltere ortalı haç, Danimarka sola kayık C1 İskandinav haçı, Türkiye hilal + artı yıldız, Japonya yuvarlatılmış merkez disk), donanımda ise farklı renkli tek-diyot LED yerleşimi veya tek renk yüksek kontrastlı matris kullanımı uygun görülmüştür.
