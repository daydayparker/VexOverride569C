#include "main.h"
#include "subsystem_headers/autons.hpp"
#include "subsystem_headers/claw.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/drive.hpp"
#include "subsystem_headers/globals.hpp"
#include "subsystem_headers/image.hpp"
#include "subsystem_headers/lift.hpp"
#include "subsystem_headers/toggler.hpp"

//TO-DO LIST
/*
AUTON SELECTOR
FIGURE OUT WHAT EXTERN KEYWORD DOES
FIX MACROS SETUP WHERE THEY CAN BE CANCELLED
GIFS
NON-HARDCODED IMAGE FUNCTION
IMAGES THROUGH AN SD CARD
*/

void initialize() {
	display_img_from_c_array();
	
	controller.print(0, 0, "By: %s", "daydayparker");

	allDriveMotorGroup.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
	clawMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	liftMotorGroup.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
	togglerMotor.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

	clawMotor.tare_position();
	liftMotorGroup.tare_position_all();
	togglerMotor.tare_position();
	chassis.calibrate();
}

void disabled() {
	
}

void competition_initialize() {
	
}

void autonomous() {
	testAuton();
}

void opcontrol() {
	allDriveMotorGroup.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
	
	pros::Task clawTask(clawLoop);
	pros::Task liftTask(liftLoop);
	pros::Task togglerTask(togglerLoop);

	while (true) {
		setDriveByDriver();
		pros::delay(LOOP_DURATION);
	}
}