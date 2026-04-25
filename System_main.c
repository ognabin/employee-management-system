/*
 * ============================================================
 *   EMPLOYEE MANAGEMENT SYSTEM
 *   Features: Employee Records, Salaries, Leave Management
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ─── Constants ─────────────────────────────────────────── */
#define MAX_EMPLOYEES   100
#define MAX_NAME        50
#define MAX_DEPT        30
#define MAX_POSITION    30
#define LEAVE_QUOTA     20       /* annual leave days per employee */
#define DATA_FILE       "employees.dat"

/* ─── Structures ─────────────────────────────────────────── */
typedef struct {
    int  leaveId;
    char type[20];        /* Annual / Sick / Unpaid */
    char startDate[12];   /* DD-MM-YYYY */
    char endDate[12];
    int  days;
    char status[12];      /* Pending / Approved / Rejected */
} LeaveRecord;

typedef struct {
    int         empId;
    char        name[MAX_NAME];
    char        department[MAX_DEPT];
    char        position[MAX_POSITION];
    double      basicSalary;
    double      allowances;
    double      deductions;
    int         leaveTaken;
    int         leaveCount;
    LeaveRecord leaves[50];
} Employee;

/* ─── Globals ────────────────────────────────────────────── */
Employee employees[MAX_EMPLOYEES];
int      empCount   = 0;
int      nextEmpId  = 1001;
int      nextLeaveId = 1;

/* ─── Prototypes ─────────────────────────────────────────── */
void     clearScreen(void);
void     pressEnter(void);
void     printHeader(const char *title);
void     printDivider(void);

void     mainMenu(void);
void     employeeMenu(void);
void     salaryMenu(void);
void     leaveMenu(void);
void     reportMenu(void);

void     addEmployee(void);
void     viewEmployee(void);
void     searchEmployee(void);
void     updateEmployee(void);
void     deleteEmployee(void);
void     listAllEmployees(void);

void     processPayroll(void);
void     viewSalarySlip(void);
void     updateSalary(void);

void     applyLeave(void);
void     viewLeaveStatus(void);
void     approveRejectLeave(void);
void     viewLeaveBalance(void);

void     departmentReport(void);
void     salaryReport(void);
void     leaveReport(void);

int      findEmployeeById(int id);
int      findEmployeeByName(const char *name);
double   calculateNetSalary(Employee *e);
void     saveData(void);
void     loadData(void);
void     trimNewline(char *str);

/* ═══════════════════════════════════════════════════════════
   UTILITY FUNCTIONS
   ═══════════════════════════════════════════════════════════ */

void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressEnter(void) {
    printf("\n  Press ENTER to continue...");
    while (getchar() != '\n');
}

void printDivider(void) {
    printf("  %-60s\n", "------------------------------------------------------------");
}

void printHeader(const char *title) {
    clearScreen();
    printf("\n");
    printf("  ============================================================\n");
    printf("          EMPLOYEE MANAGEMENT SYSTEM\n");
    printf("  ============================================================\n");
    printf("   >> %-55s\n", title);
    printDivider();
    printf("\n");
}

void trimNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') str[len - 1] = '\0';
}

/* ═══════════════════════════════════════════════════════════
   DATA PERSISTENCE
   ═══════════════════════════════════════════════════════════ */

void saveData(void) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) { printf("  [!] Could not save data.\n"); return; }
    fwrite(&empCount,   sizeof(int), 1, fp);
    fwrite(&nextEmpId,  sizeof(int), 1, fp);
    fwrite(&nextLeaveId,sizeof(int), 1, fp);
    fwrite(employees, sizeof(Employee), empCount, fp);
    fclose(fp);
}

void loadData(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return;   /* first run – no file yet */
    fread(&empCount,    sizeof(int), 1, fp);
    fread(&nextEmpId,   sizeof(int), 1, fp);
    fread(&nextLeaveId, sizeof(int), 1, fp);
    fread(employees, sizeof(Employee), empCount, fp);
    fclose(fp);
}

/* ═══════════════════════════════════════════════════════════
   HELPERS
   ═══════════════════════════════════════════════════════════ */

int findEmployeeById(int id) {
    for (int i = 0; i < empCount; i++)
        if (employees[i].empId == id) return i;
    return -1;
}

