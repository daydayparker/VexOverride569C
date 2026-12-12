#include "subsystem_headers/autons.hpp"
#include "lemlib/pose.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/drive.hpp"
#include "subsystem_headers/globals.hpp"
#include "lemlib/chassis/chassis.hpp"
#include "pros/rtos.hpp"

void closeML() {

}

void closeNotML() {
    //SET ORIGIN OF CHASSIS
    chassis.setPose(0, 0, 0);

    //SPIN SIDE TOGGLERS TO CHANGE ROLLER TO ALLIANCE COLOR
    togglerMotorGroup.move(MAX_VOLTAGE);
    pros::delay(600);
    togglerMotorGroup.move(0);

    //MOVE AWAY FROM TOGGLER
    chassis.moveToPoint(0, -9.5, 250, {.forwards = false}, false);

    //ROTATE TO ALIGN WITH GOAL WHILE RAISING LIFT
    liftMotorGroup.move_absolute(180, 0.5 * MAX_VOLTAGE);
    chassis.swingToHeading(90, lemlib::DriveSide::LEFT, 1000, {.maxSpeed = 0.55 * MAX_VOLTAGE}, false);

    //MOVE TO GOAL
    translate(17.5, 1000, {.maxSpeed = 0.33 * MAX_VOLTAGE}, false); // 18 
    chassis.waitUntilDone();

    //SCORE ON GOAL
    liftMotorGroup.move_absolute(0, 0.5 * MAX_VOLTAGE);
    pros::delay(500);
    clawMotor.move(MAX_VOLTAGE);
    pros::delay(250);

    //BACK AWAY FROM GOAL
    translate(-3, 1000, {}, false);

    //ALIGN TO GRAB SECOND PIN
    chassis.swingToHeading(39, lemlib::DriveSide::RIGHT, 1000, {}, false);
    clawMotor.move(-MAX_VOLTAGE);
    translate(22, 1000, {.maxSpeed = 0.5 * MAX_VOLTAGE}, false);
}


void farML() {

}

void farNotML() {

}

void skillsAuton() {
    
}

void testAuton() {
    //SET ORIGIN OF CHASSIS
    chassis.setPose(0, 0, 0);

    //ROTATION TESTING FOR ANGULAR PID
    chassis.turnToHeading(-90, 1000, {}, false);
}