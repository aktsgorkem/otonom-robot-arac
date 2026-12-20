// =============================================================================
//  OTONOM ROBOT ARAÇ – Ayarlar.h
//  Bütün pinler ve ayarlanabilir sabitler burada. Robotun davranışını
//  değiştirmek için çoğu zaman sadece bu dosyayı düzenlemen yeterli.
// =============================================================================
#pragma once

// ---------------- L298N motor sürücü ----------------
const int PIN_ENA = 5;    // Sol motor hız (PWM)
const int PIN_IN1 = 7;    // Sol motor yön
const int PIN_IN2 = 8;
const int PIN_ENB = 6;    // Sağ motor hız (PWM)
const int PIN_IN3 = 9;    // Sağ motor yön (Servo kütüphanesi 9-10'da PWM'i kapatır, yön pini olarak sorun yok)
const int PIN_IN4 = 4;

// ---------------- Sensörler ----------------
const int PIN_TRIG  = 12;  // HC-SR04
const int PIN_ECHO  = 11;
const int PIN_SERVO = 10;  // Ultrasonik sensörü çeviren SG90
const int PIN_IR_SOL  = A2; // Çizgi sensörleri (TCRT5000). Siyah çizgide 1 okunur.
const int PIN_IR_ORTA = A3;
const int PIN_IR_SAG  = A4;
const int PIN_PIL     = A0; // Pil gerilimi, 10k + 10k gerilim bölücü ile (yarısı ölçülür)

// ---------------- Arayüz ----------------
const int PIN_MOD_BUTON = 2;   // Mod değiştirme butonu (GND'ye, dahili pull-up)
const int PIN_BUZZER    = 3;
const int PIN_LED       = 13;

// ---------------- Hızlar (0-255) ----------------
const int HIZ_NORMAL   = 170;
const int HIZ_DONUS    = 150;
const int HIZ_CIZGI    = 130;   // Çizgi izlemede taban hız
const int HIZ_MIN_HAREKET = 70; // Bunun altında motorlar genelde dönmez

// ---------------- Engelden kaçma ----------------
const float ENGEL_YAKIN_CM   = 25.0;  // Bu mesafede dur ve etrafa bak
const float ENGEL_COK_YAKIN_CM = 10.0; // Bu mesafede önce geri git
const int   SERVO_ORTA = 90, SERVO_SOL = 160, SERVO_SAG = 20;

// ---------------- Çizgi izleme PID ----------------
const float CIZGI_KP = 45.0;
const float CIZGI_KI = 0.0;
const float CIZGI_KD = 25.0;

// ---------------- Pil ----------------
const float PIL_BOLUCU_ORANI = 2.0;   // (R1 + R2) / R2
const float PIL_DUSUK_V      = 6.6;   // 2 × 18650 için ~3.3 V / hücre

// ---------------- Haberleşme ----------------
const long SERI_HIZ = 9600;           // HC-05 varsayılan hızı
