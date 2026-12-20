// =============================================================================
//  OTONOM ROBOT ARAÇ – Arduino Uno
//  Üç çalışma modu:
//    1) ENGELDEN KAÇMA : Ultrasonik sensörle önüne bakar, engel varsa servoyla
//                         sağa-sola bakıp boş tarafa döner.
//    2) ÇİZGİ İZLEME   : 3 kızılötesi sensör + PID ile siyah çizgiyi takip eder.
//    3) BLUETOOTH      : Telefondaki uygulamadan (HC-05) elle sürülür.
//  Mod butonu (pin 2) veya Bluetooth'tan 'M' komutu ile mod değişir.
//  Her modda önünde 10 cm'den yakın engel varsa robot kendini durdurur.
// =============================================================================
#include <Servo.h>
#include "Ayarlar.h"
#include "Surus.h"
#include "Mesafe.h"
#include "PID.h"
#include "Kararlar.h"
#include "Komut.h"

// ---------------- Nesneler ----------------
Surus  surus;
Mesafe sonar(PIN_TRIG, PIN_ECHO);
Servo  bakis;
PID    cizgiPid(CIZGI_KP, CIZGI_KI, CIZGI_KD, 255);

// ---------------- Modlar ----------------
enum Mod { MOD_BEKLE, MOD_ENGEL, MOD_CIZGI, MOD_BLUETOOTH };
const char* MOD_ADI[] = { "BEKLE", "ENGELDEN KACMA", "CIZGI IZLEME", "BLUETOOTH" };
Mod mod = MOD_BEKLE;

// Engelden kaçma modunun alt durumları (durum makinesi)
enum EngelDurum { E_ILERLE, E_GERI, E_BAK_SOL, E_BAK_SAG, E_KARAR, E_DON };
EngelDurum engelDurum = E_ILERLE;
unsigned long engelZaman = 0;
float mesafeSol = -1, mesafeSag = -1;
KacisYonu secilenYon = YON_ILERI;

// Çizgi izleme
int sonCizgiHatasi = 0;
unsigned long sonPidZamani = 0;

// Bluetooth
int btHiz = HIZ_NORMAL;
unsigned long sonKomutZamani = 0;
const unsigned long BT_ZAMAN_ASIMI = 1000;   // 1 sn komut gelmezse dur (bağlantı koparsa güvenlik)

// Mod butonu
int  butonOnceki = HIGH;
unsigned long butonZaman = 0;

// Pil
bool pilDusuk = false;
unsigned long sonPilKontrol = 0;

// =============================================================================
void bip(int adet)
{
  for (int i = 0; i < adet; i++) {
    tone(PIN_BUZZER, 2000, 80);
    delay(150);
  }
}

void modDegistir(Mod yeni)
{
  surus.dur();
  mod = yeni;
  engelDurum = E_ILERLE;
  bakis.write(SERVO_ORTA);
  cizgiPid.sifirla();
  sonCizgiHatasi = 0;
  Serial.print(F("Mod: "));
  Serial.println(MOD_ADI[mod]);
  bip((int)mod + 1);           // Kaç bip -> hangi mod
}

void sonrakiMod()
{
  modDegistir((Mod)(((int)mod + 1) % 4));
}

float pilGerilimi()
{
  return analogRead(PIN_PIL) * (5.0f / 1023.0f) * PIL_BOLUCU_ORANI;
}

