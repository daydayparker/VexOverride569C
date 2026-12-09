#include "subsystem_headers/autons.hpp"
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
}

static void btn_event_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    
    // Check if the button was pressed and released
    if (code == LV_EVENT_CLICKED) {
        // Retrieve the custom ID or data passed to the button (optional)
        int id = (int)(intptr_t)lv_event_get_user_data(e);
        autonState= id;

        // Cast void* to lv_obj_t* to fix the red squiggle
        lv_obj_t * btn = (lv_obj_t *)lv_event_get_target(e);
        lv_obj_set_style_bg_color(btn, lv_palette_main(LV_PALETTE_GREEN), 0);
    }
}