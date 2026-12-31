#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "triad_sensor.h"

// OLED display configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

// Pin definitions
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

// Display ready screen
void showReadyScreen() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("TRIAD SPECTROMETER");
    display.println("------------------");  
    display.println("System: READY");
    display.println("Sensor: AS7265X");
    display.println("Channels: 18");
    display.println();
    display.println("Press button to scan");

    display.display();
}

void showMeasuringScreen() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("TRIAD SPECTROMETER");
    display.println("------------------");
    display.println("SCAN COMPLETE");
    display.println("18 readings acquired");

    //display.setCursor(0, 43);
    //display.println("Acquiring spectra");

    display.display();
}

void showCompletedScreen() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("TRIAD SPECTROMETER");
    display.println("------------------");
    display.println("SCAN COMPLETE");
    display.println("18 readings acquired");

    display.display();
}

//void printSpectrum(){
//    Serial.println("SPECTRAL DATA");
    
//    for (int i = 0; i < TRIAD_CHANNELS; i++) {
//        Serial.print(wavelengths[i]);
//        Serial.print(" nm: ");
//        Serial.println(spectralValues[i]);
//    }

//    Serial.println("------------------");
//    Serial.println("18 channels acquired");
//}

void printSpectrum() {
    Serial.println();
    Serial.println("SPECTRAL DATA");
    Serial.print("Sample: ");
    Serial.println(currentSampleName);
    Serial.println("------------------");

    for (int i = 0; i < TRIAD_CHANNELS; i++) {
        Serial.print(wavelengths[i]);
        Serial.print(" nm: ");
        Serial.println(spectralValues[i], 2);
    }

    Serial.println("------------------");
    Serial.println("18 channels acquired");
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
    
    // Initialise the simulated sensor
    beginTriadSensor();

    // Initialise random number generator for simulated readings
    //randomSeed(micros());


    Serial.println("Instrument ready.");
    //Serial.println("System ready.");

    showReadyScreen();
}

void loop() {
    if (digitalRead(BUTTON_PIN) == LOW && !measurementRunning) {

        measurementRunning = true;

        Serial.println("\nMeasurement started!");

        showMeasuringScreen();

        digitalWrite(LED_PIN, HIGH);

        delay(1000); // Simulate measurement duration
        
        // Acquire 18 simulated readings
        readSimulatedSpectrum();

        // Display readings in serial monitor
        printSpectrum();

        digitalWrite(LED_PIN, LOW);

        showCompletedScreen();


        Serial.println("Measurement completed!");

        delay(2000);

        measurementRunning = false;

        showReadyScreen();

        // wait for button release
        while (digitalRead(BUTTON_PIN) == LOW) {
            delay(10);
        }
        delay(50);
    }
}


