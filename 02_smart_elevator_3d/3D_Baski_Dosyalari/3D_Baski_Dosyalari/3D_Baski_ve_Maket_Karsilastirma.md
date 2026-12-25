# Proje 2: 3D Baskı Kiti (V4 — Son Doğrulanmış Üretim Sürümü) vs. El Yapımı Karton Maket

Şartname (*Projeguz2026.pdf*, Sayfa 2) *"Asansör sistemi olarak herhangi bir kutu ve katların belli olduğu bir platform kullanılmalıdır. Basit bir platform yeterli olacaktır"* dediği için iki yöntem de **tam puan açısından eşdeğerdir**.

---

## V4 Son Mühendislik Kontrolleriyle Gelen 4 Ek İyileştirme
1. **Kabin Ağırlık Merkezi (CM) Dengelemesi (`0.15 mm` Hassasiyet):**
   * Kabin derinliği `30 mm` (iç boşluk `27 mm` → içine 1 TL bozuk para düz oturur!) olarak optimize edildi.
   * Çift ip bağlama deliği kabinin tam kütle merkezi (`Z_kabin = 11.1 mm`) hizasına taşındı; böylece kabin asılıyken **öne devrilmez ve raylarda kasılma (drawer binding) yapmaz**, boşken bile yağ gibi kayar!
2. **Gerçek `28BYJ-48` Mil Omuzu Havsası (`Ø5.4 mm`, ilk `2 mm`):**
   * Gerçek `28BYJ-48` metal milinin ilk `1.5–2 mm`'si düzlenmemiş tam yuvarlaktır. [03_step_motor_makarasi.stl](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/02_Proje2_Akilli_Asansor/3D_Baski_Dosyalari/03_step_motor_makarasi.stl) dibine **`Ø5.4 mm × 2.0 mm` yuvarlak havsa** açılarak makaranın mile sonuna kadar tam oturması sağlandı.
3. **2 Kat Geniş Makara Baskı Tabanı (`97.5 mm²` → `~178 mm²`):**
   * Makaranın tablaya basan alt çapı `Ø16.0 mm`'ye çıkarıldı; Brim (etek) açmadan bile baskı tablasına sağlam tutunur.
4. **Gerçek Pürüzsüz `45°` Pahlar ve Bayraklar (Sıfır Overhang Uyarısı):**
   * Kule ray dudaklarındaki ve motor braketindeki basamaklı pahlar **gerçek düz `45°` üçgen prizmalara** çevrildi. Tüm 4 `.stl` dosyasında `4.2 mm`'den geniş tek bir `>45°` sarkıntı (`overhang`) yoktur!

---

## 3D Baskı Dosyaları ve Dilimleyici (Slicer) Ayarları

Tüm `.stl` dosyaları **baskı tablasına doğrudan koyup hiç döndürmeden dilimlenecek (print-ready)** pozisyonda kaydedilmiştir:

| Dosya | Açıklama | Baskı Boyutu (X × Y × Z mm) | Taban Teması | Destek |
| :--- | :--- | :---: | :---: | :---: |
| [01_asansor_kulesi.stl](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/02_Proje2_Akilli_Asansor/3D_Baski_Dosyalari/01_asansor_kulesi.stl) | Düz sırtlı, `34 mm` U-yarıklı, pürüzsüz `45°` raylı kule | `104 × 216 × 70` | `18.300 mm²` | **YOK** |
| [02_asansor_kabini.stl](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/02_Proje2_Akilli_Asansor/3D_Baski_Dosyalari/02_asansor_kabini.stl) | Sırtüstü yatık, CM dengeli, `1 TL` uyumlu kabin | `74 × 32 × 30` | `2.368 mm²` | **YOK** |
| [03_step_motor_makarasi.stl](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/02_Proje2_Akilli_Asansor/3D_Baski_Dosyalari/03_step_motor_makarasi.stl) | Geniş tabanlı, havsalı, çift `45°` pahlı, ip delikli makara | `26 × 26 × 28` | `178 mm²` | **YOK** |
| [04_motor_braketi.stl](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/02_Proje2_Akilli_Asansor/3D_Baski_Dosyalari/04_motor_braketi.stl) | Ortası `34 mm` açık çift ayaklı, `-8 mm` ofsetli dik braket | `72 × 46 × 28` | `3.168 mm²` | **YOK** |

* **Dilimleyici Ayarları:** PLA · `0.20 mm` katman · Kule/Kabin/Braket `%15–20` doluluk · Makara `%40` doluluk · **Support: OFF**
* **Montaj Sırası:**
  1. Kabini üstteki `34 mm`'lik açıklıktan önden ray kanalına oturtup aşağı bırakın.
  2. `28BYJ-48` motoru (mavi kablo kutusu **yukarı** bakacak şekilde) 2 adet `M3×10` civata ile `04_motor_braketi.stl` arka yüzüne sabitleyin.
  3. Makarayı (`Ø16 mm` geniş havsalı ucu motora bakacak şekilde) yatay mile sonuna kadar geçirin; ipi ön flanştaki delikten geçirip düğümleyin ve sağ kenarından aşağı sarkacak şekilde birkaç tur sarın.
  4. Braketi 2 adet `M3×10` civata ile kule tavanındaki `56 mm` aralıklı deliklere sabitleyin; ipi ortadaki `34 mm` açık yarıktan indirip kabin tavanındaki iki delikten geçirerek kabin içinde düğümleyin.
* **OpenSCAD Kaynak Kodu:** [asansor_3d_parametrik.scad](file:///home/nihad/Downloads/ele362/06_Projeler/Proje_Dokumanlari_ve_Kaynaklar/2026-2027_Donem_Projesi/02_Proje2_Akilli_Asansor/3D_Baski_Dosyalari/asansor_3d_parametrik.scad)
