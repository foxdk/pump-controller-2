/*
   Copyright (c) 2026 David K. Fox
   This software is licensed under the MIT License. See the license file for details.
   Source: github.com/foxdk/pump-controller-2
 */
#include <OneWire.h>
#include <DallasTemperature.h>
#include "temp-probes.h"

#define ONE_WIRE_BUS D1

bool initialized = false;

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

// **** PUBLIC FUNCTIONS ****

void setupTemperatureProbes() {
  initialized = false;
}

Temperatures readTemperatures() {
  Temperatures temperatures;
  temperatures.probeInF = 0.0f;
  temperatures.probeOutF = 0.0f;

  if (!initialized) {
    initializeSensors();
    if (!initialized) {
      return temperatures;
    }
  }

  // Command the sensor to take a reading
  sensors.requestTemperatures();

  // Fetch temperature from the first sensor found (index 0)
  float probeInC = sensors.getTempCByIndex(0);
  float probeOutC = sensors.getTempCByIndex(1);

  // Check if the reading is valid (-127 means disconnected/bad pull-up resistor)
  if (probeInC != DEVICE_DISCONNECTED_C && probeOutC != DEVICE_DISCONNECTED_C) {
    temperatures.probeInF = DallasTemperature::toFahrenheit(probeInC);
    temperatures.probeOutF = DallasTemperature::toFahrenheit(probeOutC);
  } else {
    initialized = false;
    Serial.println("Error: Could not read temperature data. Check connections.");
  }

  return temperatures;
}
