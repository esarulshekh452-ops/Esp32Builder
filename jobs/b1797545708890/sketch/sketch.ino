// ESP32-S3 N16R8 test sketch (no extra libraries needed)

#define LED_PIN -1   // Set your LED GPIO here (example: 48 or 38). -1 = no LED

unsigned long lastTick = 0;
int counter = 0;
bool ledState = false;

void setup() {
  Serial.begin(115200);
  delay(1500);  // wait for USB serial to come up

  if (LED_PIN >= 0) pinMode(LED_PIN, OUTPUT);

  Serial.println();
  Serial.println("ESP32 Builder test sketch is running!");
  Serial.printf("Chip: %s, cores: %d\n", ESP.getChipModel(), ESP.getChipCores());
  Serial.printf("Flash size: %u MB\n", ESP.getFlashChipSize() / (1024 * 1024));
  Serial.printf("PSRAM size: %u MB\n", ESP.getPsramSize() / (1024 * 1024));
}

void loop() {
  if (millis() - lastTick >= 1000) {
    lastTick = millis();
    counter++;
    ledState = !ledState;
    if (LED_PIN >= 0) digitalWrite(LED_PIN, ledState);
    Serial.printf("Alive for %d seconds\n", counter);
  }
}