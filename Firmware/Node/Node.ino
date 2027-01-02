#include "Radio.h"
#include "Timing.h"
#include <Adafruit_NeoPixel.h>

constexpr int LED_PIN = 4;
constexpr int NUM_LEDS = 15;

constexpr uint32_t positionCM = 0;
constexpr uint8_t brightness = 60;

constexpr uint32_t timeoutMS = 3000;

Adafruit_NeoPixel lights(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

struct ReceivedData { Packet workout; uint32_t receivedAt; };

QueueHandle_t inbox;

ReceivedData latest = {};

bool lightState = false;

void turnOn() {
    lights.fill(lights.Color(0,255,0));
    lights.show();
    lightState = true;
}

void turnOff() {
    lights.clear();
    lights.show();
    lightState = false;
}

void receiveData(
    const esp_now_recv_info_t *info,
    const uint8_t *data,
    int len
) {
    if (len != sizeof(Packet)) {
        return;
    }

    ReceivedData incoming = {};
    memcpy(&incoming.workout,data,sizeof(Packet));
    incoming.receivedAt = millis();
    xQueueOverwrite(inbox,&incoming);
}

void updateLights() {
    uint32_t packetAge = millis() - latest.receivedAt;
    Packet& workout = latest.workout; 
    if (!workout.running || packetAge >= timeoutMS) {
        if (lightState){
            turnOff();
        }
        return;
    }
    int32_t elapsed =
        workout.elapsedTime + int32_t(packetAge);

    bool active = shouldLight(
        elapsed,
        positionCM,
        workout.trackLength,
        workout.lapTime
    );

    if (elapsed >= int32_t(workout.lapTime * workout.laps)) {
        active = false;
    }

    if (active && !lightState) {
        turnOn();
    }

    if (!active && lightState) {
        turnOff();
    }
}

void setup() {
    Serial.begin(115200);
    lights.begin();
    lights.setBrightness(brightness);
    
    ///start test
    lights.fill(lights.Color(0,255,0));
    lights.show();

    delay(300);
    turnOff();
    inbox = xQueueCreate(1, sizeof(ReceivedData));

    if (inbox == nullptr) {
        ESP.restart();
        return;
    }
    setupRadio();

    ESP_ERROR_CHECK( esp_now_register_recv_cb(receiveData) );

    Serial.println("Node Ready");
}

void loop() {
    xQueueReceive(inbox, &latest,0);
    updateLights();
    delay(1);
}
    