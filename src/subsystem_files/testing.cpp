#include "pros/rtos.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/globals.hpp"
#include "subsystem_headers/testing.hpp"

void printValue(void * configuration) {
    PrintConfiguration * convertedConfiguration = static_cast<PrintConfiguration*>(configuration);

    while (true) {
        controller.print(convertedConfiguration->line, 0, convertedConfiguration->format.c_str(), convertedConfiguration->getValue());
        pros::delay(90);
        
        controller.print(convertedConfiguration->line, 0, CLEAR_CONTROLLER_SCREEN_STRING); 
        pros::delay(10);
    }
}
