#ifndef DRIVE
#define DRIVE

#include "lemlib/chassis/chassis.hpp"

const int ANALOG_DEAD_ZONE = 20;

void setDriveByDriver();
void translate(float displacement, int timeout, lemlib::MoveToPointParams parameters, bool async);

#endif