// =============================================================================
//  MOD 1: ENGELDEN KAÇMA (bloklamayan durum makinesi)
// =============================================================================
void engeldenKac()
{
  unsigned long simdi = millis();
  unsigned long gecen = simdi - engelZaman;

  switch (engelDurum) {
    case E_ILERLE: {
      float on = sonar.olcFiltreliCm();
      if (on > 0 && on < ENGEL_COK_YAKIN_CM) {          // Çok yakın: önce geri
        surus.geri(HIZ_DONUS);
        engelDurum = E_GERI; engelZaman = simdi;
      } else if (on > 0 && on < ENGEL_YAKIN_CM) {       // Yakın: dur ve etrafa bak
        surus.fren();
        bakis.write(SERVO_SOL);
        engelDurum = E_BAK_SOL; engelZaman = simdi;
      } else {
        surus.ileri(HIZ_NORMAL);
      }
      break;
    }
    case E_GERI:
      if (gecen > 400) {
        surus.dur();
        bakis.write(SERVO_SOL);
        engelDurum = E_BAK_SOL; engelZaman = simdi;
      }
      break;

    case E_BAK_SOL:
      if (gecen > 350) {                                  // Servo dönsün diye bekle
        mesafeSol = sonar.olcFiltreliCm();
        bakis.write(SERVO_SAG);
        engelDurum = E_BAK_SAG; engelZaman = simdi;
      }
      break;

    case E_BAK_SAG:
      if (gecen > 500) {                                  // Soldan sağa daha uzun yol
        mesafeSag = sonar.olcFiltreliCm();
        bakis.write(SERVO_ORTA);
        engelDurum = E_KARAR; engelZaman = simdi;
      }
      break;

    case E_KARAR:
      if (gecen > 250) {
        float on = sonar.olcFiltreliCm();
        secilenYon = kacisYonuSec(mesafeSol, on, mesafeSag, ENGEL_YAKIN_CM);
        Serial.print(F("Sol=")); Serial.print(mesafeSol, 1);
        Serial.print(F(" On=")); Serial.print(on, 1);
        Serial.print(F(" Sag=")); Serial.print(mesafeSag, 1);
        Serial.print(F(" -> yon=")); Serial.println((int)secilenYon);

        if (secilenYon == YON_SOL)          surus.solaDon(HIZ_DONUS);
        else if (secilenYon == YON_SAG)     surus.sagaDon(HIZ_DONUS);
        else if (secilenYon == YON_GERI_DON) surus.sagaDon(HIZ_DONUS);  // ~180° dönüş
        engelDurum = E_DON; engelZaman = simdi;
      }
      break;

    case E_DON: {
      unsigned long donusSuresi = (secilenYon == YON_GERI_DON) ? 900 : 450;  // ~180° / ~90°
      if (secilenYon == YON_ILERI || gecen > donusSuresi) {
        surus.dur();
        engelDurum = E_ILERLE;
      }
      break;
    }
  }
}

// =============================================================================
//  MOD 2: ÇİZGİ İZLEME (PID)
// =============================================================================
void cizgiIzle()
{
  unsigned long simdi = millis();
  if (simdi - sonPidZamani < 10) return;                 // 100 Hz kontrol döngüsü
  float dt = (simdi - sonPidZamani) / 1000.0f;
  sonPidZamani = simdi;

  bool sol  = digitalRead(PIN_IR_SOL);
  bool orta = digitalRead(PIN_IR_ORTA);
  bool sag  = digitalRead(PIN_IR_SAG);

  int hata = cizgiHatasi(sol, orta, sag, sonCizgiHatasi);
  sonCizgiHatasi = hata;

  if (sol && orta && sag) {                              // Kalın enine çizgi = bitiş
    surus.fren();
    return;
  }

  float duzeltme = cizgiPid.hesapla((float)hata, dt);
  int solHiz, sagHiz;
  // Çizgi kaybolduysa (±3) yavaşla ve yerinde dön
  int taban = (abs(hata) == 3) ? 0 : HIZ_CIZGI;
  diferansiyelHiz(taban, duzeltme, solHiz, sagHiz);
  surus.tank(solHiz, sagHiz);
}

