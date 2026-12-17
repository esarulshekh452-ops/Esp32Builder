
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>

// ======================================
// CONFIGURATION
// ======================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

#define OLED_SDA 8
#define OLED_SCL 9
#define TOUCH_PIN 4

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// Weather location: Kolkata
const float LATITUDE = 22.5726;
const float LONGITUDE = 88.3639;

// ======================================
// OBJECTS
// ======================================

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

WiFiClientSecure secureClient;

// ======================================
// VARIABLES
// ======================================

enum ScreenMode {
  CLOCK_SCREEN,
  WEATHER_SCREEN,
  BUDDY_SCREEN
};

ScreenMode currentScreen = CLOCK_SCREEN;

float temperature = 0;
float feelsLike = 0;
float humidity = 0;
float windSpeed = 0;

int weatherCode = 0;

bool weatherAvailable = false;

unsigned long lastWeatherUpdate = 0;
unsigned long lastAnimation = 0;
unsigned long lastTouch = 0;

bool previousTouch = false;
int animationFrame = 0;

// ======================================
// WIFI
// ======================================

void connectWiFi() {

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(15, 20);
  display.println("Connecting WiFi...");
  display.display();

  unsigned long start = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - start < 20000) {
    delay(300);
  }
}

// ======================================
// TIME
// ======================================

void setupClock() {

  configTzTime(
    "IST-5:30",
    "pool.ntp.org",
    "time.google.com"
  );
}

// ======================================
// WEATHER API
// ======================================

void updateWeather() {

  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  String url =
    "https://api.open-meteo.com/v1/forecast?"
    "latitude=" + String(LATITUDE, 4) +
    "&longitude=" + String(LONGITUDE, 4) +
    "&current=temperature_2m,"
    "relative_humidity_2m,"
    "apparent_temperature,"
    "weather_code,"
    "wind_speed_10m"
    "&timezone=Asia%2FKolkata";

  HTTPClient http;

  secureClient.setInsecure();

  http.setTimeout(10000);

  if (!http.begin(secureClient, url)) {
    return;
  }

  int response = http.GET();

  if (response == HTTP_CODE_OK) {

    String payload = http.getString();

    JsonDocument doc;

    DeserializationError error =
      deserializeJson(doc, payload);

    if (!error) {

      JsonObject current = doc["current"];

      if (!current.isNull()) {

        temperature =
          current["temperature_2m"] | 0.0;

        feelsLike =
          current["apparent_temperature"] | 0.0;

        humidity =
          current["relative_humidity_2m"] | 0.0;

        windSpeed =
          current["wind_speed_10m"] | 0.0;

        weatherCode =
          current["weather_code"] | 0;

        weatherAvailable = true;
      }
    }
  }

  http.end();

  lastWeatherUpdate = millis();
}

// ======================================
// WEATHER DESCRIPTION
// ======================================

String weatherDescription(int code) {

  if (code == 0) return "Clear Sky";
  if (code <= 2) return "Partly Cloudy";
  if (code == 3) return "Cloudy";
  if (code <= 48) return "Foggy";
  if (code <= 57) return "Drizzle";
  if (code <= 67) return "Rain";
  if (code <= 77) return "Snow";
  if (code <= 82) return "Rain Showers";
  if (code <= 86) return "Snow Showers";
  if (code >= 95) return "Thunderstorm";

  return "Unknown";
}

// ======================================
// CLOCK SCREEN
// ======================================

void drawClock() {

  struct tm timeInfo;

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);

  display.print("MY DESK  ");
  display.print(WiFi.status() == WL_CONNECTED
                ? "ONLINE" : "OFFLINE");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  if (getLocalTime(&timeInfo, 10)) {

    char timeString[10];

    strftime(
      timeString,
      sizeof(timeString),
      "%I:%M",
      &timeInfo
    );

    display.setTextSize(3);
    display.setCursor(12, 19);
    display.print(timeString);

    display.setTextSize(1);

    display.setCursor(104, 25);
    strftime(
      timeString,
      sizeof(timeString),
      "%p",
      &timeInfo
    );
    display.print(timeString);

    char dateString[25];

    strftime(
      dateString,
      sizeof(dateString),
      "%a, %d %b %Y",
      &timeInfo
    );

    display.setCursor(20, 52);
    display.print(dateString);

  } else {

    display.setTextSize(1);
    display.setCursor(20, 30);
    display.print("Syncing time...");
  }

  display.display();
}

