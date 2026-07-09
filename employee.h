#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <Arduino.h>

#define MAX_EMPLOYEES 100

struct Employee
{
    char uuid[37];              // Supabase UUID (36 chars + '\0')

    uint16_t templateId;        // AS608 template number

    char fullName[50];          // Name shown on the e-paper

    bool active;
};

class EmployeeManager
{
public:

    void begin();

    bool addEmployee(
      const char* uuid,
      uint16_t templateId,
      const char* fullName,
      bool active = true);

    Employee* findByTemplate(uint16_t templateId);

    void printEmployees();

private:

    Employee employees[MAX_EMPLOYEES];

    uint16_t count = 0;
};

extern EmployeeManager employeeManager;

#endif