#ifndef AUTONS
#define AUTONS

#include "liblvgl/misc/lv_types.h"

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