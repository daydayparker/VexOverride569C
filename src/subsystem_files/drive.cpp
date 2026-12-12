#include "subsystem_headers/drive.hpp"
#include "subsystem_headers/globals.hpp"
#include "lemlib/pose.hpp"
#include <cmath>
#include <math.h>

void setDriveByDriver() {
    int leftJoystickValue = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    int rightJoystickValue = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);

    chassis.tank(leftJoystickValue, rightJoystickValue);
}

void translate(float displacement, int timeout, lemlib::MoveToPointParams parameters, bool async){
    lemlib::Pose pose = chassis.getPose();

    parameters.forwards = (displacement > 0);

    float angleInRadians = -1.0 * pose.theta * (M_PI / 180.0) + (M_PI / 2.0);
    float targetX = pose.x + displacement * std::cos(angleInRadians);
    float targetY = pose.y + displacement * std::sin(angleInRadians);

    //controller.print(0, 0, "(%f, %f); (%f, %f)", pose.x, pose.y, targetX, targetY);

    chassis.moveToPoint(targetX, targetY, timeout, parameters);
}