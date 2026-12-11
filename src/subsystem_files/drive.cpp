#include "subsystem_headers/drive.hpp"
#include "lemlib/chassis/chassis.hpp"
#include "lemlib/pose.hpp"
#include "subsystem_headers/globals.hpp"
#include <cmath>
#include <math.h>

void setDriveByDriver() {
    int leftJoystickValue = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    int rightJoystickValue = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);

    if (abs(leftJoystickValue) < ANALOG_DEAD_ZONE) {
        leftJoystickValue = 0;
    }
    if (abs(rightJoystickValue) < ANALOG_DEAD_ZONE) {
        rightJoystickValue = 0;
    }

    chassis.tank(leftJoystickValue, rightJoystickValue);
}

void translate(float displacement, int timeout){
    lemlib::Pose pose = chassis.getPose();
    lemlib::MoveToPointParams parameters;

    if (displacement > 0) {
        parameters = {.forwards = true};
    }
    else {
        parameters = {.forwards = false};
    }

    float angleInRadians = pose.theta * M_PI / 180.0 + M_PI / 2.0;
    float targetX = pose.x + displacement * std::cos(angleInRadians);
    float targetY = pose.y + displacement * std::sin(angleInRadians);

    chassis.moveToPoint(targetX, targetY, timeout);
}