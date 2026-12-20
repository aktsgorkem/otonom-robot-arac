# PID Ayarı – Pistte Adım Adım

1. `Ayarlar.h`'de `CIZGI_KI = 0`, `CIZGI_KD = 0`, `CIZGI_KP = 20` yap. `HIZ_CIZGI = 100` ile başla.
2. Robotu pistte çalıştır.
   - Virajlarda çizgiyi kaçırıyorsa → **Kp'yi artır** (5'er 5'er).
   - Düzde sürekli sağa-sola sallanıyorsa → Kp fazla, biraz azalt.
3. Kp'yi "virajları alıyor ama sallanıyor" noktasına getir.
4. **Kd'yi** 5'ten başlayarak artır. Sallanma azalacak. Robot titremeye başlarsa fazla olmuştur.
5. İkisi oturunca `HIZ_CIZGI`'yi 10'ar 10'ar artır, her hızda Kp ve Kd'yi biraz yeniden ayarla.
6. Robot düzde hep bir tarafa kayıyorsa küçük bir **Ki** (0.5 – 2) dene.

Her denemede değerleri bir tabloya yaz:

| Deneme | Hız | Kp | Kd | Ki | Sonuç |
|---|---|---|---|---|---|
| 1 | 100 | 20 | 0 | 0 | Virajda kaçırdı |
| 2 | 100 | 35 | 0 | 0 | Viraj tamam, salınım var |
| 3 | 100 | 35 | 15 | 0 | Düzgün |
