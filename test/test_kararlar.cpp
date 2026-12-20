// Karar fonksiyonlarının bilgisayarda testi:
//   ./testleri_calistir.sh
#include <cstdio>
#include <cmath>
#include "Kararlar.h"
#include "PID.h"
#include "Komut.h"

int hata = 0;
#define KONTROL(x, m) do { if(!(x)) { printf("HATA: %s\n", m); hata++; } else printf("  ok: %s\n", m); } while(0)

int main()
{
  printf("Engelden kacma yonu\n");
  KONTROL(kacisYonuSec(10, 50, 10, 25) == YON_ILERI, "On acik -> ileri");
  KONTROL(kacisYonuSec(80, 15, 30, 25) == YON_SOL,   "Sol daha bos -> sol");
  KONTROL(kacisYonuSec(30, 15, 90, 25) == YON_SAG,   "Sag daha bos -> sag");
  KONTROL(kacisYonuSec(12, 10, 8, 25)  == YON_GERI_DON, "Uc taraf kapali -> geri don");
  KONTROL(kacisYonuSec(-1, 15, 40, 25) == YON_SOL,   "Sol menzil disi = cok bos -> sol");
  KONTROL(kacisYonuSec(20, -1, 20, 25) == YON_ILERI, "On menzil disi -> ileri");

  printf("Cizgi hatasi\n");
  KONTROL(cizgiHatasi(0,1,0,0) == 0,  "Ortada -> 0");
  KONTROL(cizgiHatasi(1,1,0,0) == -1, "Hafif solda -> -1");
  KONTROL(cizgiHatasi(1,0,0,0) == -2, "Cok solda -> -2");
  KONTROL(cizgiHatasi(0,0,1,0) == 2,  "Cok sagda -> +2");
  KONTROL(cizgiHatasi(0,0,0,-2) == -3, "Kayboldu, son solda -> -3");
  KONTROL(cizgiHatasi(0,0,0,1) == 3,   "Kayboldu, son sagda -> +3");

  printf("Diferansiyel hiz\n");
  int s, g;
  diferansiyelHiz(130, -50, s, g);
  KONTROL(s == 80 && g == 180, "Cizgi solda: sol yavas, sag hizli");
  diferansiyelHiz(200, 100, s, g);
  KONTROL(s == 255 && g == 100, "255'te sinirlanir");

  printf("PID\n");
  PID p(2.0, 0.0, 0.0, 100);
  KONTROL(fabs(p.hesapla(10, 0.01) - 20) < 1e-4, "Sadece P: 2 x 10 = 20");
  KONTROL(fabs(p.hesapla(100, 0.01) - 100) < 1e-4, "Cikis limiti 100");
  PID d(0, 0, 1.0, 1000);
  d.hesapla(0, 0.01);
  KONTROL(fabs(d.hesapla(1, 0.01) - 100) < 1e-3, "D terimi: (1-0)/0.01 = 100");
  PID i(0, 10.0, 0, 50);
  for (int k = 0; k < 1000; k++) i.hesapla(1, 0.01);
  KONTROL(fabs(i.hesapla(1, 0.01) - 50) < 1e-3, "I terimi sargi korumasi: 50'de kalir");

  printf("Bluetooth komutlari\n");
  KONTROL(komutCoz('F').tip == KMT_ILERI, "F -> ileri");
  KONTROL(komutCoz('s').tip == KMT_DUR, "s -> dur");
  Komut k = komutCoz('9');
  KONTROL(k.tip == KMT_HIZ && k.deger == 255, "9 -> hiz 255");
  KONTROL(komutCoz('0').deger == 75, "0 -> hiz 75");
  KONTROL(komutCoz('Z').tip == KMT_YOK, "Bilinmeyen -> yok");

  printf(hata ? "\n%d TEST BASARISIZ\n" : "\nTUM TESTLER GECTI\n", hata);
  return hata != 0;
}
