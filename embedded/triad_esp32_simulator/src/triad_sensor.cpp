
#include "triad_sensor.h"

// Wavelength mapping for the 18 AS7265x channels
const int wavelengths[TRIAD_CHANNELS] = {
    410, 435, 460, 485, 510, 535,
    560, 585, 610, 645, 680, 705,
    730, 760, 810, 860, 900, 940
};

// Storage for spectral intensity values
float spectralValues[TRIAD_CHANNELS] = {0};

// Initialise simulated sensor
void beginTriadSensor() {
    Serial.println("AS7265X Triad Simulator");
    Serial.println("18 spectral channels initialised.");
}

// Generate simulated spectral readings
void readSimulatedSpectrum() {

    for (int i = 0; i < TRIAD_CHANNELS; i++) {

        // Generate an illustrative intensity value
        spectralValues[i] = random(100, 1000);
    }
}
