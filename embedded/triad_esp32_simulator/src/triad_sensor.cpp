
#include "triad_sensor.h"

// Wavelength mapping for the 18 AS7265x channels
const int wavelengths[TRIAD_CHANNELS] = {
    410, 435, 460, 485, 510, 535,
    560, 585, 610, 645, 680, 705,
    730, 760, 810, 860, 900, 940
};

// Names of the five samples in the csv dataset
const char* sampleNames[TOTAL_SAMPLES] = {
    "Uranium Ore",
    "Copper",
    "Banana",
    "Wood",
    "Unknown"
};

// Spectral readings copied from the csv dataset
const float sampleData[TOTAL_SAMPLES][TRIAD_CHANNELS] = {
    
    // Uranium Ore
    {
       2124.92, 650.51, 1440.37, 513.56, 809.12, 1063.64, 
       2124.92, 650.51, 1440.37, 513.56, 809.12, 1063.64,
       2124.92, 650.51, 1440.37, 513.56, 809.12, 1063.64
    },

    // Copper
    {
        921.65, 1537.93, 4479.57, 741.30, 2306.10, 4041.70,
        7921.65, 1537.93, 4479.57, 741.30, 2306.10, 4041.70,
        7921.65, 1537.93, 4479.57, 741.30, 2306.10, 4041.70
    },

    // Banana
    {
        827.97, 239.87, 412.21, 147.90, 384.35, 1054.57,
        827.97, 239.87, 412.21, 147.90, 384.35, 1054.57,
        827.97, 239.87, 412.21, 147.90, 384.35, 1054.57
    },

    // Wood
    {
        1564.26, 453.09, 979.11, 274.93, 495.30, 803.31,
        1564.26, 453.09, 979.11, 274.93, 495.30, 803.31,
        1564.26, 453.09, 979.11, 274.93, 495.30, 803.31
    },

    // Unknown
    {
        2278.35, 771.93, 1616.76, 420.10, 698.96, 1053.17,
        2278.35, 771.93, 1616.76, 420.10, 698.96, 1053.17,
        2278.35, 771.93, 1616.76, 420.10, 698.96, 1053.17
    }
};

// Storage for spectral intensity values
float spectralValues[TRIAD_CHANNELS] = {0};

// Name of the currently selected sample
const char* currentSampleName = "";

// Initialise simulated sensor
void beginTriadSensor() {
    Serial.println("AS7265X Triad Simulator");
    Serial.println("18 spectral channels initialised.");
    Serial.println("CSV sample dataset loaded.");
}

// Load the next sample from the dataset
void readSimulatedSpectrum() {
    static int sampleIndex = 0;

    // select the current sample
    currentSampleName = sampleNames[sampleIndex];

    // Copy the 18 readings into the spectral array
    for (int i = 0; i < TRIAD_CHANNELS; i++) {
        spectralValues[i] = sampleData[sampleIndex][i];
    }

    // Move to the next sample
    sampleIndex++;
    // Return to the first sample if we reach the end of the dataset
    if (sampleIndex >= TOTAL_SAMPLES) {
        sampleIndex = 0;
    }
}
// Generate simulated spectral readings
//void readSimulatedSpectrum() {

//    for (int i = 0; i < TRIAD_CHANNELS; i++) {

        // Generate an illustrative intensity value
//        spectralValues[i] = random(100, 1000);
//    }
//}
