#ifndef TESTING
#define TESTING

#include <functional>
#include <string>

struct PrintConfiguration {
    int line;
    std::string format;
    std::function<int()> getValue;
};

void printValue(void * configuration);

#endif