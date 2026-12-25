// ELE 362 / BIL 326 - Akilli Asansor Sistemi (Proje 2)
// Parametrik 3D Baski CAD Modeli V4 (OpenSCAD)
// - %100 DESTEKSIZ (gercek puruzsuz 45 derece pahlar, 0 overhang uyarisi!)
// - Kabin agirlik merkezinden (CM = 11.1 mm) asilir -> sifir egilme & sifir ray sikismasi!
// - Gercek 28BYJ-48 yuvarlak mil omuzu icin Ø5.4 mm havsa + Ø16 mm genis baski tabani!
// - Ortasi 34 mm acik cift ayakli dik motor braketi!
// Mohammed Nihad Mahmood Mahmood - 231210088

$fn = 72;

kat_yuksekligi = 50;      // ADIM_PER_KAT = 2048, makara D=16mm -> 50.26mm/tur
kule_yukseklik = 216;     // 220x220 tablaya sigar; Kat 3 ustunde 26 mm emniyet payi
kabin_yukseklik = 32;

// 1. ASANSOR KULESI (Sirt ustu Z=0 duzleminde DESTEKSIZ: 104 x 216 x 70 mm)
module asansor_kulesi_baski_konumu() {
    difference() {
        union() {
            cube([104, 4, 70]);                              // Taban flansi (arka Z=0 duz, one 70 mm)
            translate([10, 4, 0]) cube([84, 208, 4]);        // Arka duvar
            translate([10, 4, 4]) cube([4, 208, 50]);        // Sol duvar
            translate([90, 4, 4]) cube([4, 208, 50]);        // Sag duvar
            translate([14, 4, 4]) cube([4, 208, 6]);         // Sol arka ray omuzu
            translate([86, 4, 4]) cube([4, 208, 6]);         // Sag arka ray omuzu
            // On tutucu dudaklar (Y=4..178) + gercek puruzsuz 45 derece ucgen pahlar (Z=30..34)
            translate([14, 4, 34]) cube([4, 174, 4]);
            translate([86, 4, 34]) cube([4, 174, 4]);
            translate([14, 4, 30])
                polyhedron(
                    points=[[0,0,0],[0,174,0],[0,174,4],[0,0,4],[4,0,4],[4,174,4]],
                    faces=[[0,1,2,3],[3,2,5,4],[0,4,5,1],[0,3,4],[1,5,2]]
                );
            translate([90, 4, 30])
                polyhedron(
                    points=[[0,0,0],[0,174,0],[0,174,4],[0,0,4],[-4,0,4],[-4,174,4]],
                    faces=[[0,3,2,1],[3,4,5,2],[0,1,5,4],[0,4,3],[1,2,5]]
                );
            // Kat 0..3 dis isaret cikintilari
            for (k = [0:3]) {
                translate([7, 4 + k * kat_yuksekligi, 0]) cube([3, 3, 54]);
                translate([94, 4 + k * kat_yuksekligi, 0]) cube([3, 3, 54]);
            }
            // Ust motor tavani
            translate([10, 212, 0]) cube([84, 4, 54]);
        }
        // 34 mm genisliginde one acik U-tipi ip yarigi
        translate([34, 211, 10]) cube([34, 6, 46]);
        // Dik motor braketi icin 2x M3 civata deligi (56 mm aralik: X=24 ve X=80, Z=14)
        translate([24, 211, 14]) rotate([-90, 0, 0]) cylinder(h=6, d=3.4);
        translate([80, 211, 14]) rotate([-90, 0, 0]) cylinder(h=6, d=3.4);
    }
}

