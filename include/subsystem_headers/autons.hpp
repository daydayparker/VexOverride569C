#ifndef AUTONS
#define AUTONS

#include "liblvgl/misc/lv_color.h"
#include "liblvgl/misc/lv_types.h"

//CONSTANTS
const lv_color_t buttonColor = lv_color_hex(0xFF0000);
const lv_color_t autonDescriptionColor = lv_color_hex(0xFFFFFF);

//AUTON ROUTES
void mLClose();
void mLFar();
void nonMLClose();
void nonMLFar();
void skillsAuton();
void testAuton();

//AUTON SELECTION
void autonSelectionLoop(void*);
void createAutonSelection();
static void btn_event_cb(lv_event_t * e);

#endif