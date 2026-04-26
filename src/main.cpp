#include <Arduino.h>
#include <M5Unified.h>
#include <FastLED.h>

// Solenoid Control: G39 (PortA of NZ2sub2)  L=ON
// Solenoid State  : G8  (PortB of NZ2sub2)  L=Lock, H=Unlock

#define PIN_SOLENOID_STATE  8
#define PIN_SOLENOID_CTRL   39
#define PIN_LED             35  // ATOMS3Lite built-in RGB LED
#define NUM_LEDS            1

CRGB leds[NUM_LEDS];

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);

    pinMode(PIN_SOLENOID_STATE, INPUT_PULLUP);
    pinMode(PIN_SOLENOID_CTRL, OUTPUT);
    digitalWrite(PIN_SOLENOID_CTRL, HIGH);  // default: H (solenoid OFF)

    FastLED.addLeds<SK6812, PIN_LED, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(50);
}

void loop() {
    M5.update();

    bool btnPressed = M5.BtnA.isPressed();
    bool isLocked   = (digitalRead(PIN_SOLENOID_STATE) == LOW);  // L=Lock

    if (btnPressed) {
        digitalWrite(PIN_SOLENOID_CTRL, LOW);   // solenoid ON
        leds[0] = CRGB::Red;
    } else {
        digitalWrite(PIN_SOLENOID_CTRL, HIGH);  // solenoid OFF
        leds[0] = isLocked ? CRGB::Green : CRGB::Blue;
    }

    FastLED.show();
    delay(10);
}
