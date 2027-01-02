# include "Radio.h"

constexpr int BUTTON_PIN = 14;

////Settings make sure to change.
uint32_t lapTime = 70000; //miliseconds
uint32_t trackLength = 40000; // cm
uint32_t laps = 4; // number of laps

//timing
uint32_t startTime = 0; // milliseconds since start
uint32_t lastBroadcast = 0;

bool running = false; 

Packet workout = {};

/// Starts the workout with a 5s countdown to get to the line
void startWorkout() {
  startTime = millis()+5000;
  running = true;
  Serial.println("Workout starting in 5 seconds...");
}


/// Stops workout
void stopWorkout() {
  running = false;
  Serial.println("Workout stopped.");
}

/// Checks the state of the button and starts or stops the workout accordingly, with debounce handling.
void checkButton() {
  static bool lastReading = HIGH; 
  static bool buttonState = HIGH;
  static uint32_t lastChange = 0;

  bool reading = digitalRead(BUTTON_PIN);
  if (reading != lastReading) {
    lastChange = millis();
  }
  if ((millis() - lastChange) > 50) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) {
        if (running) {
          stopWorkout();
        } else {
          startWorkout();
        }
      }
    }
  }
  lastReading = reading;
}

void broadcastWorkout() {
    if (millis()- lastBroadcast < 100) { // broadcast every 100 milliseconds
        return;
    }
    lastBroadcast = millis();

    workout.lapTime = lapTime; 
    workout.trackLength = trackLength;
    workout.laps = laps;
    workout.running = running;

    if (running){
        workout.elapsedTime = int32_t(millis() - startTime);
    } else {
        workout.elapsedTime = 0;
    }

    esp_now_send(BROADCAST, (uint8_t*)&workout, sizeof(workout)); 
}

void setup() { 
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    setupRadio();
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr,BROADCAST, 6);

    peer.channel = CHANNEL;
    peer.encrypt = false;
    peer.ifidx = WIFI_IF_STA;
   
    // Initialize ESP-NOW
    if (esp_now_add_peer(&peer) != ESP_OK) {
        Serial.println("Failed to add peer");
        delay(2000);
        ESP.restart();

    }

    Serial.println("Controller Ready");
    
}

void loop() {
    checkButton();

    if (running) {
        int32_t elapsed = int32_t(millis() - startTime);

        if (elapsed >= int32_t(lapTime * laps)) {
            stopWorkout();
            Serial.println("Workout completed.");
        }
    }

    broadcastWorkout();
    delay(1);
}
