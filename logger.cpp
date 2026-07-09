#include "logger.h"

Logger logger;

void Logger::begin()
{
    Serial.begin(115200);

    while (!Serial)
    {
        delay(10);
    }
}

void Logger::separator()
{
    Serial.println("----------------------------------------");
}

void Logger::info(const String& module, const String& message)
{
    Serial.print("[INFO] ");

    Serial.print(module);

    Serial.print(" : ");

    Serial.println(message);
}

void Logger::success(const String& module, const String& message)
{
    Serial.print("[ OK ] ");

    Serial.print(module);

    Serial.print(" : ");

    Serial.println(message);
}

void Logger::warning(const String& module, const String& message)
{
    Serial.print("[WARN] ");

    Serial.print(module);

    Serial.print(" : ");

    Serial.println(message);
}

void Logger::error(const String& module, const String& message)
{
    Serial.print("[ERR ] ");

    Serial.print(module);

    Serial.print(" : ");

    Serial.println(message);
}