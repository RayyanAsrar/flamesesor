// ESP32-S3 flame sensor test (4-pin module: VCC, GND, D0, A0)
// Wiring: VCC -> 3V3, GND -> GND, D0 -> GPIO 6, A0 -> GPIO 7 (ADC1)

const int FLAME_D0 = 6;
const int FLAME_A0 = 7;
const int FIRE_BELOW = 250;   // A0 drops to ~100 near flame, idle is ~430

bool onFire = false;
int hitCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(FLAME_D0, INPUT);
  analogReadResolution(12);     // 0..4095
  Serial.println("Flame sensor ready. Hold a lighter flame 20-30 cm away.");
}

void loop() {
  int d = digitalRead(FLAME_D0);
  int a = analogRead(FLAME_A0);

  // Count consecutive readings below the threshold so a flicker doesn't trigger it
  hitCount = (a < FIRE_BELOW) ? hitCount + 1 : 0;

  if (!onFire && hitCount >= 3) {
    onFire = true;
    Serial.println("🔥 FIRE DETECTED");
  }
  if (onFire && hitCount == 0) {
    onFire = false;
    Serial.println("Fire cleared");
  }

  Serial.printf("A0=%4d  D0=%d  %s\n", a, d, onFire ? "FIRE" : "clear");
  delay(300);
}