# ELE362 / BİL326L - Deney 3 Donanım Bağlantı ve Test Rehberi

Bu rehber, Deney 3'teki 3 farklı kısmın fiziksel bağlantılarını, STM32CubeIDE ayarlarını ve Live Expressions değişkenlerini adım adım açıklar.

---

## Öğrenci Bilgisi ve Numarası
- **Öğrenci No:** `231210088`
- **Sıralı Basamaklar ve Süreler:**
  1. Basamak: `2` -> 2 saniye (`0010`)
  2. Basamak: `3` -> 3 saniye (`0011`)
  3. Basamak: `1` -> 1 saniye (`0001`)
  4. Basamak: `2` -> 2 saniye (`0010`)
  5. Basamak: `1` -> 1 saniye (`0001`)
  6. Basamak: `0` -> 1 saniye (`0000`)
  7. Basamak: `0` -> 1 saniye (`0000`)
  8. Basamak: `8` -> 8 saniye (`1000`)
  9. Basamak: `8` -> 8 saniye (`1000`)

---

## 1. Kısım: Öğrenci Numarası Binary LED Gösterimi (TIM1)
- **Proje Klasörü:** `LAB3_Kisim1` (veya `LAB3` içinde `AKTIF_KISIM = 1`)
- **Fiziksel Bağlantılar:**
  - **Uygulama Kartı J1 Konnektörü -> Nucleo:**
    - LED1 (Bit 0): `PA8`
    - LED2 (Bit 1): `PA9`
    - LED3 (Bit 2): `PA10`
    - LED4 (Bit 3): `PB10`
  - **Mavi Buton B1:** `PC13` (Nucleo üzerinde yerleşik)
- **Çalışma Şekli:**
  - Kart başladığında `231210088` numarasının basamakları sırasıyla LED'lerde belirtilen süreler kadar yanar.
  - `PC13` butonuna basıldığında tüm LED'ler söner ve sayaç durur.
  - Tekrar basıldığında döngü en baştan (2 rakamı ve 2 saniye) başlar.
- **Live Expressions'a Eklenecek Değişkenler:**
  - `basamak_sayaci`: O an gösterilen basamak no (1'den 9'a kadar).
  - `digit_idx`: Basamak dizisi indeksi (0'dan 8'e kadar).

---

## 2. Kısım: 1 kHz PWM ve 5s Cooldown (TIM3)
- **Proje Klasörü:** `LAB3_Kisim2` (veya `LAB3` içinde `AKTIF_KISIM = 2`)
- **Fiziksel Bağlantılar:**
  - **PWM Çıkışı:** `PA6` (Nucleo Arduino CN9 / D12 pini)
  - `PA6` pininden çıkan dişi-dişi jumper kablosunu uygulama kartındaki bir LED'e bağlayınız (örneğin `PA8` LED'ine).
  - **Mavi Buton B1:** `PC13`
- **Çalışma Şekli:**
  - Başlangıçta Duty Cycle = %40'tır (LED orta parlaklıkta).
  - `PC13`'e basıldığında Duty %5 artar (%45, %50... %100) ve LED parlaklığı artar.
  - Bir artış yapıldıktan sonraki **5 saniye boyunca** butona basılsa bile değişiklik dikkate alınmaz.
  - Duty %100 iken basılırsa Duty %5'e döner (LED en kısık hale gelir).
- **Live Expressions'a Eklenecek Değişkenler:**
  - `duty_cycle`: Güncel PWM doluluk oranı (%40, %45...).

---

## 3. Kısım: 10s PWM + PA5 Aynalama + 13s Input Capture (TIM3 & TIM2)
- **Proje Klasörü:** `LAB3_Kisim3` (veya `LAB3` içinde `AKTIF_KISIM = 3`)
- **Fiziksel Bağlantılar:**
  - **PWM Çıkış Pini:** `PA6` (TIM3 Channel 1)
  - **Input Capture Giriş Pini:** `PA0` (TIM2 Channel 1 - Arduino CN8 / A0 pini)
  - **Jumper Bağlantısı:** `PA6` pini ile `PA0` pinini birbirine tek bir jumper kablo ile bağlayınız.
  - **Dahili Yeşil LED:** `PA5` (LD2, Nucleo üzerinde) - PWM sinyalini kesmeler üzerinden birebir aynalar.
  - **Mavi Buton B1:** `PC13`
- **Çalışma Şekli:**
  - PWM periyodu 10 saniyedir, başlangıç Duty = %10'dur (1 saniye HIGH, 9 saniye LOW).
  - `PA5` üzerindeki yeşil LED 1 saniye yanıp 9 saniye söner.
  - `PC13`'e basıldığında Duty %5 artar (%15 -> 1.5s yanar, 8.5s söner). 5 saniye kuralı yoktur.
  - Duty %100'e ulaşıp tekrar basıldığında %5'e döner.
  - TIM2 (13 saniye taşma periyotlu) `PA0` üzerinden yükselen ve alçalan tüm kenarları yakalar.
- **Live Expressions'a Eklenecek Değişkenler:**
  - `duty_cycle`: Güncel doluluk oranı (%10, %15...).
  - `gecen_sure_ms`: İki kenar arasında geçen süre (ms cinsinden; 1000, 9000 vb.).
  - `high_sure_ms`: Ölçülen HIGH darbe süresi (ms cinsinden; 1000, 1500, 2000...).
  - `low_sure_ms`: Ölçülen LOW bekleme süresi (ms cinsinden; 9000, 8500, 8000...).

---

## Derleme ve Yükleme Durumu
Tüm projeler STM32CubeIDE GCC derleyicisi ile test edilmiş ve sıfır hata/sıfır uyarı ile başarıyla derlenerek ELF ikili dosyaları (`LAB3_Kisim1.elf`, `LAB3_Kisim2.elf`, `LAB3_Kisim3.elf`, `LAB3.elf`) oluşturulmuştur.
