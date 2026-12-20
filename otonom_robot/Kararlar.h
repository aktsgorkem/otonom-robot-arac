// =============================================================================
//  Kararlar.h – Donanımdan bağımsız karar fonksiyonları
//  Bu fonksiyonlar pin okumaz / yazmaz. Bu yüzden bilgisayarda test edilebilir.
// =============================================================================
#pragma once

enum KacisYonu { YON_ILERI, YON_SOL, YON_SAG, YON_GERI_DON };

// Üç yöndeki mesafeye göre nereye gidileceğine karar verir.
// mesafe < 0  -> ölçüm yok / menzil dışı (boş kabul edilir)
KacisYonu kacisYonuSec(float sol, float on, float sag, float yakinEsik);

// Çizgi sensörlerinden konum hatası üretir.
//   sol orta sag  ->  hata
//    0   1   0   ->   0   (tam ortada)
//    1   1   0   ->  -1   (çizgi hafif solda)
//    1   0   0   ->  -2   (çizgi çok solda)
//    0   1   1   ->  +1
//    0   0   1   ->  +2
//    0   0   0   ->  çizgi kayboldu: son bilinen yöne en sert hata (±3)
//    1   1   1   ->   0   (kavşak / durma çizgisi)
int cizgiHatasi(bool sol, bool orta, bool sag, int sonHata);

// Bir değeri [alt, ust] aralığına sıkıştırır
int sinirla(int deger, int alt, int ust);

// Taban hız + düzeltme ile iki motor hızını hesaplar (diferansiyel sürüş)
void diferansiyelHiz(int taban, float duzeltme, int &sol, int &sag);
