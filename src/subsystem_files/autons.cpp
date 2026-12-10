#include "subsystem_headers/autons.hpp"
#include "lemlib/chassis/chassis.hpp"
#include "liblvgl/core/lv_obj_pos.h"
#include "liblvgl/display/lv_display.h"
#include "liblvgl/misc/lv_area.h"
#include "liblvgl/misc/lv_palette.h"
#include "liblvgl/misc/lv_types.h"
#include "liblvgl/widgets/label/lv_label.h"
#include "pros/rtos.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/globals.hpp"
#include "subsystem_headers/states.hpp"
#include "pros/apix.h"
#include "liblvgl/core/lv_obj_event.h"
#include "liblvgl/misc/lv_event.h"

void mLClose() {
 
}

void mLFar() {

}

void nonMLClose() {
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

void createAutonSelection(){
    /*
    //BRAIN SCREEN DIMENSIONS: 480 x 272
    //BRAIN SCREEN DIMENSIONS (USABLE): 480 x 240
    */ 
    
    lv_obj_t * incrementButton = lv_button_create(lv_screen_active());
    lv_obj_set_size(incrementButton, 100, 100);            // Width: 150px, Height: 50px
    lv_obj_align(incrementButton, LV_ALIGN_CENTER, 190 , -70);  // Shift 90px left of center
    lv_obj_add_event_cb(incrementButton, btn_event_cb, LV_EVENT_CLICKED, (void*)1);
    lv_obj_set_style_bg_color(incrementButton, lv_palette_main(LV_PALETTE_RED), 0);

    lv_obj_t * decrementButton = lv_button_create(lv_screen_active());
    lv_obj_set_size(decrementButton, 100, 100);               // Width: 150px, Height: 50px
    lv_obj_align(decrementButton, LV_ALIGN_CENTER, -190, -70);  // Shift 90px left of center
    lv_obj_add_event_cb(decrementButton, btn_event_cb, LV_EVENT_CLICKED, (void*)0);
    lv_obj_set_style_bg_color(decrementButton, lv_palette_main(LV_PALETTE_RED), 0);

    lv_obj_t * incrementLabel = lv_label_create(incrementButton);
    lv_label_set_text(incrementLabel, "->");
    lv_obj_center(incrementLabel);

    lv_obj_t * decrementLabel = lv_label_create(decrementButton);
    lv_label_set_text(decrementLabel, "<-");
    lv_obj_center(decrementLabel);

    lv_obj_t * autonNameLabel = lv_label_create(lv_screen_active());
    lv_label_set_text(autonNameLabel, "Close Match Loader Auton");
    lv_obj_set_size(autonNameLabel, 280, 100);
    lv_obj_align(autonNameLabel, LV_ALIGN_CENTER, 0, -70);
    lv_obj_set_style_bg_color(autonNameLabel, lv_palette_main(LV_PALETTE_YELLOW), 0);
}

static void btn_event_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    
    // Check if the button was pressed and released
    if (code == LV_EVENT_CLICKED) {
        //RETRIEVE ID
        int id = (int)(intptr_t)lv_event_get_user_data(e);
        bool isIncrementing = static_cast<bool>(id);

        //INCREMENT OR DECREMENT autonState
        if (isIncrementing) {
            if (autonState < AMOUNT_OF_AUTONS) {
                autonState++;
            }
            else {
                autonState = 1;
            }
        }
        else { 
            if (autonState > 1) {
                autonState--;
            }
            else {
                autonState = AMOUNT_OF_AUTONS;
            }
        }

        // CAST void* TO lv_obj_t* TO FIX ERROR
        lv_obj_t * btn = (lv_obj_t *)lv_event_get_target(e);

        //SET BUTTON COLOR TO GREEN WHEN CLICKED
    }
}