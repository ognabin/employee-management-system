#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILE_NAME "students.dat"

// Structure to store student details
struct Student {
    int id;
    char name[50];
    float marks;
};

// Function Prototypes
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void sortStudents();
int isIdExists(int id);
void clearInputBuffer();

int main() {
    int choice;

    // Menu-driven loop
    while (1) {
        printf("\n=========================================\n");
        printf("        STUDENT MANAGEMENT SYSTEM        \n");
        printf("=========================================\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student Details\n");
        printf("5. Delete Student Record\n");
        printf("6. Sort Students (Marks/Name)\n");
        printf("7. Exit\n");
        printf("=========================================\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: sortStudents(); break;
            case 7: 
                printf("Exiting Program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select an option between 1 and 7.\n");
        }
    }
    return 0;
}

// Utility function to clear the input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Helper function to check if a student ID already exists in the file
int isIdExists(int id) {
    struct Student s;
    FILE *file = fopen(FILE_NAME, "rb"); // Read Binary mode
    if (file == NULL) return 0; // File doesn't exist yet, so ID doesn't exist

    while (fread(&s, sizeof(struct Student), 1, file)) {
        if (s.id == id) {
            fclose(file);
            return 1; // ID exists
        }
    }
    fclose(file);
    return 0; // ID not found
}

// Function to add a new student
void addStudent() {
    struct Student s;
    FILE *file = fopen(FILE_NAME, "ab"); // Append Binary mode

    if (file == NULL) {
        printf("Error: Could not open file for writing!\n");
        return;
    }

    printf("\n--- ADD NEW STUDENT ---\n");
    printf("Enter Student ID: ");
    scanf("%d", &s.id);

    // Validate Duplicate ID
    if (isIdExists(s.id)) {
        printf("Error: Student with ID %d already exists!\n", s.id);
        fclose(file);
        return;
    }

    clearInputBuffer(); // Clear newline left by scanf before using fgets

    printf("Enter Student Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0; // Remove trailing newline character

    printf("Enter Student Marks: ");
    scanf("%f", &s.marks);

    // Save to file
    fwrite(&s, sizeof(struct Student), 1, file);
    printf("Student record added successfully!\n");

    fclose(file);
}

// Function to display all students in a tabular format
void displayStudents() {
    struct Student s;
    FILE *file = fopen(FILE_NAME, "rb"); // Read Binary mode

    if (file == NULL) {
        printf("No records found! (File does not exist)\n");
        return;
    }

    printf("\n-------------------------------------------------\n");
    printf("%-10s | %-25s | %-10s\n", "ID", "Name", "Marks");
    printf("-------------------------------------------------\n");

    int count = 0;
    while (fread(&s, sizeof(struct Student), 1, file)) {
        printf("%-10d | %-25s | %-10.2f\n", s.id, s.name, s.marks);
        count++;
    }

    if (count == 0) {
        printf("No students registered yet.\n");
    }
    printf("-------------------------------------------------\n");

    fclose(file);
}

// Function to search a student by ID and measure search time
void searchStudent() {
    int targetId, found = 0;
    struct Student s;
    
    printf("\n--- SEARCH STUDENT ---\n");
    printf("Enter Student ID to search: ");
    scanf("%d", &targetId);

    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) {
        printf("Error: No records found!\n");
        return;
    }

    // Start timing
    clock_t start_time = clock();

    while (fread(&s, sizeof(struct Student), 1, file)) {
        if (s.id == targetId) {
            found = 1;
            break; // Stop searching once found
        }
    }

    // End timing
    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    if (found) {
        printf("\nStudent Found!\n");
        printf("ID    : %d\n", s.id);
        printf("Name  : %s\n", s.name);
        printf("Marks : %.2f\n", s.marks);
    } else {
        printf("\nError: Student with ID %d not found.\n", targetId);
    }

    printf("\n[Performance] Time taken to search: %f seconds.\n", time_taken);

    fclose(file);
}

// Function to update an existing student's details
void updateStudent() {
    int targetId, found = 0;
    struct Student s;
    
    printf("\n--- UPDATE STUDENT ---\n");
    printf("Enter Student ID to update: ");
    scanf("%d", &targetId);

    // Read and Write mode (r+b) allows updating without truncating
    FILE *file = fopen(FILE_NAME, "r+b"); 
    if (file == NULL) {
        printf("Error: No records found!\n");
        return;
    }

    while (fread(&s, sizeof(struct Student), 1, file)) {
        if (s.id == targetId) {
            found = 1;
            printf("Current Details - Name: %s, Marks: %.2f\n", s.name, s.marks);
            
            clearInputBuffer();
            printf("Enter New Name: ");
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            // Move the file pointer back by one record size to overwrite
            fseek(file, -(long)sizeof(struct Student), SEEK_CUR);
            fwrite(&s, sizeof(struct Student), 1, file);
            
            printf("Student record updated successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("Error: Student with ID %d not found.\n", targetId);
    }

    fclose(file);
}

// Function to delete a student record using a temporary file
void deleteStudent() {
    int targetId, found = 0;
    struct Student s;

    printf("\n--- DELETE STUDENT ---\n");
    printf("Enter Student ID to delete: ");
    scanf("%d", &targetId);

    FILE *file = fopen(FILE_NAME, "rb");
    FILE *tempFile = fopen("temp.dat", "wb"); // Temporary file

    if (file == NULL || tempFile == NULL) {
        printf("Error opening files!\n");
        if(file) fclose(file);
        if(tempFile) fclose(tempFile);
        return;
    }

    // Copy all records EXCEPT the one to be deleted to temp file
    while (fread(&s, sizeof(struct Student), 1, file)) {
        if (s.id == targetId) {
            found = 1; // Mark as found and DO NOT write to temp file
        } else {
            fwrite(&s, sizeof(struct Student), 1, tempFile);
        }
    }

    fclose(file);
    fclose(tempFile);

    // Replace original file with the new temporary file
    if (found) {
        remove(FILE_NAME);             // Delete original
        rename("temp.dat", FILE_NAME); // Rename temp to original
        printf("Student record deleted successfully!\n");
    } else {
        remove("temp.dat");            // Discard temp file if not found
        printf("Error: Student with ID %d not found.\n", targetId);
    }
}

// Function to sort students in memory and save them back to file
void sortStudents() {
    int choice;
    printf("\n--- SORT STUDENTS ---\n");
    printf("1. Sort by Marks (Descending)\n");
    printf("2. Sort by Name (Alphabetical)\n");
    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Invalid choice!\n");
        clearInputBuffer();
        return;
    }

    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) {
        printf("Error: No records found!\n");
        return;
    }

    // Determine how many records are in the file
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    int count = fileSize / sizeof(struct Student);
    rewind(file); // Reset pointer to start

    if (count == 0) {
        printf("No students to sort.\n");
        fclose(file);
        return;
    }

    // Allocate memory to hold all students
    struct Student *students = (struct Student *)malloc(count * sizeof(struct Student));
    fread(students, sizeof(struct Student), count, file);
    fclose(file);

    // Bubble Sort Algorithm
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int swap = 0;
            if (choice == 1) { // By Marks
                if (students[j].marks < students[j+1].marks) swap = 1;
            } else {           // By Name
                if (strcmp(students[j].name, students[j+1].name) > 0) swap = 1;
            }

            if (swap) {
                struct Student temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }

    // Rewrite sorted array back into the file
    file = fopen(FILE_NAME, "wb");
    fwrite(students, sizeof(struct Student), count, file);
    fclose(file);
    free(students); // Free allocated memory

    printf("Students sorted successfully! Check the 'Display' menu to view.\n");
}