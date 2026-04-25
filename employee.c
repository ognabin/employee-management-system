#include <stdio.h>
#include <string.h>
#include "employee.h"
#include "file.h"

void addEmployee() {
    struct Employee e;

    printf("Enter ID: ");
    scanf("%d", &e.id);

    printf("Enter Name: ");
    scanf(" %[^\n]", e.name);

    printf("Enter Age: ");
    scanf("%d", &e.age);

    printf("Enter Position: ");
    scanf(" %[^\n]", e.position);

    printf("Enter Salary: ");
    scanf("%f", &e.salary);

    saveEmployee(e);
    writeLog("Added employee");
}

void viewEmployees() {
    readEmployees();
}

void searchEmployee() {
    int id, found = 0;
    struct Employee e;
    FILE *fp = fopen("data.txt", "r");

    if (fp == NULL) {
        printf("No data found.\n");
        return;
    }

    printf("Enter ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%f\n",
                  &e.id, e.name, &e.age, e.position, &e.salary) != EOF) {
        if (e.id == id) {
            printf("Found: %d %s %d %s %.2f\n",
                   e.id, e.name, e.age, e.position, e.salary);
            found = 1;
        }
    }

    if (!found) printf("Employee not found.\n");

    fclose(fp);
}

void updateEmployee() {
    int id, found = 0;
    struct Employee e;
    FILE *fp = fopen("data.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL) return;

    printf("Enter ID to update: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%f\n",
                  &e.id, e.name, &e.age, e.position, &e.salary) != EOF) {

        if (e.id == id) {
            found = 1;

            printf("Enter new Name: ");
            scanf(" %[^\n]", e.name);

            printf("Enter new Age: ");
            scanf("%d", &e.age);

            printf("Enter new Position: ");
            scanf(" %[^\n]", e.position);

            printf("Enter new Salary: ");
            scanf("%f", &e.salary);
        }

        fprintf(temp, "%d,%s,%d,%s,%.2f\n",
                e.id, e.name, e.age, e.position, e.salary);
    }

    fclose(fp);
    fclose(temp);

    remove("data.txt");
    rename("temp.txt", "data.txt");

    if (found) {
        printf("Updated successfully.\n");
        writeLog("Updated employee");
    } else {
        printf("Employee not found.\n");
    }
}

void deleteEmployee() {
    int id, found = 0;
    struct Employee e;
    FILE *fp = fopen("data.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL) return;

    printf("Enter ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%f\n",
                  &e.id, e.name, &e.age, e.position, &e.salary) != EOF) {

        if (e.id == id) {
            found = 1;
            continue;
        }

        fprintf(temp, "%d,%s,%d,%s,%.2f\n",
                e.id, e.name, e.age, e.position, e.salary);
    }

    fclose(fp);
    fclose(temp);

    remove("data.txt");
    rename("temp.txt", "data.txt");

    if (found) {
        printf("Deleted successfully.\n");
        writeLog("Deleted employee");
    } else {
        printf("Employee not found.\n");
    }
}