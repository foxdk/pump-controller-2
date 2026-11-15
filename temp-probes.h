/*
   Copyright (c) 2026 David K. Fox
   This software is licensed under the MIT License. See the license file for details.
   Source: github.com/foxdk/pump-controller-2
 */
#ifndef TempProbes_h
#define TempProbes_h

typedef struct {
    float probeInF;
    float probeOutF;
} Temperatures;

void setupTemperatureProbes() {
Temperatures readTemperatures();

#endif  // TempProbes_h
