#ifndef BATTERY_H
#define BATTERY_H

#include <Arduino.h>

class Battery
{
public:

    bool begin();

    void update();

    float voltage();

    float percentage();

private:

    float battVoltage = 0.0;

    float battPercent = 0.0;
};

extern Battery battery;

#endif