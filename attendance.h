#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <Arduino.h>
#include "employee.h"

enum AttendanceType
{
    CHECK_IN = 0,
    CHECK_OUT = 1
};

struct AttendanceRecord
{
    char employeeUUID[37];

    char employeeName[50];

    char date[11];

    char time[9];

    AttendanceType type;
};

class AttendanceManager
{
public:

    void begin();

    bool registerAttendance(
        Employee* employee,
        AttendanceType type = CHECK_IN);

    void printLastRecord();

private:

    AttendanceRecord lastRecord;

    bool hasRecord = false;
};

extern AttendanceManager attendance;

#endif