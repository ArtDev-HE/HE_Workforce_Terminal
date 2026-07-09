#ifndef FINGERPRINT_H
#define FINGERPRINT_H

#include <Arduino.h>

class Fingerprint
{
public:
    bool begin();
    void update();
    bool connected();
    int scan();
    bool enroll(uint16_t id);
    bool deleteFingerprint(uint16_t id);
    bool deleteAll();
    uint16_t countTemplates();

private:
    bool sensorFound = false;
    bool enrolling = false;
};

extern Fingerprint fingerprint;

#endif