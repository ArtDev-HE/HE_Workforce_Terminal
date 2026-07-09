#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>

class Logger
{
public:

    void begin();

    void info(const String& module, const String& message);

    void success(const String& module, const String& message);

    void warning(const String& module, const String& message);

    void error(const String& module, const String& message);

    void separator();

};

extern Logger logger;

#endif