#include "pros/misc.h"
#include "pros/rtos.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/globals.hpp"
#include "subsystem_headers/states.hpp"
#include <string>
#include "subsystem_headers/voltage_controller.hpp"

float getVoltageMultiplier(){
    if (isSlowVoltageModeOn) {
        return slowVoltageMultiplier;
    }
    return 1.0;
}

void voltageControllerLoop(void*) {
    while (true) {
        if (!macroRunning) {
            if (controller.get_digital_new_release(pros::E_CONTROLLER_DIGITAL_UP)) {
                isSlowVoltageModeOn = !isSlowVoltageModeOn;

                std::string word;

                if (isSlowVoltageModeOn) {
                    word = "On";
                }
                else {
                    word = "Off";
                }

                controller.print(0, 0, CLEAR_CONTROLLER_SCREEN_STRING);
                pros::delay(50);
                controller.print(0, 0, "Slow Mode: %s", word);
            }
        }

        pros::delay(LOOP_DURATION);
    } 
}