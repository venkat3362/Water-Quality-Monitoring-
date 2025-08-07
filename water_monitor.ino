#define BLYNK_TEMPLATE_ID "TMPL3n9H-mpgJ"
#define BLYNK_TEMPLATE_NAME "Water Quality Monitor"
#define BLYNK_AUTH_TOKEN "OxeacOXCg4RWdK9UxWqWDSQ6LEQLQ_Cn"

#include <Wire.h>
#include <LiquidCrystal.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 15
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature DS18B20(&oneWire);

// Sensor Pins
#define turbPin 34
#define phPin 35

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "VishnuReddy-2.4G";
char pass[] = "Vishnu@22";

// LCD on direct pins (not I2C)
LiquidCrystal lcd(14, 27, 26, 25, 33, 32);

BlynkTimer timer;

float lastTemp = 0;
int lastTurbidity = 0;
float lastPh = 7.0;

const float TEMP_THRESHOLD = 2.0;
const int TURB_THRESHOLD = 20;
const float PH_THRESHOLD = 0.5;

unsigned long lastNotificationTime = 0;
const unsigned long notificationInterval = 60000; // 1 min

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  Blynk.begin(auth, ssid, pass);
  DS18B20.begin();

  pinMode(turbPin, INPUT);
  pinMode(phPin, INPUT);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Water Quality");
  lcd.setCursor(0, 1);
  lcd.print("Monitor Starting");
  delay(2000);

  DS18B20.requestTemperatures();
  lastTemp = DS18B20.getTempCByIndex(0);
  lastTurbidity = map(analogRead(turbPin), 0, 4095, 100, 0);
  int phRaw = analogRead(phPin);
  float phVoltage = phRaw * (3.3 / 4095.0);
  lastPh = 7 + ((2.5 - phVoltage) / 0.18);

  timer.setInterval(2000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}

void sendSensorData() {
  DS18B20.requestTemperatures();
  float temp = DS18B20.getTempCByIndex(0);
  if (temp == -127.00) {
    Serial.println("Temp read error");
    return;
  }

  int turbRaw = analogRead(turbPin);
  int turbidity = map(turbRaw, 0, 4095, 100, 0);

  int phRaw = analogRead(phPin);
  float phVoltage = phRaw * (3.3 / 4095.0);
  float pH = 7 + ((2.5 - phVoltage) / 0.18);

  Serial.printf("T: %.1f C | TUR: %d | pH: %.2f\n", temp, turbidity, pH);

  Blynk.virtualWrite(V1, temp);
  Blynk.virtualWrite(V2, turbidity);
  Blynk.virtualWrite(V3, pH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp, 0);
  lcd.print(" C TUR:");
  lcd.print(turbidity);
  lcd.setCursor(0, 1);
  lcd.print("pH:");
  lcd.print(pH, 1);

  checkAndSendNotifications(temp, turbidity, pH);
}

void checkAndSendNotifications(float temp, int turbidity, float pH) {
  if (millis() - lastNotificationTime < notificationInterval) return;

  bool shouldNotify = false;
  String notificationMsg = "Water Quality Alert: ";

  if (abs(temp - lastTemp) >= TEMP_THRESHOLD) {
    notificationMsg += "Temperature changed from " + String(lastTemp, 1) + " to " + String(temp, 1) + "°C. ";
    shouldNotify = true;
  }

  if (abs(turbidity - lastTurbidity) >= TURB_THRESHOLD) {
    notificationMsg += "Turbidity changed from " + String(lastTurbidity) + " to " + String(turbidity) + ". ";
    shouldNotify = true;
  }

  if (abs(pH - lastPh) >= PH_THRESHOLD) {
    notificationMsg += "pH changed from " + String(lastPh, 1) + " to " + String(pH, 1) + ". ";
    shouldNotify = true;
  }

  if (temp > 30) {
    notificationMsg += "Temperature too high (" + String(temp, 1) + "°C). ";
    shouldNotify = true;
  }

  if (turbidity > 70) {
    notificationMsg += "Water very cloudy (" + String(turbidity) + "). ";
    shouldNotify = true;
  }

  if (pH < 6.5 || pH > 8.5) {
    notificationMsg += "pH unsafe at " + String(pH, 1) + ". ";
    shouldNotify = true;
  }

  if (shouldNotify) {
    Blynk.logEvent("water_alert", notificationMsg);
    Serial.println("NOTIFICATION: " + notificationMsg);
    lastNotificationTime = millis();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ALERT!");
    String shortMsg = notificationMsg;
    if (shortMsg.length() > 16) shortMsg = shortMsg.substring(0, 16);
    lcd.setCursor(0, 1);
    lcd.print(shortMsg);
    delay(3000);
  }

  lastTemp = temp;
  lastTurbidity = turbidity;
  lastPh = pH;
}