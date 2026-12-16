#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50

// Define Student structure for all student records
typedef struct {
    char firstName[MAX_NAME];
    char lastName[MAX_NAME];
    int zip;
    int age;
    float gpa;
} Student;

// Function prototypes for operations based on user choice
void displayStudents(Student *students, int count);
void sortByGPA(Student *students, int count);
void sortByLastName(Student *students, int count);
void searchByZip(Student *students, int count, int zip);

int main() {
// Declaring all the variables needed to read file and process data
    FILE *fp;
    int count = 0, i;
    char choice;
    char filename[100];
    char line[256];

//Prompts user for input file name
    printf("Enter input file name: ");
    scanf("%s", filename);

// First, count the number of lines in the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

// Counts the number of student records in the file
    while (fgets(line, sizeof(line), fp) != NULL) {
        count++;
    }
    fclose(fp);

// Reopen the file to read the data
    fp = fopen(filename, "r");

// Allocate memory for student records
    Student *students = (Student *)malloc(count * sizeof(Student));
    if (students == NULL) {
        printf("Memory allocation failed.\n");
        fclose(fp);
        return 1;
    }

// Read student data from the file
    for (i = 0; i < count; i++) {
        fscanf(fp, "%s %s %d %d %f", 
               students[i].firstName, 
               students[i].lastName, 
               &students[i].zip, 
               &students[i].age, 
               &students[i].gpa);
    }

    fclose(fp);

// All the conditional operations based on user input
    while (1) {
        printf("\nD: Display | O: Sort by GPA | A: Sort by Last Name | Z: Search by Zip Code | E: Exit:\n");
        printf("Enter choice: ");
        scanf(" %c", &choice);

        if (choice == 'E' || choice == 'e')
            break;

        switch (choice) {
            case 'D':
            case 'd':
                printf("Display the original data:\n");
                displayStudents(students, count);
                break;
            case 'O':
            case 'o':
                printf("Sort by GPA\n");
                sortByGPA(students, count);
                displayStudents(students, count);
                break;
            case 'A':
            case 'a':
                printf("Sort by Last Name\n");
                sortByLastName(students, count);
                displayStudents(students, count);
                break;
            case 'Z':
            case 'z': {
                int zip;
                printf("Input zip code: ");
                scanf("%d", &zip);
                searchByZip(students, count, zip);
                break;
            }
            default:
                printf("Invalid option.\n");
        }
        printf("----------------------------------\n");
    }

    free(students);
    return 0;
}

//Bubble sort to display student records
void displayStudents(Student *students, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s %s %d %d %.1f\n",
               students[i].firstName,
               students[i].lastName,
               students[i].zip,
               students[i].age,
               students[i].gpa);
    }
}

// Function to sort students by GPA in descending order
void sortByGPA(Student *students, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (students[i].gpa < students[j].gpa) {
                Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

// Function to sort students by Last Name in ascending order
void sortByLastName(Student *students, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(students[i].lastName, students[j].lastName) > 0) {
                Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

// Function to search and display students by zip code
void searchByZip(Student *students, int count, int zip) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (students[i].zip == zip) {
            printf("%s %s %d %d %.1f\n",
                   students[i].firstName,
                   students[i].lastName,
                   students[i].zip,
                   students[i].age,
                   students[i].gpa);
            found = 1;
        }
    }
    if (!found) {
        printf("No students found with zip code %d\n", zip);
    }
}
