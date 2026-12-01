
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <DHT.h>
#include <SPI.h>
#include <Wire.h>
#include <RTClib.h>

// ========================================
// 1. HARDWARE CONFIGURATION
// ========================================

#define HARDWARE_TYPE MD_MAX72XX::PAROLA_HW
#define MAX_DEVICES 4
#define CS_PIN 10

#define DHT_PIN 2
#define DHT_TYPE DHT22

#define DISPLAY_SPEED 50
#define DHT_INTERVAL 2500

// ========================================
// 2. OBJECTS
// ========================================

MD_Parola P(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);
DHT dht(DHT_PIN, DHT_TYPE);
RTC_DS1307 rtc;

// ========================================
// 3. GLOBAL VARIABLES
// ========================================

char displayText[40];
char numberText[10];

float temperatureC = 0;
float humidity = 0;

bool sensorReady = false;

unsigned long lastDHTRead = 0;

enum Page {
  CLOCK_PAGE,
  TEMP_C_PAGE,
  HUMIDITY_PAGE,
  DATE_PAGE
};

Page currentPage = CLOCK_PAGE;

// ========================================
// 4. READ DHT22 SENSOR
// ========================================

void readSensor() {

  if (millis() - lastDHTRead >= DHT_INTERVAL) {

    lastDHTRead = millis();

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (!isnan(h) && !isnan(t)) {

      humidity = h;
      temperatureC = t;

      sensorReady = true;

      Serial.print("Temperature: ");
      Serial.print(temperatureC);
      Serial.println(" C");

      Serial.print("Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");

    } else {

      Serial.println("DHT22 reading failed!");
    }
  }
}

// ========================================
// 5. DISPLAY CLOCK
// ========================================

void showClock() {

  DateTime now = rtc.now();

  snprintf(
    displayText,
    sizeof(displayText),
    "%02d:%02d",
    now.hour(),
    now.minute()
  );

  Serial.print("Time: ");
  Serial.println(displayText);

  P.displayText(
    displayText,
    PA_CENTER,
    DISPLAY_SPEED,
    3000,
    PA_PRINT,
    PA_NO_EFFECT
  );
}

// ========================================
// 6. DISPLAY TEMPERATURE CELSIUS
// ========================================

void showTemperatureC() {

  if (sensorReady) {

    dtostrf(temperatureC, 4, 1, numberText);

    snprintf(
      displayText,
      sizeof(displayText),
      "TEMP %s C",
      numberText
    );

  } else {

    strcpy(displayText, "SENSOR ERROR");
  }

  P.displayText(
    displayText,
    PA_LEFT,
    DISPLAY_SPEED,
    1000,
    PA_SCROLL_LEFT,
    PA_SCROLL_LEFT
  );
}

// ========================================
// 7. DISPLAY HUMIDITY
// ========================================

void showHumidity() {

  if (sensorReady) {

    dtostrf(humidity, 4, 1, numberText);

    snprintf(
      displayText,
      sizeof(displayText),
      "HUMIDITY %s%%",
      numberText
    );

  } else {

    strcpy(displayText, "SENSOR ERROR");
  }

  P.displayText(
    displayText,
    PA_LEFT,
    DISPLAY_SPEED,
    1000,
    PA_SCROLL_LEFT,
    PA_SCROLL_LEFT
  );
}

// ========================================
// 8. DISPLAY DATE
// ========================================

void showDate() {

  DateTime now = rtc.now();

  const char* days[] = {
    "Sunday",
    "Monday",
    "Tuesday",
    "Wednesday",
    "Thursday",
    "Friday",
    "Saturday"
  };

  snprintf(
    displayText,
    sizeof(displayText),
    "%s %02d-%02d-%04d",
    days[now.dayOfTheWeek()],
    now.day(),
    now.month(),
    now.year()
  );

  P.displayText(
    displayText,
    PA_LEFT,
    DISPLAY_SPEED,
    1000,
    PA_SCROLL_LEFT,
    PA_SCROLL_LEFT
  );
}

// ========================================
// 9. CHANGE DISPLAY PAGE
// ========================================

void nextPage() {

  switch (currentPage) {

    case CLOCK_PAGE:

      currentPage = TEMP_C_PAGE;
      showTemperatureC();

      break;

    case TEMP_C_PAGE:

      currentPage = HUMIDITY_PAGE;
      showHumidity();

      break;

    case HUMIDITY_PAGE:

      currentPage = DATE_PAGE;
      showDate();

      break;

    case DATE_PAGE:

      currentPage = CLOCK_PAGE;
      showClock();

      break;
  }
}

// ========================================
// 10. SETUP
// ========================================

void setup() {

  Serial.begin(9600);

  Wire.begin();

  // Initialize LED Matrix
  P.begin();
  P.setIntensity(3);
  P.displayClear();

  // Initialize DHT22
  dht.begin();

  // Initialize RTC
  if (!rtc.begin()) {

    Serial.println("RTC not detected!");

    strcpy(displayText, "RTC ERROR");

    P.displayText(
      displayText,
      PA_CENTER,
      DISPLAY_SPEED,
      0,
      PA_PRINT,
      PA_NO_EFFECT
    );

    while (true) {
      P.displayAnimate();
    }
  }

  // Set RTC time if RTC is not running
  if (!rtc.isrunning()) {

    rtc.adjust(
      DateTime(F(__DATE__), F(__TIME__))
    );
  }

  Serial.println("==========================");
  Serial.println("DIGITAL CLOCK SYSTEM");
  Serial.println("SYSTEM STARTED");
  Serial.println("==========================");

  // Initial sensor reading
  lastDHTRead = millis() - DHT_INTERVAL;
  readSensor();

  // Initial display
  currentPage = CLOCK_PAGE;
  showClock();
}

// ========================================
// 11. MAIN LOOP
// ========================================

void loop() {

  // Read sensor continuously
  readSensor();

  // Run LED Matrix animation
  if (P.displayAnimate()) {

    nextPage();
  }
}
