#include <stdio.h>
#include "file.h"

void saveEmployee(struct Employee e) {
    FILE *fp = fopen("data.txt", "a");

    if (fp == NULL) {
        printf("File error.\n");
        return;
    }

    fprintf(fp, "%d,%s,%d,%s,%.2f\n",
            e.id, e.name, e.age, e.position, e.salary);

    fclose(fp);
}

void readEmployees() {
    struct Employee e;
    FILE *fp = fopen("data.txt", "r");

    if (fp == NULL) {
        printf("No data found.\n");
        return;
    }

    printf("\nID Name Age Position Salary\n");

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%f\n",
                  &e.id, e.name, &e.age, e.position, &e.salary) != EOF) {

        printf("%d %s %d %s %.2f\n",
               e.id, e.name, e.age, e.position, e.salary);
    }

    fclose(fp);
}

void writeLog(const char *message) {
    FILE *fp = fopen("logs.txt", "a");

    if (fp == NULL) return;

    fprintf(fp, "%s\n", message);

    fclose(fp);
}