#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int TRIG_PIN   = 27;
const int ECHO_PIN   = 26;
const int GREEN_LED  = 19;
const int YELLOW_LED = 18;
const int RED_LED    = 23;
const int BUZZER_PIN = 25;

// Distance thresholds in cm
const float CAUTION_CM  = 100.0f;  // > 100 cm = FREE
const float OCCUPIED_CM = 30.0f;   // <= 30 cm = STOP / FULL

const unsigned long MEASURE_INTERVAL_MS = 200;
const unsigned long SERIAL_INTERVAL_MS  = 500;

unsigned long lastMeasureMs = 0;
unsigned long lastSerialMs  = 0;
float currentDistanceCm = -1.0f;
bool buzzerActive = false;
unsigned long beepIntervalMs = 0;
unsigned long beepOnMs = 0;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000); // ~5 m timeout
  if (duration == 0) {
    return -1.0f;
  }

  float cm = (duration * 0.0343f) / 2.0f;
  if (cm > 400.0f) {
    return -1.0f;
  }
  return cm;
}

void setLeds(bool greenOn, bool yellowOn, bool redOn) {
  digitalWrite(GREEN_LED, greenOn ? HIGH : LOW);
  digitalWrite(YELLOW_LED, yellowOn ? HIGH : LOW);
  digitalWrite(RED_LED, redOn ? HIGH : LOW);
}

void updateBuzzer() {
  if (beepIntervalMs == 0) {
    if (buzzerActive) {
      noTone(BUZZER_PIN);
      buzzerActive = false;
    }
    return;
  }

  unsigned long phase = millis() % beepIntervalMs;
  if (phase < beepOnMs) {
    if (!buzzerActive) {
      tone(BUZZER_PIN, 1200);
      buzzerActive = true;
    }
  } else if (buzzerActive) {
    noTone(BUZZER_PIN);
    buzzerActive = false;
  }
}

void updateDisplay(const char* status, float distCm) {
  char line1[17];
  char line2[17];

  if (distCm < 0.0f) {
    snprintf(line1, sizeof(line1), "%-16s", "Dist: --.- cm");
  } else {
    snprintf(line1, sizeof(line1), "Dist:%6.1f cm  ", distCm);
  }
  snprintf(line2, sizeof(line2), "Spot: %-10s", status);

  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Parking");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(800);

  Serial.println("Smart Parking & Distance Monitor Ready");
}

void loop() {
  unsigned long now = millis();

  if (now - lastMeasureMs >= MEASURE_INTERVAL_MS) {
    lastMeasureMs = now;
    currentDistanceCm = readDistanceCm();

    const char* status = "NO OBJECT";

    if (currentDistanceCm < 0.0f) {
      setLeds(false, false, false);
      beepIntervalMs = 0;
      beepOnMs = 0;
      status = "OUT RANGE";
    } else if (currentDistanceCm > CAUTION_CM) {
      setLeds(true, false, false);
      beepIntervalMs = 0;
      beepOnMs = 0;
      status = "FREE";
    } else if (currentDistanceCm > OCCUPIED_CM) {
      setLeds(false, true, false);
      beepIntervalMs = 1000;
      beepOnMs = 150;
      status = "CAUTION";
    } else {
      setLeds(false, false, true);
      beepIntervalMs = 250;
      beepOnMs = 100;
      status = "STOP/FULL";
    }

    updateDisplay(status, currentDistanceCm);

    if (now - lastSerialMs >= SERIAL_INTERVAL_MS) {
      lastSerialMs = now;
      if (currentDistanceCm < 0.0f) {
        Serial.println("Distance: Out of Range | Status: OUT RANGE");
      } else {
        Serial.printf("Distance: %.1f cm | Status: %s\n", currentDistanceCm, status);
      }
    }
  }

  updateBuzzer();
  delay(10);
}