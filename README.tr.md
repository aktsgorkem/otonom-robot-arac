# Otonom Robot Araç

*[English](README.md)*

Engellerden kaçabilen, siyah çizgiyi takip edebilen ya da telefondan Bluetooth ile sürülebilen iki tekerli
bir Arduino robotu. Robotik kulübü projelerinde hep karşıma çıkan konuları tek bir projede toplamak istedim:
motor kontrolü, sensörler, durum makinesi ve biraz PID.

## Ne yapıyor?

Robotun üç modu var. Butonla aralarında geçiliyor, buzzer kaç kez öterse o moddasın:

- **Engelden kaçma:** 25 cm içinde bir şey görene kadar ileri gidiyor. Görünce duruyor, sensörü servoyla
  sağa-sola çeviriyor ve hangi taraf daha boşsa oraya dönüyor. Her taraf kapalıysa geri dönüyor.
- **Çizgi izleme:** Üç kızılötesi sensör bir konum hatası veriyor, PID bunu sol ve sağ tekerlek hızına çeviriyor.
  Çizgi kaybolursa en son gördüğü tarafa dönerek arıyor.
- **Bluetooth:** Android'deki herhangi bir "Bluetooth RC car" uygulamasıyla sürülüyor. Telefon bir saniye
  komut göndermezse araç kendi kendine duruyor.

Her modda önünde 10 cm'den yakın bir şey varsa fren yapıyor ve pil azalınca uyarıyor.

## Donanım

Arduino Uno, L298N motor sürücü, iki TT motorlu 2WD şasi, SG90 servo üstünde HC-SR04 ultrasonik sensör,
üç TCRT5000 çizgi sensörü, HC-05 Bluetooth modülü ve iki 18650 pil. Pin pin bağlantılar
[docs/wiring.md](docs/wiring.md) dosyasında.

## Çalıştırma

1. Arduino IDE'de `autonomous_robot/autonomous_robot.ino`'yu aç (diğer dosyalar sekme olarak gelir).
2. **Arduino Uno** seçip yükle. HC-05, Uno'nun tek seri portunu kullandığı için yüklerken RX/TX kablolarını çıkar.
3. İlk denemeyi tekerlekler havadayken yap. Bir teker ters dönüyorsa o motorun kablolarını yer değiştir.

Bluetooth komutları: `F B L R` hareket, `G I` kavisli dönüş, `S` dur, `0`–`9` hız, `M` sonraki mod,
`X` acil stop, `?` durum.

## Zorlandığım kısımlar

- **`delay()` kullanmamak.** Engelden kaçarken her ölçümden önce servonun dönmesini beklemek gerekiyor.
  `delay()` ile robot "etrafına bakarken" mod butonunu ve acil durdurmayı göremezdi. Bu yüzden `millis()` ile
  çalışan küçük bir durum makinesi yazdım, döngü hiç takılmıyor.
- **Gürültülü mesafe ölçümü.** HC-SR04'ün arada bir rastgele 0 ya da 400 cm döndürdüğü biliniyor. Üç ölçümün
  ortancasını almak bunları eliyor, tek bir hatalı ölçüm aracı döndüremiyor.
- **PID ayarı.** `Config.h`'deki sayılar başlangıç değeri, son hali değil. Her şasi farklı davranıyor;
  gerçek pistte nasıl ayarlanacağı [docs/pid-tuning.md](docs/pid-tuning.md) dosyasında adım adım var.

## Test

Karar mantığı (kaçış yönü, çizgi hatası, PID, komut çözme) için bilgisayarda çalışan 23 birim testi var;
ayrıca bütün sketch sahte bir Arduino kütüphanesiyle derlenip çalıştırılıyor:

```bash
cd test && ./run_tests.sh
```

Şimdiye kadar bu şekilde, simülasyonda test edildi; kurulmuş bir araçta henüz denenmedi.

## Sırada ne var?

Daha düz gitmesi için tekerlek enkoderleri, tam 90° dönüş için MPU6050 jiroskop ve basit bir labirent çözebilmesi
için kavşak sayma.

---
*Bu bir öğrenme projesi. Claude adlı yapay zekâ asistanıyla birlikte yazdım ve her parçanın nasıl çalıştığını
öğrenmek için kullanıyorum.*
