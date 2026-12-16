#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 10

// Define a structure for student data
struct Student {
    char name[50];
    int course;
    double grade;
};

// Function to compare names for qsort
int compareByName(const void *a, const void *b) {
    struct Student *s1 = (struct Student *)a;
    struct Student *s2 = (struct Student *)b;
    return strcmp(s1->name, s2->name);
}

int main() {
    struct Student students[MAX_STUDENTS];
    struct Student *ptr = students;  // pointer to the array
    int count = 0;

//Opens the input and output files 
    FILE *inFile = fopen("input.txt", "r");
    FILE *outFile = fopen("output.txt", "w");

//checks if the files are opened successfully 
    if (inFile == NULL || outFile == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    // Read data from file
    while (fscanf(inFile, "%s %d %lf", ptr->name, &ptr->course, &ptr->grade) == 3) {
        if (ptr->course == 124) {
            ptr++;    // move to next struct
            count++;  // count valid records
        }
        if (count >= MAX_STUDENTS) break;  // avoid overflow
    }

    fclose(inFile);

    // Sort by name alphabetically
    qsort(students, count, sizeof(struct Student), compareByName);

    // Write filtered and sorted results
    fprintf(outFile, "Sorted the ESE 124 grade:\n");
    for (int i = 0; i < count; i++) {
        fprintf(outFile, "%s %.1f\n", students[i].name, students[i].grade);
    }

    fclose(outFile);

    printf("Data processed and written to output.txt successfully.\n");
    return 0;
}
