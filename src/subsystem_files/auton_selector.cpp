#include "subsystem_headers/auton_selector.hpp"
#include "subsystem_headers/autons.hpp"
#include "pros/rtos.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/globals.hpp"
#include "subsystem_headers/states.hpp"
#include "liblvgl/core/lv_obj_event.h"
#include "liblvgl/core/lv_obj_pos.h"
#include "liblvgl/display/lv_display.h"
#include "liblvgl/font/lv_symbol_def.h"
#include "liblvgl/misc/lv_area.h"
#include "liblvgl/misc/lv_types.h"
#include "liblvgl/misc/lv_event.h"
#include "liblvgl/widgets/button/lv_button.h"
#include "liblvgl/widgets/label/lv_label.h"

lv_obj_t * incrementButton = lv_button_create(lv_screen_active());
lv_obj_t * decrementButton = lv_button_create(lv_screen_active());
lv_obj_t * incrementLabel = lv_label_create(incrementButton);
lv_obj_t * decrementLabel = lv_label_create(decrementButton);
lv_obj_t * autonNameLabel = lv_label_create(lv_screen_active());

std::string autonNameForBrain = "Test Auton";
std::string autonNameForController = "TestAuton";

void changeAutonState(bool isIncrementing){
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
}

void createAutonSelection(){
    lv_obj_set_size(incrementButton, 100, 240);
    lv_obj_align(incrementButton, LV_ALIGN_CENTER, 190 , 0);
    lv_obj_add_event_cb(incrementButton, btn_event_cb, LV_EVENT_CLICKED, (void*)1);
    lv_obj_set_style_bg_color(incrementButton, BUTTON_COLOR, 0);

    lv_obj_set_size(decrementButton, 100, 240);
    lv_obj_align(decrementButton, LV_ALIGN_CENTER, -190, 0);
    lv_obj_add_event_cb(decrementButton, btn_event_cb, LV_EVENT_CLICKED, (void*)0);
    lv_obj_set_style_bg_color(decrementButton, BUTTON_COLOR, 0);

    lv_label_set_text(incrementLabel, LV_SYMBOL_RIGHT);
    //lv_obj_set_style_text_font(incrementLabel, &lv_font_montserrat_28, 0);
    lv_obj_center(incrementLabel);

    lv_label_set_text(decrementLabel, LV_SYMBOL_LEFT);
    lv_obj_center(decrementLabel);

    getAutonNameForBrain();
    lv_label_set_text(autonNameLabel, autonNameForBrain.c_str());
    lv_obj_set_size(autonNameLabel, 280, 100);
    lv_obj_align(autonNameLabel, LV_ALIGN_CENTER, 0, -70);
    lv_obj_set_style_bg_color(autonNameLabel, BUTTON_COLOR, 0);
}

void getAutonNameForBrain(){
    switch (autonState) {
            case 1:
                autonNameForBrain = "Close Match Loader Auton";
                break;
            case 2:
                autonNameForBrain = "Close Not Match Loader Auton";
                break;
            case 3:
                autonNameForBrain = "Far Match Loader Auton";
                break;
            case 4:
                autonNameForBrain = "Far Not Match Loader Auton";
                break;
            case 5:
                autonNameForBrain = "Skills Auton";
                break;
            case 6:
                autonNameForBrain = "Test Auton";
                break;
            default:
                autonNameForBrain = "Test Auton";
                break;
    }
}

void getAutonNameForController(){
    switch (autonState) {
            case 1:
                autonNameForController = "CloseML";
                break;
            case 2:
                autonNameForController = "CloseNotML";
                break;
            case 3:
                autonNameForController = "FarML";
                break;
            case 4:
                autonNameForController = "FarNotML";
                break;
            case 5:
                autonNameForController = "SkillsAuton";
                break;
            case 6:
                autonNameForController = "TestAuton";
                break;
            default:
                autonNameForController = "TestAuton";
                break;
    }
}

void setAutonNameForBrain(){
    getAutonNameForBrain();
    lv_label_set_text(autonNameLabel, autonNameForBrain.c_str());
}

void setAutonNameOnController(){
    controller.print(0, 0, CLEAR_CONTROLLER_SCREEN_STRING);
    pros::delay(CONTROLLER_PRINT_DELAY);

    getAutonNameForController();
    controller.print(0, 0, "%i: %s", autonState, autonNameForController);
}

void runAuton(){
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

static void btn_event_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    
    if (code == LV_EVENT_CLICKED) {
        int id = (int)(intptr_t)lv_event_get_user_data(e);
        bool isIncrementing = static_cast<bool>(id);
         
        changeAutonState(isIncrementing);
        setAutonNameForBrain();
        setAutonNameOnController();

        // CAST void* TO lv_obj_t* TO FIX ERROR
        lv_obj_t * btn = (lv_obj_t *)lv_event_get_target(e);
    }
}