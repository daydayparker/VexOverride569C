#include "main.h"
#include "liblvgl/core/lv_obj_event.h"
#include "liblvgl/misc/lv_event.h"
#include "liblvgl/misc/lv_types.h"
#include "pros/apix.h"
#include "pros/rtos.hpp"
#include "subsystem_headers/autons.hpp"
#include "subsystem_headers/claw.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/drive.hpp"
#include "subsystem_headers/globals.hpp"
#include "subsystem_headers/lift.hpp"
#include "subsystem_headers/states.hpp"
#include "subsystem_headers/toggler.hpp"

//TO-DO LIST
/*
AUTON SELECTOR: STATE FOR WHEN IN AUTON SELECTION
FIGURE OUT WHAT EXTERN KEYWORD DOES
FIX MACROS SETUP WHERE THEY CAN BE CANCELLED
GIFS
IMAGES THROUGH AN SD CARD
MAKE SURE BUILDERS BUILD SIDE TOGGLER SYSTEM
NON-HARDCODED IMAGE FUNCTION
TESTING PRINT FUNCTION THAT CAN TAKE ANY INPUT
*/

int selected_auton = 0;

static void btn_event_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    
    // Check if the button was pressed and released
    if (code == LV_EVENT_CLICKED) {
        // Retrieve the custom ID or data passed to the button (optional)
        int id = (int)(intptr_t)lv_event_get_user_data(e);
        selected_auton = id;

        // Cast void* to lv_obj_t* to fix the red squiggle
        lv_obj_t * btn = (lv_obj_t *)lv_event_get_target(e);
        lv_obj_set_style_bg_color(btn, lv_palette_main(LV_PALETTE_GREEN), 0);
    }
}

void initialize() {
// 1. Create the button on the active screen
    lv_obj_t * btn1 = lv_button_create(lv_screen_active());
    lv_obj_set_size(btn1, 150, 50);               // Width: 150px, Height: 50px
    lv_obj_align(btn1, LV_ALIGN_CENTER, -90, 0);  // Shift 90px left of center

    // 2. Attach the click callback (passing '1' as custom user data)
    lv_obj_add_event_cb(btn1, btn_event_cb, LV_EVENT_CLICKED, (void*)1);

    // 3. Add a text label inside the button
    lv_obj_t * label1 = lv_label_create(btn1);
    lv_label_set_text(label1, "Red Left");
    lv_obj_center(label1);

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
	pros::Task autonSelectionTask(autonSelectionLoop);
}

void autonomous() {
	inAutonSelection = false;

	switch (autonState) {
		case 1:
			mLClose();
			break;
		case 2:
			mLFar();
			break;
		case 3:
			nonMLClose();
			break;
		case 4:
			nonMLFar();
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
	controller.print(0, 0, "By: %s", "daydayparker");

	allDriveMotorGroup.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
	
	pros::Task clawTask(clawLoop);
	pros::Task liftTask(liftLoop);
	pros::Task togglerTask(togglerLoop);

	while (true) {
		setDriveByDriver();
		pros::delay(LOOP_DURATION);
	}
}