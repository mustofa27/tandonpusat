#pragma once

bool readSingleSensorValue(uint16_t& dist_mm);
bool readWaterSensor(uint8_t sampleCount = 5);
void simulateWaterSensor();
void resetSensorUART();
void checkBlindSensor();
bool isTankFullByBlind();