int findEmployeeByName(const char *name) {
    for (int i = 0; i < empCount; i++) {
        char tmp[MAX_NAME];
        strcpy(tmp, employees[i].name);
        for (int j = 0; tmp[j]; j++) tmp[j] = (char)tolower(tmp[j]);
        char srch[MAX_NAME];
        strcpy(srch, name);
        for (int j = 0; srch[j]; j++) srch[j] = (char)tolower(srch[j]);
        if (strstr(tmp, srch)) return i;
    }
    return -1;
}

double calculateNetSalary(Employee *e) {
    return e->basicSalary + e->allowances - e->deductions;
}

/* ═══════════════════════════════════════════════════════════
   EMPLOYEE MANAGEMENT
   ═══════════════════════════════════════════════════════════ */

void addEmployee(void) {
    printHeader("ADD NEW EMPLOYEE");
    if (empCount >= MAX_EMPLOYEES) {
        printf("  [!] Employee limit reached (%d).\n", MAX_EMPLOYEES);
        pressEnter(); return;
    }

    Employee *e = &employees[empCount];
    memset(e, 0, sizeof(Employee));
    e->empId = nextEmpId++;

    printf("  Employee ID   : %d (auto-assigned)\n\n", e->empId);

    printf("  Full Name     : "); fgets(e->name, MAX_NAME, stdin); trimNewline(e->name);
    printf("  Department    : "); fgets(e->department, MAX_DEPT, stdin); trimNewline(e->department);
    printf("  Position      : "); fgets(e->position, MAX_POSITION, stdin); trimNewline(e->position);
    printf("  Basic Salary  : "); scanf("%lf", &e->basicSalary); getchar();
    printf("  Allowances    : "); scanf("%lf", &e->allowances);  getchar();
    printf("  Deductions    : "); scanf("%lf", &e->deductions);  getchar();

    empCount++;
    saveData();
    printf("\n  [✓] Employee %s added successfully (ID: %d).\n", e->name, e->empId);
    pressEnter();
}

void viewEmployee(void) {
    printHeader("VIEW EMPLOYEE DETAILS");
    int id;
    printf("  Enter Employee ID: "); scanf("%d", &id); getchar();
    int idx = findEmployeeById(id);
    if (idx == -1) { printf("  [!] Employee not found.\n"); pressEnter(); return; }

    Employee *e = &employees[idx];
    printDivider();
    printf("  ID          : %d\n",   e->empId);
    printf("  Name        : %s\n",   e->name);
    printf("  Department  : %s\n",   e->department);
    printf("  Position    : %s\n",   e->position);
    printf("  Basic Salary: %.2f\n", e->basicSalary);
    printf("  Allowances  : %.2f\n", e->allowances);
    printf("  Deductions  : %.2f\n", e->deductions);
    printf("  Net Salary  : %.2f\n", calculateNetSalary(e));
    printf("  Leave Taken : %d / %d days\n", e->leaveTaken, LEAVE_QUOTA);
    printDivider();
    pressEnter();
}

void searchEmployee(void) {
    printHeader("SEARCH EMPLOYEE");
    char name[MAX_NAME];
    printf("  Enter name (partial match): "); fgets(name, MAX_NAME, stdin); trimNewline(name);
    int idx = findEmployeeByName(name);
    if (idx == -1) { printf("  [!] No employee found.\n"); pressEnter(); return; }

    Employee *e = &employees[idx];
    printDivider();
    printf("  ID: %-6d  Name: %-30s  Dept: %s\n", e->empId, e->name, e->department);
    printf("  Position: %-28s  Net Salary: %.2f\n", e->position, calculateNetSalary(e));
    printDivider();
    pressEnter();
}

