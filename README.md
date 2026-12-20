# Otonom Robot Araç – Arduino

Üç farklı modda çalışan, iki tekerli (diferansiyel sürüşlü) bir robot araç projesi:

| Mod | Ne yapar | Kullanılan teknik |
|---|---|---|
| **1. Engelden kaçma** | Önündeki engeli görür, durur, servoyla sağa-sola bakar, daha boş tarafa döner | Ultrasonik sensör, servo, **bloklamayan durum makinesi** |
| **2. Çizgi izleme** | Siyah bandı takip eder, bitiş çizgisinde durur | 3 kızılötesi sensör, **PID kontrol** |
| **3. Bluetooth** | Telefondan elle sürülür, bağlantı koparsa kendini durdurur | HC-05, seri haberleşme, komut çözücü |

Ortak güvenlik özellikleri: 10 cm'den yakın engelde her modda fren, düşük pil uyarısı,
Bluetooth zaman aşımı (1 sn komut gelmezse dur), acil stop komutu (`X`).

## Malzeme listesi

| Parça | Adet | Not |
|---|---|---|
| Arduino Uno | 1 | |
| L298N motor sürücü | 1 | |
| DC redüktörlü motor + teker (2WD şasi) | 2 | Sarı TT motor setleri uygun |
| HC-SR04 ultrasonik sensör | 1 | |
| SG90 servo | 1 | Sensörü sağa-sola çevirir |
| TCRT5000 kızılötesi sensör modülü | 3 | Çizgi izleme |
| HC-05 Bluetooth modülü | 1 | RX hattına 1k/2k gerilim bölücü koy (3.3 V) |
| 2 × 18650 pil + yuva | 1 | ~7.4 V |
| Buton, buzzer, 2 × 10 kΩ direnç | | Mod butonu, uyarı sesi, pil ölçüm bölücüsü |

Bağlantı şeması: [`docs/baglanti.md`](docs/baglanti.md)

## Dosyalar

```
otonom_robot/
├── otonom_robot.ino   → ana program: modlar, durum makinesi, setup/loop
├── Ayarlar.h          → BÜTÜN pinler ve ayarlar (hız, mesafe eşikleri, PID katsayıları)
├── Surus.h / .cpp     → L298N ile iki motor kontrolü (ileri, geri, dönüş, tank sürüş, fren)
├── Mesafe.h / .cpp    → HC-SR04 ölçümü, 3 ölçümün ortancası ile filtre
├── PID.h / .cpp       → genel amaçlı PID sınıfı (integral sargı korumalı)
├── Kararlar.h / .cpp  → donanımsız karar fonksiyonları (yön seçimi, çizgi hatası)
└── Komut.h / .cpp     → Bluetooth komut çözücü
test/
├── test_kararlar.cpp     → karar, PID ve komut testleri (23 test)
├── sketch_check.sh       → bütün sketch'i bilgisayarda derleyip 200 loop turu çalıştırır
└── testleri_calistir.sh  → ikisini birden çalıştırır
docs/
├── baglanti.md           → pin tablosu ve kablolama
├── calisma-mantigi.md    → durum makinesi, PID ayarı, hesaplar
└── pid-ayari.md          → robotu pistte adım adım ayarlama rehberi
```

## Kurulum

1. Arduino IDE'de `otonom_robot/otonom_robot.ino`'yu aç. Diğer dosyalar sekme olarak otomatik gelir.
2. **Araçlar > Kart: Arduino Uno**, portu seç.
3. **Yüklemeden önce HC-05'in RX/TX kablolarını çıkar** (Uno'nun tek seri portunu paylaşıyorlar), yükleme bitince tak.
4. Robotu yere koymadan önce tekerlekleri havada dene. Bir motor ters dönüyorsa o motorun iki kablosunu yer değiştir.

## Kullanım

- Açılışta robot **BEKLE** modundadır. Mod butonuna her basışta sırayla: Engel → Çizgi → Bluetooth → Bekle.
  Buzzer kaç kez öterse o moddasın (1 = bekle, 2 = engel, 3 = çizgi, 4 = Bluetooth).
- Telefona **"Arduino Bluetooth RC Car"** veya **"Serial Bluetooth Terminal"** uygulamasını kur, HC-05 ile eşleştir (şifre genelde `1234`).

| Komut | Anlamı |
|---|---|
| `F` `B` `L` `R` | İleri, geri, sola dön, sağa dön |
| `G` `I` | İleri-sol, ileri-sağ (kavisli) |
| `S` | Dur |
| `0`–`9`, `q` | Hız kademesi (0 = yavaş, 9 / q = tam hız) |
| `M` | Sonraki mod |
| `X` | Acil stop (BEKLE moduna geçer) |
| `?` | Durum: mod, pil gerilimi, motor hızları |

## Testler

```bash
cd test
./testleri_calistir.sh
```

Testler bilgisayarda Arduino olmadan çalışır. Arduino fonksiyonlarının sahte karşılıkları `test/arduino_stub/` içinde.
Bu testler mantık ve söz dizimi hatalarını yakalar, ama motorların ve sensörlerin gerçek davranışını göstermez:
son ayar her zaman robot üzerinde yapılmalı (`docs/pid-ayari.md`).

## Geliştirme fikirleri

- Tekerlek enkoderleri ile düz gitme düzeltmesi ve mesafe ölçümü
- MPU6050 jiroskop ile tam 90° dönüş
- Çizgi izlemede kavşak sayıp belirli bir noktada durma (labirent)
- ESP32'ye geçip telefondan Wi-Fi ile kamera görüntüsü
