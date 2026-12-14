#ifndef VOLTAGE_CONTROLLER
#define VOLTAGE_CONTROLLER

const float slowVoltageMultiplier = 0.8;

float getVoltageMultiplier();
void voltageControllerLoop(void*);

#endif