# Çalışma Mantığı

## 1. Neden `delay()` yok?

Robot aynı anda: komut dinlemeli, butona bakmalı, pili kontrol etmeli, motoru sürmeli.
`delay(500)` yazsaydık o yarım saniyede ne Bluetooth komutunu ne de acil stop'u görebilirdik.
Bunun yerine her iş `millis()` ile "ne kadar zaman geçti?" diye bakan küçük adımlara bölündü.

## 2. Engelden kaçma durum makinesi

```
           engel < 10 cm            400 ms
 ┌────────┐ ─────────────► ┌──────┐ ───────► ┌─────────┐ 350 ms ┌─────────┐ 500 ms ┌───────┐
 │ILERLE  │                │ GERI │          │ BAK_SOL │ ─────► │ BAK_SAG │ ─────► │ KARAR │
 └────────┘ ─────────────────────────────────►└─────────┘        └─────────┘        └───────┘
     ▲        engel < 25 cm                                                            │
     │                                  dönüş süresi doldu   ┌─────┐                   │
     └───────────────────────────────────────────────────────│ DON │◄──────────────────┘
                                                             └─────┘
```

`kacisYonuSec()` kuralı:
- Önü 25 cm'den açıksa → ileri
- Sol ve sağ ikisi de kapalıysa → 180° geri dön
- Değilse → hangisi daha boşsa oraya 90° dön
- Sensör hiç yankı alamadıysa (−1) o taraf "çok boş" kabul edilir

Dönüş açıları süreyle ayarlanıyor (450 ms ≈ 90°). Bu değer motora, pile ve zemine göre değişir,
`otonom_robot.ino` içindeki `E_DON` kısmından ayarla.

## 3. Çizgi izleme ve PID

Sensörlerden bir **hata** değeri çıkar (−3 … +3). Sıfır = çizgi tam ortada.

```
düzeltme = Kp·hata + Ki·∫hata·dt + Kd·(Δhata / dt)
sol motor = taban hız + düzeltme
sağ motor = taban hız − düzeltme
```

- **P:** Ne kadar saptıysa o kadar düzelt. Çok büyükse robot zikzak çizer.
- **D:** Sapma hızına tepki verir, zikzağı söndürür (amortisör gibi).
- **I:** Sürekli tek tarafa kayma varsa (bir motor daha güçlü) onu düzeltir. 3 sensörde genelde 0 bırakılır.

Kontrol döngüsü 100 Hz (her 10 ms). `dt` gerçek geçen süreden hesaplanır.

## 4. Mesafe hesabı

```
mesafe (cm) = yankı süresi (µs) × 0.0343 / 2
```
Ses hızı 343 m/s. İkiye bölünür çünkü ses gidip geri gelir.
3 ölçüm alınıp **ortancası** kullanılır: tek bir hatalı (ör. 0 veya 400 cm) ölçüm kararı bozmaz.

## 5. Pil gerilimi

```
V_pil = ADC × (5 / 1023) × (R1 + R2) / R2
```
10k + 10k ile oran 2'dir. 2 × 18650 için 6.6 V altı "düşük" kabul edildi (hücre başına 3.3 V).
