#include "subsystem_headers/autons.hpp"
#include "pros/misc.h"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/globals.hpp"
#include "subsystem_headers/states.hpp"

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

void autonSelectionLoop(void*) {
    while (true) {
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
            if (autonState >= AMOUNT_OF_AUTONS) {
                autonState = 1;
            }
            else {
                autonState++;
            }
        }

        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            if (autonState <= 1) {
                autonState = 6;
            }
            else {
                autonState--;
            }
        }

        switch (autonState) {
            case 1:
	            controller.print(0, 0, "%i: MLClose", autonState);
                break;
            case 2:
	            controller.print(0, 0, "%i: MLFar", autonState);
                break;
            case 3:
	            controller.print(0, 0, "%i: NonMLClose", autonState);
                break;
            case 4:
	            controller.print(0, 0, "%i: NonMLFar", autonState);
                break;
            case 5:
	            controller.print(0, 0, "%i: SkillsAuton", autonState);
                break;
            case 6:
	            controller.print(0, 0, "%i: TestAuton", autonState);
                break;
            default:
	            controller.print(0, 0, "%i: TestAuton", autonState);
                break;
        }

        if (!inAutonSelection) {
            break;
        }

        pros::delay(LOOP_DURATION);
    }
}