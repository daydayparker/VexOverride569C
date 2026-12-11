#include "subsystem_headers/autons.hpp"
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
    chassis.moveToPoint(0, -6.5, 250, {.forwards = false}, false);

    //ROTATE TO ALIGN WITH GOAL WHILE RAISING LIFT
    chassis.swingToHeading(90, lemlib::DriveSide::LEFT, 1000);
    liftMotorGroup.move_absolute(180, 0.5* MAX_VOLTAGE);

    //ALIGN WITH GOAL
    chassis.moveToPoint(8, 8, 1000, {}, true); //(8, 12)

    //SCORE
    clawMotor.move(-MAX_VOLTAGE);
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

    //MOVE FORWARDS
    translate(12, 1000);
}