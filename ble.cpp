#include "ble.h"

#include "config.h"
#include "logger.h"

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

BLEManager ble;

BLEServer* server = nullptr;

BLECharacteristic* txCharacteristic = nullptr;

BLECharacteristic* rxCharacteristic = nullptr;

bool BLEManager::begin()
{
    BLEDevice::init(BLE_DEVICE_NAME);

    logger.success("BLE","Initialized");

    return true;
}