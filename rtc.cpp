#include "rtc.h"
#include "logger.h"

#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 ds3231;

RTCClock rtc;

bool RTCClock::begin()
{

    if (!ds3231.begin())
    {

        Serial.println("RTC NOT FOUND");

        return false;

    }

    logger.success("RTC", "DS3231 detected");

    return true;

}

void RTCClock::update()
{

    DateTime now = ds3231.now();

    char buffer[25];

    sprintf(buffer,
            "%02d/%02d/%04d %02d:%02d:%02d",
            now.day(),
            now.month(),
            now.year(),
            now.hour(),
            now.minute(),
            now.second());

    currentTime = buffer;

}

DateTime RTCClock::now()
{
    return ds3231.now();
}

String RTCClock::dateString()
{
    DateTime t = ds3231.now();

    char buffer[11];

    sprintf(buffer,
            "%04d-%02d-%02d",
            t.year(),
            t.month(),
            t.day());

    return String(buffer);
}

String RTCClock::hourString()
{
    DateTime t = ds3231.now();

    char buffer[6];

    sprintf(buffer,
            "%02d:%02d:%02d",
            t.hour(),
            t.minute());

    return String(buffer);
}

String RTCClock::timeString()
{
    return currentTime;
}