// Smart Faculty Door - wake, calibrated ADC, Wi-Fi timeout, GPIO hold, deep sleep (ESP32)
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <GxEPD2_BW.h>
#include "driver/gpio.h"

#define EPD_PWR_PIN   GPIO_NUM_4   // AO3401 gate: LOW = display ON, HIGH = OFF (100k pull-up)
#define WAKE_BTN_PIN  GPIO_NUM_33  // wake button to GND (EXT0)
#define VBAT_ADC_PIN  34           // ADC1, 1M/1M divider + 100 nF
#define WIFI_TIMEOUT_MS 5000

RTC_DATA_ATTR char     lastHash[65] = {0};
RTC_DATA_ATTR uint32_t nextSleepSec = 35;   // updated from the MQTT meta message

uint32_t readBatteryMilliVolts() {
  analogSetPinAttenuation(VBAT_ADC_PIN, ADC_11db);
  uint32_t sum = 0;
  for (int i = 0; i < 16; i++) sum += analogReadMilliVolts(VBAT_ADC_PIN); // factory-calibrated
  return (sum / 16) * 2;                     // undo the 1:2 divider
}

void displayPower(bool on) {
  gpio_hold_dis(EPD_PWR_PIN);                // release hold after wake-up
  pinMode(EPD_PWR_PIN, OUTPUT);
  digitalWrite(EPD_PWR_PIN, on ? LOW : HIGH);
}

bool connectWiFi() {                         // cached channel/BSSID from RTC memory
  uint32_t t0 = millis();
  WiFi.begin();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - t0 > WIFI_TIMEOUT_MS) return false;
    delay(20);
  }
  return true;
}

void goToDeepSleep(uint32_t sleepSec) {
  digitalWrite(EPD_PWR_PIN, HIGH);           // display OFF
  gpio_hold_en(EPD_PWR_PIN);                 // keep the level during sleep
  gpio_deep_sleep_hold_en();
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  esp_sleep_enable_ext0_wakeup(WAKE_BTN_PIN, 0);
  esp_sleep_enable_timer_wakeup((uint64_t)sleepSec * 1000000ULL);
  esp_deep_sleep_start();
}

void setup() {
  // TODO: read battery, connect Wi-Fi, check MQTT meta hash, refresh display if changed
  goToDeepSleep(nextSleepSec);
}

void loop() {}
