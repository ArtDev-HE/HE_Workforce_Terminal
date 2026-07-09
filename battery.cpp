#include "battery.h"
#include "logger.h"

#include <Wire.h>
#include <Adafruit_MAX1704X.h>


Adafruit_MAX17048 maxlipo;

Battery battery;

bool Battery::begin()
{

    if (!maxlipo.begin())
    {
        return false;
    }

    delay(250);

    update();

    return true;
}

void Battery::update()
{

    battVoltage = maxlipo.cellVoltage();

    battPercent = maxlipo.cellPercent();
}

float Battery::voltage()
{
    return battVoltage;
}

float Battery::percentage()
{
    return battPercent;
}