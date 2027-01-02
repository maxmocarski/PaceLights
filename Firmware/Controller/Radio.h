#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

constexpr uint8_t CHANNEL = 1;

constexpr uint8_t BROADCAST[] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

struct Packet {
    uint32_t lapTime;
    int32_t elapsedTime;
    uint32_t trackLength;
    uint32_t laps;
    bool running;
};

inline void setupRadio() {

    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);

    esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE);

    if (esp_now_init() != ESP_OK) {
        Serial.println("ESP-NOW failed");
        delay(2000);
        ESP.restart();
    }

    Serial.println("ESP-NOW ready");
}