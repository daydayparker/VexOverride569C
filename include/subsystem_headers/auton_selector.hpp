#ifndef AUTON_SELECTOR
#define AUTON_SELECTOR

#include <string>
#include "liblvgl/misc/lv_types.h"

extern lv_obj_t * incrementButton;
extern lv_obj_t * decrementButton;
extern lv_obj_t * incrementLabel;
extern lv_obj_t * decrementLabel;
extern lv_obj_t * autonNameLabel;

void changeAutonState(bool isIncrementing);
void createAutonSelection();
std::string getAutonNameForBrain();
std::string getAutonNameForController();
void setAutonNameOnController();
void runAuton();
static void btn_event_cb(lv_event_t * e);

#endif