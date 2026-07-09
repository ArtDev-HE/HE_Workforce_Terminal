#ifndef DISPLAY_H
#define DISPLAY_H

#include "employee.h"

class DisplayManager
{
public:

    bool begin();

    void update();

    void notifyActivity();

    // Main Screens
    void showBoot();

    void showIdle();

    void showStandby();

    // Attendance
    void showAttendance(Employee* employee);

    void showUnknownFingerprint();

    // Enrollment
    void showEnroll();

    void showEnrollSuccess(uint16_t templateId);

    // Communication
    void showBLE();

    void showSyncing();

    // Generic
    void showMessage(const char* title,
                     const char* message);

    void showError(const char* message);

    void showBatteryLow();

    void test();

private:

    void clear();

    void header();

    void footer();

    unsigned long lastActivity = 0;

    bool standby = false;

    uint8_t lastMinute = 255;
};

extern DisplayManager display;

#endif