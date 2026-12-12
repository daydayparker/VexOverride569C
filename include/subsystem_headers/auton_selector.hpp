#ifndef AUTON_SELECTOR
#define AUTON_SELECTOR

#include <string>
#include "liblvgl/misc/lv_color.h"
#include "liblvgl/misc/lv_types.h"

const int AMOUNT_OF_AUTONS = 6;
const int CONTROLLER_PRINT_DELAY = 100;
const lv_color_t AUTON_NAME_COLOR = lv_color_hex(0xFF00FF);
const lv_color_t BUTTON_COLOR = lv_color_hex(0xFF0000);

extern lv_obj_t * incrementButton;
extern lv_obj_t * decrementButton;
extern lv_obj_t * incrementLabel;
extern lv_obj_t * decrementLabel;
extern lv_obj_t * autonNameLabel;

extern std::string autonNameForBrain;
extern std::string autonNameForController;

void changeAutonState(bool isIncrementing);
void createAutonSelection();
void getAutonNameForBrain();
void getAutonNameForController();
void setAutonNameOnBrain();
void setAutonNameOnController();
void runAuton();
static void btn_event_cb(lv_event_t * e);

#endif