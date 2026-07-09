#include "display.h"

#include "config.h"
#include "rtc.h"
#include "battery.h"

#include <SPI.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include <Fonts/FreeMono9pt7b.h>

GxEPD2_BW<GxEPD2_266_BN, GxEPD2_266_BN::HEIGHT> epd(
    GxEPD2_266_BN(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

DisplayManager display;

bool DisplayManager::begin()
{
    Serial.println("Initializing Display...");

    SPI.begin(SCK, MISO, MOSI, EPD_CS);

    epd.init(115200);

    epd.setRotation(1);

    showBoot();

    delay(3000);

    battery.update();
    rtc.update();

    showIdle();

    lastActivity = millis();

    return true;
}

void DisplayManager::update()
{
    if(!standby &&
        millis() - lastActivity > 60000)
        {
            standby = true;

            showStandby();
        }
}

void DisplayManager::clear()
{
    epd.fillScreen(GxEPD_WHITE);
}

void DisplayManager::header()
{
    epd.setFont(&FreeMono9pt7b);

    epd.setTextColor(GxEPD_BLACK);

    epd.setCursor(5,15);

    epd.println("HE Workforce Terminal");

    epd.drawLine(0,20,296,20,GxEPD_BLACK);
}

void DisplayManager::footer()
{
    battery.update();
    
    epd.drawLine(0,135,296,135,GxEPD_BLACK);

    epd.setFont(&FreeMono9pt7b);

    epd.setCursor(5,148);

    Serial.print("Footer battery = ");
    Serial.println(battery.percentage());

    epd.print("BAT ");

    epd.print((int)battery.percentage());

    epd.print("%");
}

void DisplayManager::showBoot()
{
    epd.setFullWindow();

    epd.firstPage();

    do
    {
        clear();

        header();

        epd.setFont(&FreeMonoBold12pt7b);

        epd.setCursor(30,60);

        epd.println("HE");

        epd.setCursor(30,90);

        epd.println("Engineering");

        epd.setFont(&FreeMono9pt7b);

        epd.setCursor(30,120);

        epd.println("Initializing...");

        footer();

    }
    while(epd.nextPage());

}

void DisplayManager::showIdle()
{
    epd.setFullWindow();

    epd.firstPage();

    do
    {
        clear();

        header();

        epd.setFont(&FreeMonoBold12pt7b);

        epd.setCursor(20,45);

        epd.println("Place");

        epd.setCursor(20,75);

        epd.println("your finger");

        epd.setFont(&FreeMono9pt7b);

        epd.setCursor(20,103);
        epd.println(rtc.dateString());

        epd.setCursor(20,127);
        epd.println(rtc.hourString());

        footer();

    }
    while(epd.nextPage());
}

void DisplayManager::showAttendance(Employee* employee)
{
    epd.setFullWindow();

    epd.firstPage();

    do
    {
        clear();

        header();

        epd.setFont(&FreeMonoBold12pt7b);

        epd.setCursor(20,50);

        epd.println("SUCCESS");

        epd.setFont(&FreeMono9pt7b);

        epd.setCursor(20,80);

        epd.println(employee->fullName);

        epd.setCursor(20,110);

        epd.println("Attendance Registered");

        footer();

    }
    while(epd.nextPage());
}

void DisplayManager::showError(const char* message)
{
    showMessage("ERROR", message);
}

void DisplayManager::showMessage(const char* title,
                                 const char* message)
{
    epd.setFullWindow();

    epd.firstPage();

    do
    {
        clear();

        header();

        epd.setFont(&FreeMonoBold12pt7b);

        epd.setCursor(20,50);

        epd.println(title);

        epd.setFont(&FreeMono9pt7b);

        epd.setCursor(20,90);

        epd.println(message);

        footer();

    }
    while(epd.nextPage());
}

void DisplayManager::showSyncing()
{
    showMessage("SYNC","Synchronizing...");
}

void DisplayManager::showBatteryLow()
{
    showMessage("BATTERY","Low Battery");
}

void DisplayManager::test()
{
    showBoot();
}

void DisplayManager::notifyActivity()
{
    lastActivity = millis();

    if (standby)
    {
        standby = false;

        showIdle();
    }
}

void DisplayManager::showStandby()
{
    epd.setFullWindow();

    epd.firstPage();

    do
    {
        clear();

        header();

        epd.setFont(&FreeMonoBold12pt7b);

        epd.setCursor(20,60);
        epd.println("STANDBY");

        epd.setFont(&FreeMono9pt7b);

        epd.setCursor(20,95);
        epd.println("Touch fingerprint");

        epd.setCursor(20,115);
        epd.println("to wake");

    }
    while(epd.nextPage());
}

void DisplayManager::showUnknownFingerprint()
{
    showError("Unknown Fingerprint");
}

void DisplayManager::showEnroll()
{
    showMessage(
        "ENROLL",
        "Place finger");
}

void DisplayManager::showEnrollSuccess(uint16_t templateId)
{
    char buffer[32];

    sprintf(buffer,
            "Template %d Saved",
            templateId);

    showMessage(
        "SUCCESS",
        buffer);
}

void DisplayManager::showBLE()
{
    showMessage(
        "BLE MODE",
        "Waiting phone...");
}
