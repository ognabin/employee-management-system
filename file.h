#ifndef FILE_H
#define FILE_H

#include "employee.h"

void saveEmployee(struct Employee e);
void readEmployees();
void writeLog(const char *message);

#endif