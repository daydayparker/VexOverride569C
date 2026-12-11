#include "pros/rtos.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/globals.hpp"
#include "subsystem_headers/testing.hpp"

void printValue(PrintConfiguration * configuration) {
    while (true) {
        controller.print(configuration->line, 0, configuration->format.c_str(), configuration->getValue());
        pros::delay(timeMultiplierNotBlank * LOOP_DURATION);
        
        controller.print(configuration->line, 0, CLEAR_CONTROLLER_SCREEN_STRING); 
        pros::delay(timeMultiplierBlank * LOOP_DURATION);
    }
}
