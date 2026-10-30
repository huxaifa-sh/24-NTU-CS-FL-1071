#include <Arduino.h>

#define BUZZER_PIN 18
#define PWM_CHANNEL 0
#define PWM_RESOLUTION 8
#define PWM_INITIAL_FREQ 1000

// Play a single tone
void playTone(int frequency, int duration) {
  if (frequency > 0) {
    ledcWriteTone(PWM_CHANNEL, frequency);
  } else {
    ledcWriteTone(PWM_CHANNEL, 0);
  }

  delay(duration);

  ledcWriteTone(PWM_CHANNEL, 0);
  delay(60);
}

// Tum Hi Ho - simplified melody
void melody() {
  // Melody phrase 1
  playTone(392, 400);   // G4
  playTone(440, 400);   // A4
  playTone(494, 600);   // B4
  playTone(440, 400);   // A4
  playTone(392, 600);   // G4

  playTone(349, 400);   // F4
  playTone(392, 400);   // G4
  playTone(440, 800);   // A4

  // Melody phrase 2
  playTone(392, 400);   // G4
  playTone(349, 400);   // F4
  playTone(330, 600);   // E4
  playTone(294, 800);   // D4

  delay(300);

  // Melody phrase 3
  playTone(330, 400);   // E4
  playTone(349, 400);   // F4
  playTone(392, 600);   // G4
  playTone(440, 600);   // A4
  playTone(392, 800);   // G4

  delay(500);
}

void setup() {
  Serial.begin(115200);

  // ESP32 Arduino Core 2.x
  ledcSetup(PWM_CHANNEL, PWM_INITIAL_FREQ, PWM_RESOLUTION);
  ledcAttachPin(BUZZER_PIN, PWM_CHANNEL);

  Serial.println("Tum Hi Ho Melody Ready!");
}

void loop() {
  melody();
  delay(2000);
}