// 2. ASANSOR KABINI (Sirt ustu DESTEKSIZ, Agirlik Merkezi Hizali: 74 x 32 x 30 mm)
module asansor_kabini_baski_konumu() {
    difference() {
        union() {
            translate([5, 0, 0]) cube([64, kabin_yukseklik, 3]);
            translate([0, 0, 0]) cube([5, kabin_yukseklik, 16]);
            translate([69, 0, 0]) cube([5, kabin_yukseklik, 16]);
            translate([5, 0, 3]) cube([64, 3, 27]);
            translate([5, kabin_yukseklik - 3, 3]) cube([64, 3, 27]);
            translate([5, 3, 3]) cube([3, kabin_yukseklik - 6, 27]);
            translate([66, 3, 3]) cube([3, kabin_yukseklik - 6, 27]);
        }
        // Agirlik merkezi (Z=11.1 mm) hizasinda cift ip baglama deligi (sifir egilme!)
        translate([33.6, kabin_yukseklik - 4, 11.1]) rotate([-90, 0, 0]) cylinder(h=5, d=3.2);
        translate([40.4, kabin_yukseklik - 4, 11.1]) rotate([-90, 0, 0]) cylinder(h=5, d=3.2);
    }
}

// 3. 28BYJ-48 MAKARASI (Genis Ø16mm taban + Ø5.4mm mil omuz havsasi + cift 45° pah + ip deligi: 26x26x28 mm)
module step_motor_makarasi() {
    difference() {
        union() {
            cylinder(h=7, d=16);                               // Genis Ø16mm taban (~178 mm2 yapisma!)
            translate([0, 0, 7]) cylinder(h=5, d1=16, d2=26);  // 45 derece arka pah
            translate([0, 0, 12]) cylinder(h=2, d=26);         // Arka flans
            translate([0, 0, 14]) cylinder(h=7, d=16);         // D=16mm tambur (Z_kule=17..24 mm)
            translate([0, 0, 21]) cylinder(h=5, d1=16, d2=26); // 45 derece on pah
            translate([0, 0, 26]) cylinder(h=2, d=26);         // On flans
        }
        // Gercek 28BYJ-48 mil dibindeki yuvarlak omuz icin Ø5.4 mm havsa (Z=0..2 mm)
        translate([0, 0, -0.5]) cylinder(h=2.5, d=5.4);
        // Cift duz (Double-D) mil kavrama kanali (Z=2..28 mm)
        intersection() {
            translate([0, 0, 1.9]) cylinder(h=27, d=5.2);
            translate([-3, -1.6, 1.9]) cube([6, 3.2, 27]);
        }
        // On flansta gercek ip gecirme ve dugumleme deligi
        translate([10.5, 0, 22]) cylinder(h=8, d=2.4);
    }
}

// 4. ACIK AYAKLI DIK MOTOR BRAKETI (Sirtustu DESTEKSIZ, Puruzsuz 45° Destekli: 72 x 46 x 28 mm)
module motor_braketi_baski_konumu() {
    difference() {
        union() {
            cube([72, 46, 3]);                               // Dikey motor plakasi
            translate([0, 0, 3]) cube([18, 4, 25]);          // Sol ayak
            translate([52, 0, 3]) cube([20, 4, 25]);         // Sag ayak (ortasi 34 mm ACIK!)
            for (gx = [0, 69]) {
                translate([gx, 4, 3])
                    polyhedron(
                        points=[[0,0,0],[3,0,0],[3,15.5,0],[0,15.5,0],[0,0,15.5],[3,0,15.5]],
                        faces=[[0,1,2,3],[0,4,5,1],[1,5,2],[0,3,4],[3,2,5,4]]
                    );
            }
        }
        translate([28, 24, -1]) cylinder(h=5, d=11);         // Mil yaka deligi (-8 mm X ofset)
        translate([10.5, 32, -1]) cylinder(h=5, d=3.4);      // 28BYJ-48 sol M3 (+8 mm Y ofset)
        translate([45.5, 32, -1]) cylinder(h=5, d=3.4);      // 28BYJ-48 sag M3 (35.0 mm aralik)
        translate([8, -1, 14]) rotate([-90, 0, 0]) cylinder(h=6, d=3.4);
        translate([64, -1, 14]) rotate([-90, 0, 0]) cylinder(h=6, d=3.4);
    }
}

asansor_kulesi_baski_konumu();
translate([115, 0, 0]) asansor_kabini_baski_konumu();
translate([115, 50, 0]) motor_braketi_baski_konumu();
translate([140, 125, 0]) step_motor_makarasi();