void updateEmployee(void) {
    printHeader("UPDATE EMPLOYEE");
    int id;
    printf("  Enter Employee ID: "); scanf("%d", &id); getchar();
    int idx = findEmployeeById(id);
    if (idx == -1) { printf("  [!] Employee not found.\n"); pressEnter(); return; }

    Employee *e = &employees[idx];
    printf("  Leave blank to keep current value.\n\n");

    char buf[MAX_NAME];
    printf("  Name [%s]: ", e->name);
    fgets(buf, MAX_NAME, stdin); trimNewline(buf);
    if (strlen(buf) > 0) strcpy(e->name, buf);

    printf("  Department [%s]: ", e->department);
    fgets(buf, MAX_DEPT, stdin); trimNewline(buf);
    if (strlen(buf) > 0) strcpy(e->department, buf);

    printf("  Position [%s]: ", e->position);
    fgets(buf, MAX_POSITION, stdin); trimNewline(buf);
    if (strlen(buf) > 0) strcpy(e->position, buf);

    printf("  Basic Salary [%.2f]: ", e->basicSalary);
    fgets(buf, MAX_NAME, stdin); trimNewline(buf);
    if (strlen(buf) > 0) e->basicSalary = atof(buf);

    printf("  Allowances [%.2f]: ", e->allowances);
    fgets(buf, MAX_NAME, stdin); trimNewline(buf);
    if (strlen(buf) > 0) e->allowances = atof(buf);

    printf("  Deductions [%.2f]: ", e->deductions);
    fgets(buf, MAX_NAME, stdin); trimNewline(buf);
    if (strlen(buf) > 0) e->deductions = atof(buf);

    saveData();
    printf("\n  [✓] Employee updated successfully.\n");
    pressEnter();
}

void deleteEmployee(void) {
    printHeader("DELETE EMPLOYEE");
    int id;
    printf("  Enter Employee ID: "); scanf("%d", &id); getchar();
    int idx = findEmployeeById(id);
    if (idx == -1) { printf("  [!] Employee not found.\n"); pressEnter(); return; }

    char confirm;
    printf("  Are you sure you want to delete %s? (y/n): ", employees[idx].name);
    scanf("%c", &confirm); getchar();
    if (tolower(confirm) != 'y') { printf("  Cancelled.\n"); pressEnter(); return; }

    /* Shift remaining employees */
    for (int i = idx; i < empCount - 1; i++)
        employees[i] = employees[i + 1];
    empCount--;
    saveData();
    printf("  [✓] Employee deleted.\n");
    pressEnter();
}

void listAllEmployees(void) {
    printHeader("ALL EMPLOYEES");
    if (empCount == 0) { printf("  No employees on record.\n"); pressEnter(); return; }

    printf("  %-6s  %-25s  %-18s  %-18s  %10s\n",
           "ID", "Name", "Department", "Position", "Net Salary");
    printDivider();
    for (int i = 0; i < empCount; i++) {
        Employee *e = &employees[i];
        printf("  %-6d  %-25s  %-18s  %-18s  %10.2f\n",
               e->empId, e->name, e->department, e->position, calculateNetSalary(e));
    }
    printDivider();
    printf("  Total Employees: %d\n", empCount);
    pressEnter();
}

/* ═══════════════════════════════════════════════════════════
   SALARY MANAGEMENT
   ═══════════════════════════════════════════════════════════ */

void processPayroll(void) {
    printHeader("PAYROLL SUMMARY");
    if (empCount == 0) { printf("  No employees.\n"); pressEnter(); return; }

    double totalPayroll = 0;
    printf("  %-6s  %-25s  %10s  %10s  %10s  %10s\n",
           "ID", "Name", "Basic", "Allow.", "Deduct.", "Net");
    printDivider();
    for (int i = 0; i < empCount; i++) {
        Employee *e = &employees[i];
        double net = calculateNetSalary(e);
        totalPayroll += net;
        printf("  %-6d  %-25s  %10.2f  %10.2f  %10.2f  %10.2f\n",
               e->empId, e->name, e->basicSalary, e->allowances, e->deductions, net);
    }
    printDivider();
    printf("  TOTAL PAYROLL: %.2f\n", totalPayroll);
    pressEnter();
}

