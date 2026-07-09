#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>

#define MAX_ATTENDANCE_RECORDS 1000

struct AttendanceEvent
{
    uint32_t localId;

    char employeeUUID[37];

    uint32_t timestamp;

    uint8_t eventType;

    bool synchronized;
};

class Storage
{
public:

    bool begin();

    bool saveAttendance(const AttendanceEvent& event);

    uint16_t attendanceCount();

    AttendanceEvent* getAttendance(uint16_t index);

    void printAttendance();

private:

    AttendanceEvent attendance[MAX_ATTENDANCE_RECORDS];

    uint16_t attendanceIndex = 0;
};

extern Storage storage;

#endif