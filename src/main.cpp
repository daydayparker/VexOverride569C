#include "main.h"
#include "pros/motors.h"
#include "pros/rtos.hpp"
#include "subsystem_headers/auton_selector.hpp"
#include "subsystem_headers/autons.hpp"
#include "subsystem_headers/claw.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/drive.hpp"
#include "subsystem_headers/globals.hpp"
//#include "subsystem_headers/image.hpp"
#include "subsystem_headers/lift.hpp"
#include "subsystem_headers/states.hpp"
#include "subsystem_headers/testing.hpp"
#include "subsystem_headers/toggler.hpp"

//TO-DO LIST
/*
ASK HENRY WHAT DEADZONE HE WANTS
FIX MACROS SETUP WHERE THEY CAN BE CANCELLED
GIFS
IMAGES THROUGH AN SD CARD
NON-HARDCODED IMAGE FUNCTION
TESTING PRINT FUNCTION THAT CAN TAKE ANY INPUT
*/

void initialize() {
	createAutonSelection();
	
	allDriveMotorGroup.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
	clawMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	liftMotorGroup.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
	togglerMotorGroup.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

	clawMotor.tare_position();
	liftMotorGroup.tare_position_all();
	togglerMotorGroup.tare_position();
	chassis.calibrate();
}

void disabled() {
	
}

void competition_initialize() {

}

void autonomous() {
	switch (autonState) {
		case 1:
			closeML();
			break;
		case 2:
			closeNotML();
			break;
		case 3:
			farML();
			break;
		case 4:
			farNotML();
			break;
		case 5:
			skillsAuton();
			break;
		case 6:
			testAuton();
			break;
		default:
			testAuton();
			break;
	}
}

void opcontrol() {
	//controller.print(0, 0, "By: %s", "daydayparker");

	PrintConfig hrsConfig = {0, "HRS: %d", []() { return horizontalRotationSensor.get_position(); }};
	PrintConfig vrsConfig = {1, "VRS: %d", []() { return verticalRotationSensor.get_position(); }};

    pros::Task printHrsTask(printValue, &hrsConfig);

	//display_img_from_c_array();

	allDriveMotorGroup.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
	
	pros::Task clawTask(clawLoop);
	pros::Task liftTask(liftLoop);
	pros::Task togglerTask(togglerLoop);

	while (true) {
		setDriveByDriver();
		pros::delay(LOOP_DURATION);
	}
}