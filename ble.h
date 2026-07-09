#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include <Arduino.h>

class BLEManager
{
public:

    bool begin();

    void update();

    void notify(String message);

private:

    bool connected = false;
};

extern BLEManager ble;

#endif