#include "subsystem_headers/autons.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/globals.hpp"

void mLClose() {
 
}

void mLFar() {

}

void nonMLClose() {

}

void nonMLFar() {
    //SET ORIGIN OF CHASSIS
    chassis.setPose(0, 0, 0);

    //CHANGE ROLLER COLOR
    chassis.moveToPoint(0, -6, 750, {.forwards = false}, false);
    allDriveMotorGroup.move(0.7 * MAX_VOLTAGE);
    pros::delay(250);
    chassis.moveToPoint(0, -6, 750, {.forwards = false}, false);
    allDriveMotorGroup.move(0.7 * MAX_VOLTAGE);

    //MOVE TO ALLIANCE GOAL
    chassis.moveToPoint(20, -12, 1000, {.forwards = false}, false);
}

void skillsAuton() {
    
}

void testAuton() {

}