#ifndef CONFIG_H
#define CONFIG_H

/*****************************************************
 * HE Workforce Terminal
 * Global Configuration
 *****************************************************/

//----------------------------------------------------
// Firmware Information
//----------------------------------------------------

#define FW_NAME        "HE Workforce Terminal"
#define FW_VERSION     "0.1.0"
#define FW_BUILD       "Prototype"
#define BUILD_TYPE "Prototype"

//----------------------------------------------------
// Device Information
//----------------------------------------------------

#define DEVICE_NAME    "HE-Terminal-001"

//----------------------------------------------------
// Serial Port
//----------------------------------------------------

#define SERIAL_BAUD    115200

//----------------------------------------------------
// I2C Bus
//----------------------------------------------------

#define I2C_SDA        SDA
#define I2C_SCL        SCL

//----------------------------------------------------
// Update Rates (milliseconds)
//----------------------------------------------------

#define BATTERY_UPDATE_INTERVAL     1000
#define DISPLAY_UPDATE_INTERVAL     1000
#define RTC_UPDATE_INTERVAL         1000
#define WIFI_SYNC_INTERVAL         30000

//----------------------------------------------------
// Battery
//----------------------------------------------------

#define LOW_BATTERY_WARNING         20.0
#define CRITICAL_BATTERY            10.0

//----------------------------------------------------
// Fingerprint UART
//----------------------------------------------------

#define FP_SERIAL Serial1

#define FP_RX D8
#define FP_TX D9

#define FP_BAUD 57600

//----------------------------------------------------
// Display
//----------------------------------------------------

#define EPD_CS     D10
#define EPD_DC     D7
#define EPD_RST    D6
#define EPD_BUSY   D5

//----------------------------------------------------
// BLE
//----------------------------------------------------

#define BLE_DEVICE_NAME "HE-Terminal-001"

#define BLE_SERVICE_UUID       "9d35b960-c001-4a1f-a8f0-111111111111"

#define BLE_RX_UUID            "9d35b960-c001-4a1f-a8f0-222222222222"

#define BLE_TX_UUID            "9d35b960-c001-4a1f-a8f0-333333333333"

#endif