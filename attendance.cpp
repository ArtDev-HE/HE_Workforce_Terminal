#include "attendance.h"

#include "rtc.h"

AttendanceManager attendance;

void AttendanceManager::begin()
{
}

bool AttendanceManager::registerAttendance(
        Employee* employee,
        AttendanceType type)
{
    if(employee == nullptr)
        return false;

    strcpy(lastRecord.employeeUUID, employee->uuid);

    strcpy(lastRecord.employeeName, employee->fullName);

    strcpy(lastRecord.date, rtc.dateString().c_str());

    strcpy(lastRecord.time, rtc.hourString().c_str());
    lastRecord.type = type;

    hasRecord = true;

    Serial.println();

    Serial.println("==============================");

    Serial.println("ATTENDANCE REGISTERED");

    Serial.println("==============================");

    Serial.print("Employee : ");

    Serial.println(lastRecord.employeeName);

    Serial.print("UUID     : ");

    Serial.println(lastRecord.employeeUUID);

    Serial.print("Date     : ");

    Serial.println(lastRecord.date);

    Serial.print("Time     : ");

    Serial.println(lastRecord.time);

    Serial.println("==============================");

    return true;
}

void AttendanceManager::printLastRecord()
{
    if(!hasRecord)
    {
        Serial.println("No attendance records.");

        return;
    }

    Serial.println();

    Serial.println(lastRecord.employeeName);

    Serial.println(lastRecord.employeeUUID);

    Serial.println(lastRecord.date);

    Serial.println(lastRecord.time);
}