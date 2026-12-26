#pragma once
//
void initMux();
void initSensors(int sdaPin, int sclPin);
void pcaDisable();
void pcaSelect(uint8_t channel);
void checkSensors();
void leggiSensori();
bool testPCA9548AChannel(uint8_t channel);
//
