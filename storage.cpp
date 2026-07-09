#include "storage.h"

Storage storage;

bool Storage::begin()
{
    attendanceIndex = 0;
    return true;
}

bool Storage::saveAttendance(const AttendanceEvent& event)
{
    if(attendanceIndex >= MAX_ATTENDANCE_RECORDS)
        return false;

    attendance[attendanceIndex++] = event;

    return true;
}

uint16_t Storage::attendanceCount()
{
    return attendanceIndex;
}

AttendanceEvent* Storage::getAttendance(uint16_t index)
{
    if(index >= attendanceIndex)
        return nullptr;

    return &attendance[index];
}

void Storage::printAttendance()
{
    Serial.println();
    Serial.println("ATTENDANCE QUEUE");
    Serial.println("--------------------------------");

    for(int i = 0; i < attendanceIndex; i++)
    {
        Serial.print("#");
        Serial.println(attendance[i].localId);

        Serial.print("UUID : ");
        Serial.println(attendance[i].employeeUUID);

        Serial.print("Time : ");
        Serial.println(attendance[i].timestamp);

        Serial.print("Type : ");
        Serial.println(attendance[i].eventType);

        Serial.print("Sync : ");
        Serial.println(attendance[i].synchronized ? "YES" : "NO");

        Serial.println("--------------------------------");
    }
}