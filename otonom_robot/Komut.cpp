#include "Komut.h"

Komut komutCoz(char c)
{
  Komut k = { KMT_YOK, 0 };
  switch (c) {
    case 'F': case 'f': k.tip = KMT_ILERI; break;
    case 'B': case 'b': k.tip = KMT_GERI;  break;
    case 'L': case 'l': k.tip = KMT_SOL;   break;
    case 'R': case 'r': k.tip = KMT_SAG;   break;
    case 'G': case 'g': k.tip = KMT_ILERI_SOL; break;
    case 'I': case 'i': k.tip = KMT_ILERI_SAG; break;
    case 'S': case 's': k.tip = KMT_DUR;   break;
    case 'M': case 'm': k.tip = KMT_MOD;   break;
    case 'X': case 'x': k.tip = KMT_ACIL_STOP; break;
    case '?':           k.tip = KMT_DURUM; break;
    case 'q':           k.tip = KMT_HIZ; k.deger = 255; break;
    default:
      if (c >= '0' && c <= '9') {
        k.tip = KMT_HIZ;
        k.deger = 75 + (c - '0') * 20;   // 0 -> 75, 9 -> 255
      }
  }
  return k;
}
