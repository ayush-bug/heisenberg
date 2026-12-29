
#include <Arduino.h>

// ===================================
//       LED GADGET CONFIGURATION
// ===================================

const uint8_t ledPins[] = {
    D0, D1, D2, D4, D5, D8
};

const uint8_t BUTTON_PIN = D3;

const uint8_t LED_COUNT = 6;

// Button debounce
const unsigned long DEBOUNCE_TIME = 40;

bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;

// Animation settings
unsigned long previousMillis = 0;
unsigned long animationSpeed = 120;

uint8_t currentMode = 0;
uint8_t animationStep = 0;

const uint8_t TOTAL_MODES = 6;

// LED states
bool ledState[LED_COUNT] = {false};


// ===================================
//          LED CONTROL
// ===================================

void allOff() {
    for (uint8_t i = 0; i < LED_COUNT; i++) {
        digitalWrite(ledPins[i], LOW);
        ledState[i] = false;
    }
}

void allOn() {
    for (uint8_t i = 0; i < LED_COUNT; i++) {
        digitalWrite(ledPins[i], HIGH);
        ledState[i] = true;
    }
}

void setLED(uint8_t index, bool state) {
    if (index >= LED_COUNT) return;

    digitalWrite(ledPins[index], state ? HIGH : LOW);
    ledState[index] = state;
}


// ===================================
//          BUTTON HANDLER
// ===================================

void checkButton() {

    bool reading = digitalRead(BUTTON_PIN);

    if (reading != lastButtonReading) {
        lastDebounceTime = millis();
    }

    if (millis() - lastDebounceTime > DEBOUNCE_TIME) {

        if (reading != stableButtonState) {

            stableButtonState = reading;

            // Button pressed
            if (stableButtonState == LOW) {

                currentMode++;

                if (currentMode >= TOTAL_MODES) {
                    currentMode = 0;
                }

                animationStep = 0;
                previousMillis = millis();

                allOff();
            }
        }
    }

    lastButtonReading = reading;
}


// ===================================
//          MODE 1: CHASE
// ===================================

void modeChase() {

    allOff();

    setLED(animationStep, HIGH);

    animationStep++;

    if (animationStep >= LED_COUNT) {
        animationStep = 0;
    }
}


// ===================================
//          MODE 2: BLINK ALL
// ===================================

void modeBlink() {

    if (animationStep == 0) {
        allOn();
        animationStep = 1;
    }
    else {
        allOff();
        animationStep = 0;
    }
}


// ===================================
//       MODE 3: BOUNCE
// ===================================

void modeBounce() {

    allOff();

    setLED(animationStep, HIGH);

    static int8_t direction = 1;

    if (animationStep == LED_COUNT - 1) {
        direction = -1;
    }
    else if (animationStep == 0) {
        direction = 1;
    }

    animationStep += direction;
}


// ===================================
//      MODE 4: ALTERNATING
// ===================================

void modeAlternating() {

    allOff();

    for (uint8_t i = 0; i < LED_COUNT; i++) {

        if ((i % 2) == animationStep) {
            setLED(i, HIGH);
        }
    }

    animationStep = !animationStep;
}


// ===================================
//        MODE 5: FILL AND EMPTY
// ===================================

void modeFill() {

    allOff();

    if (animationStep <= LED_COUNT) {

        for (uint8_t i = 0; i < animationStep; i++) {
            setLED(i, HIGH);
        }
    }
    else {

        uint8_t count = animationStep - LED_COUNT;

        for (uint8_t i = 0; i < LED_COUNT - count; i++) {
            setLED(i, HIGH);
        }
    }

    animationStep++;

    if (animationStep > LED_COUNT * 2) {
        animationStep = 0;
    }
}


// ===================================
//        MODE 6: RANDOM
// ===================================

void modeRandom() {

    allOff();

    uint8_t randomLED = random(LED_COUNT);

    setLED(randomLED, HIGH);
}


// ===================================
//          SETUP
// ===================================

void setup() {

    Serial.begin(115200);

    // Configure LEDs
    for (uint8_t i = 0; i < LED_COUNT; i++) {
        pinMode(ledPins[i], OUTPUT);
        digitalWrite(ledPins[i], LOW);
    }

    // Configure pushbutton
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    randomSeed(micros());

    allOff();

    Serial.println("LED Gadget Started");
    Serial.println("Mode 1: Chase");
    Serial.println("Mode 2: Blink");
    Serial.println("Mode 3: Bounce");
    Serial.println("Mode 4: Alternating");
    Serial.println("Mode 5: Fill and Empty");
    Serial.println("Mode 6: Random");
}


// ===================================
//           MAIN LOOP
// ===================================

void loop() {

    checkButton();

    if (millis() - previousMillis >= animationSpeed) {

        previousMillis = millis();

        switch (currentMode) {

            case 0:
                modeChase();
                break;

            case 1:
                modeBlink();
                break;

            case 2:
                modeBounce();
                break;

            case 3:
                modeAlternating();
                break;

            case 4:
                modeFill();
                break;

            case 5:
                modeRandom();
                break;
        }
    }
}
