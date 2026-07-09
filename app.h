#ifndef APP_H
#define APP_H

#include <Arduino.h>

class Application
{
public:

    void begin();

    void update();

private:

    void printStatus();

    unsigned long lastStatus = 0;
};

extern Application app;

#endif