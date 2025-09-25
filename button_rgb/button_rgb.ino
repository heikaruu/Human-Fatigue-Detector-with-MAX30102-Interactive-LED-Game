#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD I2C (alamat 0x27, 16x2 karakter)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin LED RGB
const int redPin = 9;
const int yellowPin = 10;
const int greenPin = 11;

// Pin Tombol
const int buttonStart = 2;
const int buttonRed = 3;
const int buttonGreen = 4;
const int buttonYellow = 5;

// Pin Buzzer
const int buzzerPin = 6;

int gameActive = 0; // Status permainan aktif (1) atau tidak (0)
int sequence[10]; // Urutan warna yang akan muncul
int currentStep = 0; // Langkah saat ini dalam permainan
int score = 0; // Skor pemain
int attempts = 0; // Jumlah percobaan
const int maxAttempts = 10; // Maksimal percobaan
unsigned long buttonPressTime = 0; // Waktu ketika game menunggu tombol
const unsigned long maxWaitTime = 2000; // Waktu tunggu 2 detik (2000 ms)

void setup() {
  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Tekan Mulai!");

  // Inisialisasi pin LED RGB
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);

  // Inisialisasi pin tombol
  pinMode(buttonStart, INPUT_PULLUP);
  pinMode(buttonRed, INPUT_PULLUP);
  pinMode(buttonGreen, INPUT_PULLUP);
  pinMode(buttonYellow, INPUT_PULLUP);

  // Inisialisasi buzzer
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  // Pastikan LED mati di awal
  turnOffLED();

  // Menginisialisasi generator angka acak dengan input acak (misalnya dari pin analog yang tidak terhubung)
  randomSeed(analogRead(0)); 
}

void loop() {
  if (!gameActive) {
    // Jika tombol start ditekan
    if (digitalRead(buttonStart) == LOW) {
      tone(buzzerPin, 500, 100);
      digitalWrite(redPin, HIGH);
      delay(300);
      digitalWrite(redPin, LOW);
      delay(300);
      tone(buzzerPin, 500, 100);
      digitalWrite(yellowPin, HIGH);
      delay(300);
      digitalWrite(yellowPin, LOW);
      delay(300);
      tone(buzzerPin, 500, 100);
      digitalWrite(greenPin, HIGH);
      delay(300);
      digitalWrite(greenPin, LOW);
      delay(300);
      digitalWrite(redPin, HIGH);
      digitalWrite(yellowPin, HIGH);
      digitalWrite(greenPin, HIGH);
      tone(buzzerPin, 500, 500);
      delay(500);
      digitalWrite(redPin, LOW);
      digitalWrite(yellowPin, LOW);
      digitalWrite(greenPin, LOW);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Game Mulai!");
      delay(1000);
      gameActive = 1;
      score = 0;
      attempts = 0;
      currentStep = 0;
      generateSequence();
    }
  } else {
    // Game aktif: tampilkan warna dari urutan
    showColor(sequence[currentStep]);

    // Mulai waktu tunggu untuk menekan tombol
    buttonPressTime = millis();

    // Tunggu input pengguna selama 2 detik
    int buttonPressed = waitForButtonPress();

    if (buttonPressed == 0) {
      // Jika tombol tidak ditekan dalam 2 detik
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Waktu Habis!");
      tone(buzzerPin, 500, 500);
      delay(1000);
    } else {
      attempts++;
      if (buttonPressed == sequence[currentStep]) {
        // Jika tombol benar, bunyikan buzzer dan tampilkan pesan
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Benar!");
        tone(buzzerPin, 500, 100);
        delay(1000);
        score++;
      } else {
        // Jika tombol salah, tampilkan pesan
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Salah!");
        tone(buzzerPin, 500, 500); // Buzzer dengan frekuensi lebih rendah untuk kesalahan
        delay(1000);
        
      }
    }

    turnOffLED();
    delay(1000); // Tunggu sebelum warna berikutnya

    currentStep++;

    // Periksa jika permainan selesai
    if (currentStep >= maxAttempts) {
      lcd.clear();
      lcd.setCursor(0, 0);

      // Hitung persentase dari skor
      int percentage = (score * 100) / maxAttempts;
      
      // Menampilkan hasil berdasarkan persentase
      if (score >= 5) {
        lcd.print("Kondisi : Baik!");
      } else if (score >= 3) {
        lcd.print("Kondisi : Lelah!");
      } else {
        lcd.print("Kondisi : Lelah!");
      }

      // Menampilkan persentase
      lcd.setCursor(0, 1);
      lcd.print("Skor: " + String(percentage) + "%");

      delay(5000);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Tekan Mulai!");
      gameActive = 0;
    }
  }
}

void turnOffLED() {
  digitalWrite(redPin, LOW);
  digitalWrite(yellowPin, LOW);
  digitalWrite(greenPin, LOW);
}

void showColor(int color) {
  turnOffLED();
  switch (color) {
    case 1: // Red
      digitalWrite(redPin, HIGH);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Pilih Tombol!");
      break;
    case 2: // Green
      digitalWrite(yellowPin, HIGH);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Pilih Tombol!");
      break;
    case 3: // Yellow (Red + Green)
      digitalWrite(greenPin, HIGH);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Pilih Tombol!");
      break;
  }
}

int waitForButtonPress() {
  while (true) {
    // Jika tombol ditekan atau waktu tunggu lebih dari 2 detik
    if (millis() - buttonPressTime > maxWaitTime) {
      return 0; // Tidak ada tombol yang ditekan dalam waktu yang diberikan
    }
    if (digitalRead(buttonRed) == LOW) return 1; // Red button
    if (digitalRead(buttonGreen) == LOW) return 2; // Green button
    if (digitalRead(buttonYellow) == LOW) return 3; // Yellow button
  }
}

void generateSequence() {
  for (int i = 0; i < maxAttempts; i++) {
    sequence[i] = random(1, 4); // 1: Red, 2: Green, 3: Yellow
  }
}
