#ifndef EMPLOYEE_H
#define EMPLOYEE_H

struct Employee {
    int id;
    char name[50];
    int age;
    char position[50];
    float salary;
};

void addEmployee();
void viewEmployees();
void searchEmployee();
void updateEmployee();
void deleteEmployee();

#endif