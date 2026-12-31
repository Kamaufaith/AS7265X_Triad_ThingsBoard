#ifndef TRIAD_SENSOR_H
#define TRIAD_SENSOR_H

#include <Arduino.h>

#define TRIAD_CHANNELS 18
#define TOTAL_SAMPLES 5

// AS7265x channel wavelengths
extern const int wavelengths[TRIAD_CHANNELS];

// Simulated spectral readings
extern float spectralValues[TRIAD_CHANNELS];

extern const char* currentSampleName;

// Initialise the simulated sensor
void beginTriadSensor();

// Acquire 18 simulated readings
void readSimulatedSpectrum();

#endif
