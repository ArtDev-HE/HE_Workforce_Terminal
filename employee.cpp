#include "employee.h"

EmployeeManager employeeManager;

void EmployeeManager::begin()
{
    addEmployee(
    "09e68112-4b34-4b7a-8e7d-f5edb3a69cd2",
    1,
    "Arturo Insignares");
}

bool EmployeeManager::addEmployee(
    const char* uuid,
    uint16_t templateId,
    const char* fullName,
    bool active)
{
    if (count >= MAX_EMPLOYEES)
        return false;

    strncpy(
        employees[count].uuid,
        uuid,
        sizeof(employees[count].uuid) - 1);

    employees[count].uuid[36] = '\0';

    employees[count].templateId = templateId;

    strncpy(
        employees[count].fullName,
        fullName,
        sizeof(employees[count].fullName) - 1);

    employees[count].fullName[49] = '\0';

    employees[count].active = active;

    count++;

    return true;
}

Employee* EmployeeManager::findByTemplate(uint16_t templateId)
{
    for(int i=0;i<count;i++)
    {
        if(employees[i].templateId == templateId)
            return &employees[i];
    }

    return nullptr;
}

void EmployeeManager::printEmployees()
{
    Serial.println();
    Serial.println("EMPLOYEE DATABASE");
    Serial.println("----------------------------------------------");

    for (int i = 0; i < count; i++)
    {
        Serial.print("Template : ");
        Serial.println(employees[i].templateId);

        Serial.print("UUID     : ");
        Serial.println(employees[i].uuid);

        Serial.print("Name     : ");
        Serial.println(employees[i].fullName);

        Serial.print("Active   : ");
        Serial.println(employees[i].active ? "YES" : "NO");

        Serial.println("----------------------------------------------");
    }
}