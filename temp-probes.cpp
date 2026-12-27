/*
   Copyright (c) 2026 David K. Fox
   This software is licensed under the MIT License. See the license file for details.
   Source: github.com/foxdk/pump-controller-2
 */
#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "temp-probes.h"
#include "logger.h"

#define ONE_WIRE_BUS D1

// NOTE: Reading the temperature probes is a two-step process, with a required wait between them
//
//   Step 1: call sensors.requestTemperatures()
//   Step 2: after waiting at least 750 ms after Step 1, call sensors.getTempCByIndex(x)
//
// The wait between the calls is required, if you don't wait that long, you will read the old value

const unsigned long MIN_WAIT_BETWEEN_REQUEST_AND_GET_TEMPS = 1000UL; // SEE NOTE above 

bool initialized = false;
unsigned long lastRequestAt = 0;

// Set up a oneWire instance to communicate with the sensor
OneWire oneWire(ONE_WIRE_BUS);

// Pass the oneWire reference to the Dallas Temperature library
DallasTemperature sensors(&oneWire);

void initializeSensors() {
  // Initialize the sensor
  sensors.begin();

  // Check if a sensor is actually connected
  if (sensors.getDeviceCount() != 2) {
    initialized = false;
    Serial.print("Found ");
    Serial.print(sensors.getDeviceCount());
    Serial.println(" sensor(s). Check your wiring and 4.7k resistor.");
  } else {
    initialized = true;
    Serial.println("Found 2 sensors. Setting resolution to 12-bit.");
    // Max resolution (takes ~750ms to convert temperature)
    sensors.setResolution(12);
  }
}

void readAndLogTemps() {
  float probeInF = 0.0f;
  float probeOutF = 0.0f;

  // Get the results of the previous reading, this is part two of a two-step process, see NOTE at top of file
  float probeInC = sensors.getTempCByIndex(0);
  float probeOutC = sensors.getTempCByIndex(1);

  // Check if the reading is valid (-127 means disconnected/bad pull-up resistor)
  if (probeInC != DEVICE_DISCONNECTED_C && probeOutC != DEVICE_DISCONNECTED_C) {
    probeInF = DallasTemperature::toFahrenheit(probeInC);
    probeOutF = DallasTemperature::toFahrenheit(probeOutC);
    logTemperatures(probeInF, probeOutF);
  } else {
    initialized = false;
    Serial.println("Error: Could not read temperature data. Check connections.");
  }
}

// **** PUBLIC FUNCTIONS ****

void setupTemperatureProbes() {
  initialized = false;
  lastRequestAt = 0;
}

void initiateTemperatureLoggingSequence() {
  if (!initialized) {
    initializeSensors();
    if (!initialized) {
      return;
    }
  }

  lastRequestAt = millis();
  // Command the sensor to take a reading, this is part one of a two-step process--see NOTE at top of file
  sensors.requestTemperatures();
}

void handleTemperatureProbes() {
  unsigned long now = millis();
  if (lastRequestAt != 0 && (now - lastRequestAt) >= MIN_WAIT_BETWEEN_REQUEST_AND_GET_TEMPS) {
    lastRequestAt = 0;
    readAndLogTemps();
  }
}
