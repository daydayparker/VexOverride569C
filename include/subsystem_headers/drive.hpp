#ifndef DRIVE
#define DRIVE

const int ANALOG_DEAD_ZONE = 20;

void setDriveByDriver();
void translate(float displacement, int timeout);

#endif