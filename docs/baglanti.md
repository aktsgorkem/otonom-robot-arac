# Bağlantı Şeması

| Bileşen | Pin | Arduino |
|---|---|---|
| L298N ENA (sol hız, jumper'ı çıkar) | ENA | D5 (PWM) |
| L298N IN1 / IN2 (sol yön) | IN1, IN2 | D7, D8 |
| L298N ENB (sağ hız, jumper'ı çıkar) | ENB | D6 (PWM) |
| L298N IN3 / IN4 (sağ yön) | IN3, IN4 | D9, D4 |
| L298N 12V girişi | +12V | Pil + (7.4 V) |
| L298N GND | GND | Pil − **ve** Arduino GND (ortak toprak şart) |
| L298N 5V çıkışı | 5V | Arduino 5V (pil 7–12 V iken L298N'in regülatörü besler) |
| HC-SR04 | TRIG / ECHO | D12 / D11 |
| SG90 servo sinyal | turuncu | D10 |
| Çizgi sensörü sol / orta / sağ | OUT | A2 / A3 / A4 |
| HC-05 TX | TX | D0 (RX) |
| HC-05 RX | RX | D1 (TX) – **1 kΩ / 2 kΩ gerilim bölücü ile** |
| Mod butonu | | D2 ↔ GND |
| Buzzer | + | D3 |
| Pil ölçümü | | Pil + → 10 kΩ → **A0** → 10 kΩ → GND |

## Dikkat edilecekler

1. **Ortak GND:** Motor sürücü, Arduino ve sensörlerin GND'leri birleşik olmalı. En sık yapılan hata budur.
2. **Servo gürültüsü:** Servo hareket ederken Arduino resetleniyorsa 5V ile GND arasına 470 µF kondansatör ekle.
3. **HC-05 gerilimi:** RX pini 3.3 V lojiktir. Arduino'nun TX'i (5 V) doğrudan bağlanırsa modül zamanla bozulabilir.
4. **Pil bölücüsü:** 7.4 V pil → bölücüden sonra 3.7 V → A0'da güvenli. 12 V pil kullanacaksan 20k / 10k bölücü yap
   ve `Ayarlar.h`'de `PIL_BOLUCU_ORANI = 3.0` olarak değiştir.
5. **Çizgi sensörü:** Modüldeki potansiyometreyi, beyaz zeminde LED sönük, siyah bantta yanık olacak şekilde ayarla.