// =============================================================================
//  MOD 3: BLUETOOTH İLE ELLE SÜRÜŞ
// =============================================================================
void bluetoothSur(const Komut& k)
{
  switch (k.tip) {
    case KMT_ILERI:     surus.ileri(btHiz); break;
    case KMT_GERI:      surus.geri(btHiz);  break;
    case KMT_SOL:       surus.solaDon(btHiz); break;
    case KMT_SAG:       surus.sagaDon(btHiz); break;
    case KMT_ILERI_SOL: surus.tank(btHiz / 3, btHiz); break;
    case KMT_ILERI_SAG: surus.tank(btHiz, btHiz / 3); break;
    case KMT_DUR:       surus.dur(); break;
    case KMT_HIZ:       btHiz = k.deger; break;
    default: break;
  }
}

// =============================================================================
//  Ortak: komutları oku (her modda çalışır)
// =============================================================================
void komutlariOku()
{
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    Komut k = komutCoz(c);
    if (k.tip == KMT_YOK) continue;
    sonKomutZamani = millis();

    if (k.tip == KMT_MOD)       { sonrakiMod(); continue; }
    if (k.tip == KMT_ACIL_STOP) { modDegistir(MOD_BEKLE); continue; }
    if (k.tip == KMT_DURUM) {
      Serial.print(F("Mod=")); Serial.print(MOD_ADI[mod]);
      Serial.print(F(" Pil=")); Serial.print(pilGerilimi(), 2);
      Serial.print(F("V Sol=")); Serial.print(surus.solHiz());
      Serial.print(F(" Sag=")); Serial.println(surus.sagHiz());
      continue;
    }
    if (mod == MOD_BLUETOOTH) bluetoothSur(k);
  }
}

void butonuOku()
{
  int b = digitalRead(PIN_MOD_BUTON);
  if (b == LOW && butonOnceki == HIGH && millis() - butonZaman > 250) {
    butonZaman = millis();
    sonrakiMod();
  }
  butonOnceki = b;
}

void pilKontrol()
{
  if (millis() - sonPilKontrol < 2000) return;
  sonPilKontrol = millis();
  float v = pilGerilimi();
  // Pil bağlı değilse (USB ile çalışırken) ~0 V okunur, uyarı verme
  bool dusuk = (v > 1.0f && v < PIL_DUSUK_V);
  if (dusuk && !pilDusuk) {
    Serial.print(F("UYARI: Pil dusuk! ")); Serial.println(v, 2);
    bip(3);
  }
  pilDusuk = dusuk;
}

// =============================================================================
void setup()
{
  Serial.begin(SERI_HIZ);
  pinMode(PIN_MOD_BUTON, INPUT_PULLUP);
  pinMode(PIN_IR_SOL, INPUT);
  pinMode(PIN_IR_ORTA, INPUT);
  pinMode(PIN_IR_SAG, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED, OUTPUT);

  surus.baslat();
  sonar.baslat();
  bakis.attach(PIN_SERVO);
  bakis.write(SERVO_ORTA);

  Serial.println(F("Otonom Robot Arac hazir. Mod butonu veya 'M' ile mod sec."));
  Serial.println(F("Komutlar: F B L R G I S, 0-9 hiz, M mod, X acil stop, ? durum"));
  bip(1);
}

void loop()
{
  komutlariOku();
  butonuOku();
  pilKontrol();

  // Durum LED'i: beklemede yavaş, çalışırken hızlı yanıp söner
  digitalWrite(PIN_LED, (millis() / (mod == MOD_BEKLE ? 500 : 120)) % 2);

  switch (mod) {
    case MOD_BEKLE:
      surus.dur();
      break;

    case MOD_ENGEL:
      engeldenKac();
      break;

    case MOD_CIZGI:
      cizgiIzle();
      break;

    case MOD_BLUETOOTH:
      // Bağlantı koptuysa ya da komut gelmiyorsa robot kaçmasın
      if (millis() - sonKomutZamani > BT_ZAMAN_ASIMI) surus.dur();
      // Elle sürüşte bile önündeki engele çarpmasın
      if (surus.solHiz() > 0 && surus.sagHiz() > 0) {
        float on = sonar.olcCm();
        if (on > 0 && on < ENGEL_COK_YAKIN_CM) surus.fren();
      }
      break;
  }
}