void viewSalarySlip(void) {
    printHeader("SALARY SLIP");
    int id;
    printf("  Enter Employee ID: "); scanf("%d", &id); getchar();
    int idx = findEmployeeById(id);
    if (idx == -1) { printf("  [!] Employee not found.\n"); pressEnter(); return; }

    Employee *e = &employees[idx];
    printf("\n");
    printf("  ┌─────────────────────────────────────────────┐\n");
    printf("  │            SALARY SLIP                      │\n");
    printf("  ├─────────────────────────────────────────────┤\n");
    printf("  │  Employee  : %-30s │\n", e->name);
    printf("  │  ID        : %-30d │\n", e->empId);
    printf("  │  Dept      : %-30s │\n", e->department);
    printf("  │  Position  : %-30s │\n", e->position);
    printf("  ├─────────────────────────────────────────────┤\n");
    printf("  │  EARNINGS                                   │\n");
    printf("  │  Basic Salary  : %27.2f  │\n", e->basicSalary);
    printf("  │  Allowances    : %27.2f  │\n", e->allowances);
    printf("  ├─────────────────────────────────────────────┤\n");
    printf("  │  DEDUCTIONS                                 │\n");
    printf("  │  Deductions    : %27.2f  │\n", e->deductions);
    printf("  ├─────────────────────────────────────────────┤\n");
    printf("  │  NET SALARY    : %27.2f  │\n", calculateNetSalary(e));
    printf("  └─────────────────────────────────────────────┘\n");
    pressEnter();
}

void updateSalary(void) {
    printHeader("UPDATE SALARY");
    int id;
    printf("  Enter Employee ID: "); scanf("%d", &id); getchar();
    int idx = findEmployeeById(id);
    if (idx == -1) { printf("  [!] Employee not found.\n"); pressEnter(); return; }

    Employee *e = &employees[idx];
    printf("  Current Basic Salary : %.2f\n", e->basicSalary);
    printf("  New Basic Salary     : "); scanf("%lf", &e->basicSalary); getchar();
    printf("  Current Allowances   : %.2f\n", e->allowances);
    printf("  New Allowances       : "); scanf("%lf", &e->allowances); getchar();
    printf("  Current Deductions   : %.2f\n", e->deductions);
    printf("  New Deductions       : "); scanf("%lf", &e->deductions); getchar();

    saveData();
    printf("\n  [✓] Salary updated. New net salary: %.2f\n", calculateNetSalary(e));
    pressEnter();
}

/* ═══════════════════════════════════════════════════════════
   LEAVE MANAGEMENT
   ═══════════════════════════════════════════════════════════ */

void applyLeave(void) {
    printHeader("APPLY FOR LEAVE");
    int id;
    printf("  Enter Employee ID: "); scanf("%d", &id); getchar();
    int idx = findEmployeeById(id);
    if (idx == -1) { printf("  [!] Employee not found.\n"); pressEnter(); return; }

    Employee *e = &employees[idx];
    int balance = LEAVE_QUOTA - e->leaveTaken;
    printf("  Employee: %s | Leave Balance: %d days\n\n", e->name, balance);

    if (e->leaveCount >= 50) {
        printf("  [!] Leave record limit reached.\n"); pressEnter(); return;
    }

    LeaveRecord *lr = &e->leaves[e->leaveCount];
    lr->leaveId = nextLeaveId++;

    printf("  Leave Type (Annual/Sick/Unpaid): ");
    fgets(lr->type, 20, stdin); trimNewline(lr->type);
    printf("  Start Date (DD-MM-YYYY)        : ");
    fgets(lr->startDate, 12, stdin); trimNewline(lr->startDate);
    printf("  End Date   (DD-MM-YYYY)        : ");
    fgets(lr->endDate, 12, stdin); trimNewline(lr->endDate);
    printf("  Number of Days                 : ");
    scanf("%d", &lr->days); getchar();

    if (lr->days > balance && strcasecmp(lr->type, "Unpaid") != 0) {
        printf("  [!] Insufficient leave balance (available: %d days).\n", balance);
        pressEnter(); return;
    }

    strcpy(lr->status, "Pending");
    e->leaveCount++;
    saveData();
    printf("\n  [✓] Leave application submitted (ID: %d). Status: Pending.\n", lr->leaveId);
    pressEnter();
}

void viewLeaveStatus(void) {
    printHeader("LEAVE STATUS");
    int id;
    printf("  Enter Employee ID: "); scanf("%d", &id); getchar();
    int idx = findEmployeeById(id);
    if (idx == -1) { printf("  [!] Employee not found.\n"); pressEnter(); return; }

    Employee *e = &employees[idx];
    printf("  Employee: %s\n\n", e->name);

    if (e->leaveCount == 0) { printf("  No leave records.\n"); pressEnter(); return; }

    printf("  %-6s  %-10s  %-12s  %-12s  %-5s  %-10s\n",
           "LvID", "Type", "Start", "End", "Days", "Status");
    printDivider();
    for (int i = 0; i < e->leaveCount; i++) {
        LeaveRecord *lr = &e->leaves[i];
        printf("  %-6d  %-10s  %-12s  %-12s  %-5d  %-10s\n",
               lr->leaveId, lr->type, lr->startDate, lr->endDate, lr->days, lr->status);
    }
    pressEnter();
}

