# ELE362 / BİL326L - Deney 4 Donanım Bağlantı ve Test Rehberi

Bu rehber, Deney 4'teki (UART & Timer) kısımların fiziksel bağlantılarını, STM32CubeIDE ayarlarını ve Live Expressions değişkenlerini adım adım açıklar.

---

## Öğrenci Bilgisi ve Numarası
- **Öğrenci No:** `231210088`
- **Sıralı Basamaklar:** `[2, 3, 1, 2, 1, 0, 0, 8, 8]`
- **İkilik (Binary) Karşılıkları (4 LED Gösterimi):**
  1. `2` -> `0010` (LED2 yanar)
  2. `3` -> `0011` (LED1, LED2 yanar)
  3. `1` -> `0001` (LED1 yanar)
  4. `2` -> `0010` (LED2 yanar)
  5. `1` -> `0001` (LED1 yanar)
  6. `0` -> `0000` (Tüm LED'ler söner)
  7. `0` -> `0000` (Tüm LED'ler söner)
  8. `8` -> `1000` (LED4 yanar)
  9. `8` -> `1000` (LED4 yanar)

---

## 1. Kısım: Donanımsal USART4 (TX) ve USART5 (RX) Kesmeli Haberleşme
- **Proje Klasörü:** `LAB4_Kisim1` (veya `LAB4` projesinde `AKTIF_KISIM = 1`)
- **Fiziksel Bağlantılar:**
  - **UART Jumper Bağlantısı:**
    - Verici (USART4 TX): `PC10` (Morpho CN7 pin 1)
    - Alıcı (USART5 RX): `PD2` (Morpho CN7 pin 4)
    - Tek bir dişi-dişi jumper kablosu ile `PC10` ile `PD2` pinlerini birbirine bağlayınız.
    *(Alternatif donanım pinleri: `PA0` (CN8 pin 1 / A0) ile `PB4` (CN9 pin 6 / D5) de tanımlanmıştır).*
  - **LED Bağlantıları (Uygulama Kartı J1 Konnektörü -> Nucleo):**
    - LED1 (Bit 0): `PA8`
    - LED2 (Bit 1): `PA9`
    - LED3 (Bit 2): `PA10`
    - LED4 (Bit 3): `PB10`
- **Çalışma Prensibi:**
  - `TIM1` zamanlayıcısı 2 saniye aralıklarla kesme (`HAL_TIM_PeriodElapsedCallback`) üretir.
  - Her 2 saniyede bir `HAL_UART_Transmit_IT(&huart4, ...)` çağrılarak sıradaki rakam Even Parity ve 1000 Baud ile gönderilir.
  - Alıcı `USART5` veriyi `HAL_UART_Receive_IT` ile kesme modunda okur ve `HAL_UART_RxCpltCallback` fonksiyonunda `ikilikgoster(gelenveri)` ile LED'lere yansıtır.
- **Live Expressions Değişkeni:**
  - `gelenveri`: Okunan anlık rakamı (2, 3, 1, 2, 1, 0, 0, 8, 8) gerçek zamanlı gösterir.
  - `gonderilenindeks`: Gönderim dizisinin indeksini (0..8) gösterir.

---

## 2. Kısım: Yazılımsal Bit-Banging UART (TX) ve Donanımsal USART5 (RX)
- **Proje Klasörü:** `LAB4_Kisim2` (veya `LAB4` projesinde `AKTIF_KISIM = 2`)
- **Fiziksel Bağlantılar:**
  - **UART Jumper Bağlantısı:**
    - Yazılımsal TX Çıkışı: `PC10` (Morpho CN7 pin 1)
    - Donanımsal RX Girişi: `PD2` (Morpho CN7 pin 4)
    - **Not:** 1. Kısım'daki jumper kablosunu sökmenize gerek yoktur! `PC10` -> `PD2` bağlantısı aynen geçerlidir.
  - **LED Bağlantıları:**
    - Bit 0: `PA8`, Bit 1: `PA9`, Bit 2: `PA10`, Bit 3: `PB10`
- **Çalışma Prensibi:**
  - Hat varsayılan olarak HIGH (1 / bosta) tutulur.
  - `TIM1` zamanlayıcısı her 2 saniyede bir yeni çerçevenin iletimini tetikler.
  - Çerçeve toplam 11 bitten oluşur:
    1. Başlangıç biti: `0` (LOW)
    2. 8 Veri biti: LSB'den MSB'ye (D0..D7)
    3. Çift Eşlik biti (Even Parity): `D0 ^ D1 ^ ... ^ D7` (Verideki 1 sayısı tekse 1, çiftse 0)
    4. Bitiş biti: `1` (HIGH)
  - `TIM3` zamanlayıcısı (1000 Baud için her 1 ms'de bir) sıradaki biti `kanalyaz` fonksiyonu ile hatta aktarır. Çerçeve bitince `TIM3` durdurulur ve hat HIGH kalır.
  - Donanımsal `USART5` alıcısı standart UART modunda veriyi eksiksiz çözümler, çift eşlik kontrolünü yapar ve LED'lerde gösterir.
- **Live Expressions Değişkeni:**
  - `gelenveri`: Okunan anlık rakam.

---

## 3. Kod ve Slayt Uyumluluğu Güvencesi
- **Yasaklı Fonksiyonlar:** Kodlarda `HAL_GetTick()`, `HAL_Delay()` veya ders kapsamı dışı yardımcı kütüphaneler **kesinlikle kullanılmamıştır**.
- **Zamanlama Mimarisi:** Tüm zamanlama ve gecikmeler föy ve D09/D10 slaytlarında öğretildiği gibi doğrudan donanımsal zamanlayıcılar (`TIM1`, `TIM3`) ve kesme geri çağrımları (`HAL_TIM_PeriodElapsedCallback`, `HAL_UART_RxCpltCallback`) ile gerçekleştirilmiştir.
- **İsimlendirme Kuralları:** Değişken ve özel fonksiyon isimlerinde alt çizgi kullanılmamış, tamamı kurallara uygun Türkçe küçük harflerle oluşturulmuştur (`gelenveri`, `gonderilenindeks`, `ogrencino`, `ikilikgoster`, `kanalyaz`).
- **Derleme Durumu:** Tüm projeler (`LAB4_Kisim1`, `LAB4_Kisim2`, `LAB4`) sıfır hata ve sıfır uyarı ile derlenmiş olup `.elf` çıktıları `Debug/` dizinlerinde hazırdır.
