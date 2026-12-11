#ifndef TESTING
#define TESTING

#include <functional>
#include <string>

const int timeMultiplierBlank = 1;
const int timeMultiplierNotBlank = 9;

struct PrintConfiguration {
    int line;
    std::string format;
    std::function<int()> getValue;
};

void printValue(PrintConfiguration * configuration);

#endif