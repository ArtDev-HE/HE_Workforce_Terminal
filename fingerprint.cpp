#include "fingerprint.h"
#include "display.h"
#include "config.h"
#include "logger.h"
#include <HardwareSerial.h>
#include <Adafruit_Fingerprint.h>

HardwareSerial FingerSerial(1);
Adafruit_Fingerprint finger(&FingerSerial);
Fingerprint fingerprint;
bool Fingerprint::begin()
{
    FingerSerial.begin(FP_BAUD, SERIAL_8N1, FP_RX, FP_TX);
    finger.begin(FP_BAUD);
    delay(200);
    if (finger.verifyPassword())
    {
        logger.success("Fingerprint", "AS608 detected");
        sensorFound = true;
        finger.getParameters();
        Serial.println("--------------------------------");
        Serial.print("Status Register : 0x");
        Serial.println(finger.status_reg, HEX);
        Serial.print("System ID       : 0x");
        Serial.println(finger.system_id, HEX);
        Serial.print("Capacity        : ");
        Serial.println(finger.capacity);
        Serial.print("Security Level  : ");
        Serial.println(finger.security_level);
        Serial.print("Device Address  : 0x");
        Serial.println(finger.device_addr, HEX);
        Serial.print("Packet Length   : ");
        Serial.println(finger.packet_len);
        Serial.print("Baud Rate       : ");
        Serial.println(finger.baud_rate);
        Serial.println("--------------------------------");
    }
    else
    {
        logger.error("Fingerprint", "AS608 not detected");
        sensorFound = false;
    }

    return sensorFound;
}

void Fingerprint::update()
{
    
}

bool Fingerprint::connected()
{
    return sensorFound;
}

int Fingerprint::scan()
{
    if (!sensorFound)
        return -1;

    logger.info("Scan", "Place finger");

    uint8_t result;

    while (true)
    {
        result = finger.getImage();

        if (result == FINGERPRINT_OK)
            break;

        if (result != FINGERPRINT_NOFINGER)
        {
            logger.error("Scan", "Image capture failed");
            return -1;
        }

        delay(50);
    }

    logger.success("Scan", "Image captured");

    result = finger.image2Tz();

    if (result != FINGERPRINT_OK)
    {
        logger.error("Scan", "Image conversion failed");
        return -1;
    }

    result = finger.fingerFastSearch();

    if (result != FINGERPRINT_OK)
    {
        logger.info("Fingerprint", "Unknown fingerprint");
        return -1;
    }

    logger.success("Fingerprint", "Match found");

    Serial.print("Template ID : ");
    Serial.println(finger.fingerID);

    Serial.print("Confidence  : ");
    Serial.println(finger.confidence);

    return finger.fingerID;
}

bool Fingerprint::enroll(uint16_t id)
{
    enrolling = true;
    
    logger.info("Enroll", "Starting enrollment");

    display.showMessage(
        "ENROLL",
        "Place finger");

    int p = -1;

    logger.info("Enroll", "Place finger");

    while ((p = finger.getImage()) != FINGERPRINT_OK)
    {
        if (p != FINGERPRINT_NOFINGER)
        {
            enrolling = false;
            return false;
        }

        delay(50);
    }

    logger.success("Enroll", "Image captured");

    if (finger.image2Tz(1) != FINGERPRINT_OK)
        {
            enrolling = false;
            return false;
        }

    logger.info("Enroll", "Remove finger");

    display.showMessage(
    "ENROLL",
    "Remove finger");

    while (finger.getImage() != FINGERPRINT_NOFINGER)
    {
        delay(50);
    }

    delay(1000);

    logger.info("Enroll", "Place same finger again");

    display.showMessage(
    "ENROLL",
    "Place same finger");

    while (true)
    {
        p = finger.getImage();

        Serial.print("getImage = ");
        Serial.println(p);

        if (p == FINGERPRINT_OK)
            break;

        if (p != FINGERPRINT_NOFINGER)
        {
            enrolling = false;
            return false;
        }

        delay(100);
    }

    logger.success("Enroll", "Second image captured");

    display.showMessage(
    "ENROLL",
    "Creating model");

    if (finger.image2Tz(2) != FINGERPRINT_OK)
        {
            enrolling = false;
            return false;
        }

    if (finger.createModel() != FINGERPRINT_OK)
    {
        logger.error("Enroll", "Fingerprints do not match");
        enrolling = false;
        return false;
    }

    if (finger.storeModel(id) != FINGERPRINT_OK)
    {
        logger.error("Enroll", "Store failed");
        enrolling = false;
        return false;
    }

    logger.success("Enroll", "Enrollment completed");

    display.showEnrollSuccess(id);

    enrolling = false;
    return true;
}

bool Fingerprint::deleteFingerprint(uint16_t id)
{
    return false;
}

bool Fingerprint::deleteAll()
{
    return false;
}

uint16_t Fingerprint::countTemplates()
{
    finger.getTemplateCount();
    return finger.templateCount;
}