void approveRejectLeave(void) {
    printHeader("APPROVE / REJECT LEAVE");
    int empId, lvId;
    printf("  Enter Employee ID : "); scanf("%d", &empId); getchar();
    int idx = findEmployeeById(empId);
    if (idx == -1) { printf("  [!] Employee not found.\n"); pressEnter(); return; }

    Employee *e = &employees[idx];
    printf("  Enter Leave ID    : "); scanf("%d", &lvId); getchar();

    LeaveRecord *lr = NULL;
    for (int i = 0; i < e->leaveCount; i++)
        if (e->leaves[i].leaveId == lvId) { lr = &e->leaves[i]; break; }

    if (!lr) { printf("  [!] Leave record not found.\n"); pressEnter(); return; }

    printf("  Leave: %s | %s to %s | %d day(s) | Status: %s\n",
           lr->type, lr->startDate, lr->endDate, lr->days, lr->status);
    printf("  Action (A=Approve / R=Reject): ");
    char action; scanf("%c", &action); getchar();

    if (toupper(action) == 'A') {
        strcpy(lr->status, "Approved");
        e->leaveTaken += lr->days;
        printf("  [✓] Leave Approved.\n");
    } else if (toupper(action) == 'R') {
        strcpy(lr->status, "Rejected");
        printf("  [✓] Leave Rejected.\n");
    } else {
        printf("  Invalid action.\n");
    }
    saveData();
    pressEnter();
}

void viewLeaveBalance(void) {
    printHeader("LEAVE BALANCE");
    int id;
    printf("  Enter Employee ID: "); scanf("%d", &id); getchar();
    int idx = findEmployeeById(id);
    if (idx == -1) { printf("  [!] Employee not found.\n"); pressEnter(); return; }

    Employee *e = &employees[idx];
    int balance = LEAVE_QUOTA - e->leaveTaken;
    printf("\n  Employee   : %s\n",   e->name);
    printf("  Annual Quota: %d days\n", LEAVE_QUOTA);
    printf("  Taken       : %d days\n", e->leaveTaken);
    printf("  Remaining   : %d days\n", balance);
    pressEnter();
}

/* ═══════════════════════════════════════════════════════════
   REPORTS
   ═══════════════════════════════════════════════════════════ */

void departmentReport(void) {
    printHeader("DEPARTMENT REPORT");
    if (empCount == 0) { printf("  No employees.\n"); pressEnter(); return; }

    /* Collect unique departments */
    char depts[MAX_EMPLOYEES][MAX_DEPT];
    int  deptCount = 0;
    for (int i = 0; i < empCount; i++) {
        int found = 0;
        for (int j = 0; j < deptCount; j++)
            if (strcmp(depts[j], employees[i].department) == 0) { found = 1; break; }
        if (!found) strcpy(depts[deptCount++], employees[i].department);
    }

    for (int d = 0; d < deptCount; d++) {
        int count = 0; double total = 0;
        for (int i = 0; i < empCount; i++)
            if (strcmp(employees[i].department, depts[d]) == 0) {
                count++; total += calculateNetSalary(&employees[i]);
            }
        printf("  %-20s  Employees: %3d   Total Salary: %.2f   Avg: %.2f\n",
               depts[d], count, total, total / count);
    }
    pressEnter();
}

void salaryReport(void) {
    printHeader("SALARY RANGE REPORT");
    double minS = 1e15, maxS = -1, totalS = 0;
    Employee *minE = NULL, *maxE = NULL;
    for (int i = 0; i < empCount; i++) {
        double net = calculateNetSalary(&employees[i]);
        totalS += net;
        if (net < minS) { minS = net; minE = &employees[i]; }
        if (net > maxS) { maxS = net; maxE = &employees[i]; }
    }
    if (empCount == 0) { printf("  No employees.\n"); pressEnter(); return; }
    printf("  Highest Salary : %.2f  (%s)\n", maxS, maxE->name);
    printf("  Lowest  Salary : %.2f  (%s)\n", minS, minE->name);
    printf("  Average Salary : %.2f\n", totalS / empCount);
    printf("  Total Payroll  : %.2f\n", totalS);
    pressEnter();
}

