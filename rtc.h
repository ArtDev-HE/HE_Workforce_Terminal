#ifndef RTC_H
#define RTC_H

#include <Arduino.h>
#include <RTClib.h>

class RTCClock
{
public:

    bool begin();

    void update();

    String timeString();

    DateTime now();

    String dateString();

    String hourString();

private:

    String currentTime;
};

extern RTCClock rtc;

#endif