#include "Kararlar.h"

static float bosIse(float m) { return (m < 0) ? 400.0f : m; }   // Menzil dışı = çok uzak

KacisYonu kacisYonuSec(float sol, float on, float sag, float yakinEsik)
{
  on  = bosIse(on);
  sol = bosIse(sol);
  sag = bosIse(sag);

  if (on >= yakinEsik) return YON_ILERI;                          // Önü açık
  if (sol < yakinEsik && sag < yakinEsik) return YON_GERI_DON;    // Çıkmaz sokak
  return (sol >= sag) ? YON_SOL : YON_SAG;                        // Daha boş tarafa
}

int cizgiHatasi(bool sol, bool orta, bool sag, int sonHata)
{
  if (sol && orta && sag) return 0;
  if (!sol && orta && !sag) return 0;
  if (sol && orta)  return -1;
  if (orta && sag)  return 1;
  if (sol)          return -2;
  if (sag)          return 2;
  // Hiçbiri görmüyor: çizgi en son hangi taraftaysa oraya sert dön
  if (sonHata < 0)  return -3;
  if (sonHata > 0)  return 3;
  return 0;
}

int sinirla(int deger, int alt, int ust)
{
  if (deger < alt) return alt;
  if (deger > ust) return ust;
  return deger;
}

// Hata negatif (çizgi solda) -> düzeltme negatif -> sol yavaşlar, sağ hızlanır -> robot sola döner
void diferansiyelHiz(int taban, float duzeltme, int &sol, int &sag)
{
  sol = sinirla((int)(taban + duzeltme), -255, 255);
  sag = sinirla((int)(taban - duzeltme), -255, 255);
}