// ======================================
// WEATHER SCREEN
// ======================================

void drawWeather() {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("LOCAL WEATHER");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  if (!weatherAvailable) {

    display.setCursor(12, 30);
    display.print("Waiting for weather...");

    display.display();
    return;
  }

  display.setTextSize(3);
  display.setCursor(2, 19);
  display.print(temperature, 1);

  display.setTextSize(1);
  display.print(" C");

  display.setCursor(2, 49);
  display.print(weatherDescription(weatherCode));

  display.setCursor(88, 20);
  display.print("HUMID");

  display.setCursor(92, 32);
  display.print((int)humidity);
  display.print("%");

  display.setCursor(87, 46);
  display.print("FEELS ");
  display.print((int)feelsLike);
  display.print("C");

  display.display();
}

// ======================================
// DESK BUDDY
// ======================================

void drawBuddy() {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("YOUR DESK BUDDY");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  int centerX = 64;
  int centerY = 37;

  int bounce = (animationFrame % 2) * 2;

  // Face
  display.drawRoundRect(
    30, 19 + bounce,
    68, 40,
    12,
    SSD1306_WHITE
  );

  // Eyes
  if (animationFrame % 8 == 6) {

    // Blinking
    display.drawLine(
      45, 34 + bounce,
      54, 34 + bounce,
      SSD1306_WHITE
    );

    display.drawLine(
      74, 34 + bounce,
      83, 34 + bounce,
      SSD1306_WHITE
    );

  } else {

    display.fillCircle(
      49, 34 + bounce,
      4,
      SSD1306_WHITE
    );

    display.fillCircle(
      78, 34 + bounce,
      4,
      SSD1306_WHITE
    );
  }

  // Smile
  display.drawLine(
    54, 44 + bounce,
    58, 47 + bounce,
    SSD1306_WHITE
  );

  display.drawLine(
    58, 47 + bounce,
    69, 47 + bounce,
    SSD1306_WHITE
  );

  display.drawLine(
    69, 47 + bounce,
    73, 44 + bounce,
    SSD1306_WHITE
  );

  display.setCursor(39, 57);
  display.print("Hello Human!");

  display.display();
}

// ======================================
// TOUCH CONTROL
// ======================================

void checkTouch() {

  bool touched = digitalRead(TOUCH_PIN);

  if (touched && !previousTouch &&
      millis() - lastTouch > 300) {

    currentScreen = (ScreenMode)(
      (currentScreen + 1) % 3
    );

    lastTouch = millis();

  }

  previousTouch = touched;
}

// ======================================
// SETUP
// ======================================

void setup() {

  Serial.begin(115200);

  pinMode(TOUCH_PIN, INPUT);

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDR
      )) {

    Serial.println("OLED not found!");
    while (true) delay(1000);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(20, 25);
  display.print("DESK BUDDY");
  display.display();

  delay(1000);

  connectWiFi();

  setupClock();

  updateWeather();
}

// ======================================
// MAIN LOOP
// ======================================

void loop() {

  checkTouch();

  // Weather refresh every 10 minutes
  if (millis() - lastWeatherUpdate >
      600000UL) {

    updateWeather();
  }

  // Reconnect WiFi
  static unsigned long lastReconnect = 0;

  if (WiFi.status() != WL_CONNECTED &&
      millis() - lastReconnect > 15000) {

    lastReconnect = millis();
    WiFi.reconnect();
  }

  // Buddy animation
  if (currentScreen == BUDDY_SCREEN &&
      millis() - lastAnimation > 350) {

    lastAnimation = millis();
    animationFrame++;
  }

  // Screen rendering
  static unsigned long lastDraw = 0;

  if (millis() - lastDraw > 200) {

    lastDraw = millis();

    switch (currentScreen) {

      case CLOCK_SCREEN:
        drawClock();
        break;

      case WEATHER_SCREEN:
        drawWeather();
        break;

      case BUDDY_SCREEN:
        drawBuddy();
        break;
    }
  }

  delay(5);
}
