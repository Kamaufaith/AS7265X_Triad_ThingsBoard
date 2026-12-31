
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

#define SDA_PIN 21
#define SCL_PIN 22

#define LED_PIN 2
#define BUTTON_PIN 18

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);

bool measurementRunning = false;

void showReadyScreen() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("TRIAD SPECTROMETER");

    display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

    display.setCursor(0, 24);
    display.println("System: READY");

    display.setCursor(0, 42);
    display.println("Press button to scan");

    display.display();
}

void showMeasuringScreen() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("TRIAD SPECTROMETER");

    display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

    display.setCursor(0, 25);
    display.println("MEASURING...");

    display.setCursor(0, 43);
    display.println("Acquiring spectra");

    display.display();
}

void setup() {
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Wire.begin(SDA_PIN, SCL_PIN);

    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
        Serial.println("OLED initialisation failed!");
        while (true);
    }

    Serial.println("TRIAD SPECTROMETER");
    Serial.println("System ready.");

    showReadyScreen();
}

void loop() {
    if (digitalRead(BUTTON_PIN) == LOW && !measurementRunning) {

        measurementRunning = true;

        Serial.println("Measurement started!");

        showMeasuringScreen();

        digitalWrite(LED_PIN, HIGH);

        delay(3000); // Simulate measurement duration

        digitalWrite(LED_PIN, LOW);

        Serial.println("Measurement completed!");

        measurementRunning = false;

        showReadyScreen();

        delay(300); // Basic button debounce
    }
}


