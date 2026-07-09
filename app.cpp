#include "app.h"

#include <Wire.h>

#include "battery.h"
#include "rtc.h"
#include "fingerprint.h"
#include "employee.h" 
#include "storage.h"
#include "attendance.h"
#include "display.h"
#include "logger.h"
#include "config.h"
#include "ble.h"

Application app;

void Application::begin()
{
    logger.begin();

    while (!Serial)
    {
        delay(10);
    }

    Wire.begin(I2C_SDA, I2C_SCL);

    logger.separator();

    logger.info("SYSTEM", FW_NAME);
    logger.info("Firmware", FW_VERSION);
    logger.info("Build", BUILD_TYPE);
    logger.info("Device", DEVICE_NAME);

    logger.separator();

    battery.begin();
    battery.update();
    rtc.begin();
    rtc.update();
    fingerprint.begin();
    employeeManager.begin();
    storage.begin();
    attendance.begin();
    display.begin();
    ble.begin();
}

void Application::update()
{
    battery.update();

    if(battery.percentage() < 10)
    {
        display.showBatteryLow();
    }

    rtc.update();

    display.update();

    if (Serial.available())
    {
        char cmd = toupper(Serial.read());

        switch(cmd)
        {
            case 'E':

                display.notifyActivity();

                if(fingerprint.enroll(1))
                {
                    delay(3000);
                }
                else
                {
                    display.showError("Enrollment Failed");
                
                    delay(3000);
                }


                display.showIdle();

                break;

            case 'S':
            {
                int templateId = fingerprint.scan();

                display.notifyActivity();

                if (templateId >= 0)
                    {
                        Employee* employee = employeeManager.findByTemplate(templateId);

                        if (employee != nullptr)
                        {
                            logger.success("Employee", employee->fullName);

                            attendance.registerAttendance(employee);

                            display.showAttendance(employee);

                            delay(3000);

                            display.showIdle();
                        }
                        else
                        {
                            logger.error("Employee","Template not assigned");

                            display.showUnknownFingerprint();

                            delay(3000);

                            display.showIdle();
                        }
                    }
                    else
                    {
                        display.showUnknownFingerprint();

                        delay(3000);

                        display.showIdle();
                    }

                break;
            }

            case 'C':

                Serial.print("Templates : ");
                Serial.println(fingerprint.countTemplates());

                break;
            case 'P':
                employeeManager.printEmployees();

                break;
            case 'Q':
                storage.printAttendance();
                break;

        }
    }

    if(millis() - lastStatus > 5000)
    {
        lastStatus = millis();

        printStatus();
    }
}

void Application::printStatus()
{
    Serial.println();

    Serial.println("------------------------------------");

    Serial.print("Battery Voltage : ");
    Serial.print(battery.voltage(),3);
    Serial.println(" V");

    Serial.print("Battery Level   : ");
    Serial.print(battery.percentage(),1);
    Serial.println(" %");

    Serial.print("Current Time    : ");
    Serial.println(rtc.timeString());
}