void leaveReport(void) {
    printHeader("LEAVE UTILISATION REPORT");
    printf("  %-6s  %-25s  %-10s  %-10s  %-10s\n",
           "ID", "Name", "Quota", "Taken", "Remaining");
    printDivider();
    for (int i = 0; i < empCount; i++) {
        Employee *e = &employees[i];
        printf("  %-6d  %-25s  %-10d  %-10d  %-10d\n",
               e->empId, e->name, LEAVE_QUOTA, e->leaveTaken, LEAVE_QUOTA - e->leaveTaken);
    }
    pressEnter();
}

/* ═══════════════════════════════════════════════════════════
   MENUS
   ═══════════════════════════════════════════════════════════ */

void employeeMenu(void) {
    int choice;
    do {
        printHeader("EMPLOYEE MANAGEMENT");
        printf("  1. Add Employee\n");
        printf("  2. View Employee\n");
        printf("  3. Search Employee\n");
        printf("  4. Update Employee\n");
        printf("  5. Delete Employee\n");
        printf("  6. List All Employees\n");
        printf("  0. Back\n\n");
        printf("  Choice: "); scanf("%d", &choice); getchar();
        switch (choice) {
            case 1: addEmployee();    break;
            case 2: viewEmployee();   break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: listAllEmployees(); break;
        }
    } while (choice != 0);
}

void salaryMenu(void) {
    int choice;
    do {
        printHeader("SALARY MANAGEMENT");
        printf("  1. Process Payroll\n");
        printf("  2. View Salary Slip\n");
        printf("  3. Update Salary\n");
        printf("  0. Back\n\n");
        printf("  Choice: "); scanf("%d", &choice); getchar();
        switch (choice) {
            case 1: processPayroll(); break;
            case 2: viewSalarySlip(); break;
            case 3: updateSalary();   break;
        }
    } while (choice != 0);
}

void leaveMenu(void) {
    int choice;
    do {
        printHeader("LEAVE MANAGEMENT");
        printf("  1. Apply for Leave\n");
        printf("  2. View Leave Status\n");
        printf("  3. Approve / Reject Leave\n");
        printf("  4. View Leave Balance\n");
        printf("  0. Back\n\n");
        printf("  Choice: "); scanf("%d", &choice); getchar();
        switch (choice) {
            case 1: applyLeave();         break;
            case 2: viewLeaveStatus();    break;
            case 3: approveRejectLeave(); break;
            case 4: viewLeaveBalance();   break;
        }
    } while (choice != 0);
}

void reportMenu(void) {
    int choice;
    do {
        printHeader("REPORTS");
        printf("  1. Department Report\n");
        printf("  2. Salary Report\n");
        printf("  3. Leave Utilisation Report\n");
        printf("  0. Back\n\n");
        printf("  Choice: "); scanf("%d", &choice); getchar();
        switch (choice) {
            case 1: departmentReport(); break;
            case 2: salaryReport();     break;
            case 3: leaveReport();      break;
        }
    } while (choice != 0);
}

void mainMenu(void) {
    int choice;
    do {
        printHeader("MAIN MENU");
        printf("  1. Employee Management\n");
        printf("  2. Salary Management\n");
        printf("  3. Leave Management\n");
        printf("  4. Reports\n");
        printf("  0. Exit\n\n");
        printf("  Choice: "); scanf("%d", &choice); getchar();
        switch (choice) {
            case 1: employeeMenu(); break;
            case 2: salaryMenu();   break;
            case 3: leaveMenu();    break;
            case 4: reportMenu();   break;
            case 0: printf("\n  Goodbye!\n\n"); break;
            default: printf("  Invalid choice.\n"); pressEnter();
        }
    } while (choice != 0);
}

/* ═══════════════════════════════════════════════════════════
   MAIN
   ═══════════════════════════════════════════════════════════ */

int main(void) {
    loadData();
    mainMenu();
    return 0;
}