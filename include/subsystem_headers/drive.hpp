#ifndef DRIVE
#define DRIVE

#include "lemlib/chassis/chassis.hpp"

void setDriveByDriver();
void translate(float displacement, int timeout, lemlib::MoveToPointParams parameters, bool async);

#endif