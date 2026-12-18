#include <WiFi.h>
#include <ThingSpeak.h>
#include <LiquidCrystal.h>

//─── WiFi Credentials ────────────────────────────────────────────
const char* ssid     = "";
const char* password = "";

// ─── ThingSpeak ──────────────────────────────────────────────────
unsigned long channelNumber = ;
const char* writeAPIKey     = "XYZ";
WiFiClient client;

// ─── LCD (RS, EN, D4, D5, D6, D7) ───────────────────────────────
LiquidCrystal lcd(14, 27, 26, 25, 33, 32);

// ─── Sensor Config (ACS712) ──────────────────────────────────────
const int   currentPin         = 35;
const float zeroCurrentVoltage = 1.65;  // Tune this at 0A load
const float sensitivity        = 0.066; // 66mV/A for 30A module
                                         // 100mV/A for 20A module
                                         // 185mV/A for 5A module

// ─── Constant Voltage ────────────────────────────────────────────
const float voltage = 3.3;  // Fixed voltage for P = V × I

// ─── Shared Variables + Mutex ────────────────────────────────────
float currentValue = 0.0;
float powerValue   = 0.0;
SemaphoreHandle_t xMutex;

// ═══════════════════════════════════════════════════════════════════
// Task 1: Read Current + Calculate Power — Core 0
// ═══════════════════════════════════════════════════════════════════
void currentTask(void *pvParameters) {
  while (1) {
    float sumSquares = 0;
    int samples = 500;

    for (int i = 0; i < samples; i++) {
      int raw = analogRead(currentPin);
      float v = raw * (3.3f / 4095.0f);
      float delta = v - zeroCurrentVoltage;
      sumSquares += delta * delta;
      delayMicroseconds(200);
    }

    float rmsVoltage = sqrt(sumSquares / samples);
    float reading    = rmsVoltage / sensitivity;

    // Dead-band noise filter
    if (reading < 0.05f) reading = 0.0f;

    // Calculate power
    float power = voltage * reading;

    // Write to shared variables safely
    if (xSemaphoreTake(xMutex, portMAX_DELAY)) {
      currentValue = reading;
      powerValue   = power;
      xSemaphoreGive(xMutex);
    }

    Serial.print("Current: ");
    Serial.print(reading, 3);
    Serial.println(" A");
    Serial.print("Power:   ");
    Serial.print(power, 3);
    Serial.println(" W");
    Serial.println("─────────────────");

    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

// ═══════════════════════════════════════════════════════════════════
// Task 2: LCD Display — Core 1
// ═══════════════════════════════════════════════════════════════════
void lcdTask(void *pvParameters) {
  while (1) {
    float curr = 0, pwr = 0;

    if (xSemaphoreTake(xMutex, portMAX_DELAY)) {
      curr = currentValue;
      pwr  = powerValue;
      xSemaphoreGive(xMutex);
    }

    lcd.setCursor(0, 0);
    lcd.print("I=");
    lcd.print(curr, 2);
    lcd.print("A        ");

    lcd.setCursor(0, 1);
    lcd.print("P=");
    lcd.print(pwr, 2);
    lcd.print("W        ");

    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

// ═══════════════════════════════════════════════════════════════════
// Task 3: ThingSpeak Upload — Core 1
// ═══════════════════════════════════════════════════════════════════
void wifiTask(void *pvParameters) {
  while (1) {
    // Reconnect if disconnected
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi disconnected! Reconnecting...");
      WiFi.disconnect();
      delay(1000);
      WiFi.begin(ssid, password);

      int tries = 0;
      while (WiFi.status() != WL_CONNECTED && tries < 20) {
        delay(500);
        tries++;
      }

      if (WiFi.status() == WL_CONNECTED) {
        Serial.println("WiFi Reconnected!");
      } else {
        Serial.println("Reconnect failed, will retry...");
        vTaskDelay(15000 / portTICK_PERIOD_MS);
        continue;
      }
    }

    // Read shared values
    float val_current = 0, val_power = 0;
    if (xSemaphoreTake(xMutex, portMAX_DELAY)) {
      val_current = currentValue;
      val_power   = powerValue;
      xSemaphoreGive(xMutex);
    }

    // Upload to ThingSpeak
    ThingSpeak.setField(1, val_current);
    ThingSpeak.setField(2, val_power);
    int result = ThingSpeak.writeFields(channelNumber, writeAPIKey);

    if (result == 200) {
      Serial.println("ThingSpeak: Upload OK ✓");
    } else {
      Serial.print("ThingSpeak Error Code: ");
      Serial.println(result);
    }

    vTaskDelay(15000 / portTICK_PERIOD_MS);  // ThingSpeak min = 15s
  }
}

// ═══════════════════════════════════════════════════════════════════
// Setup
// ═══════════════════════════════════════════════════════════════════
void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  // LCD init
  lcd.begin(16, 2);
  lcd.print("Connecting WiFi ");

  // Create Mutex
  xMutex = xSemaphoreCreateMutex();

  // Connect WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 20) {
    delay(500);
    Serial.print(".");
    tries++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    lcd.clear();
    lcd.print("WiFi Connected!");
  } else {
    Serial.println("\nWiFi Failed! Running offline.");
    lcd.clear();
    lcd.print("WiFi Failed!    ");
  }

  ThingSpeak.begin(client);
  delay(1000);
  lcd.clear();

  // ─── Create FreeRTOS Tasks ────────────────────────────────────
  xTaskCreatePinnedToCore(currentTask, "CurrentTask", 4096, NULL, 2, NULL, 0);
  xTaskCreatePinnedToCore(lcdTask,     "LCDTask",     3072, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(wifiTask,    "WiFiTask",    8192, NULL, 1, NULL, 1);
}

void loop() {}