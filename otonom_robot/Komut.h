// =============================================================================
//  Komut.h – Bluetooth (HC-05) / Seri port komut çözücü
//  Android'deki "Arduino Bluetooth RC Car" tarzı uygulamalar tek harf gönderir:
//    F ileri, B geri, L sol, R sağ, G ileri-sol, I ileri-sağ, S dur
//    0-9 hız kademesi, q tam hız
//  Ek komutlar (bu proje için):
//    M -> modu değiştir,  X -> acil stop,  ? -> durum raporu
// =============================================================================
#pragma once

enum KomutTipi {
  KMT_YOK, KMT_ILERI, KMT_GERI, KMT_SOL, KMT_SAG, KMT_ILERI_SOL, KMT_ILERI_SAG,
  KMT_DUR, KMT_HIZ, KMT_MOD, KMT_ACIL_STOP, KMT_DURUM
};

struct Komut {
  KomutTipi tip;
  int deger;      // KMT_HIZ için 0-255
};

Komut komutCoz(char c);   // Donanımsız, test edilebilir
