#include <functional>
#include <string>
#include "pros/rtos.hpp"
#include "subsystem_headers/constants.hpp"
#include "subsystem_headers/globals.hpp"
#include "subsystem_headers/testing.hpp"

struct PrintConfiguration {
    int line;
    std::string format;
    std::function<int()> getValue; // Fetches the live value every loop
};

void printValue(void* param) {
    // Cast the void* back to your struct
    PrintConfiguration* configuration = static_cast<PrintConfiguration*>(param);

    while (true) {
        controller.print(configuration->line, 0, configuration->format.c_str(), configuration->getValue());
        pros::delay(timeMultiplierNotBlank * LOOP_DURATION);
        
        controller.print(configuration->line, 0, "                    "); 
        pros::delay(timeMultiplierBlank * LOOP_DURATION);
    }
}
