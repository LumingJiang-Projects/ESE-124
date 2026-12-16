#include <stdio.h>

// Bubble sort function for an array of doubles
void bubblesort(double arr[], int n) {
    int i, j;
    double temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) { 
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
//Declaring variables 
    FILE *file1, *file2, *outfile;
    double numbers[100];
    int count = 0;
    double num;

//Open first input file
    file1 = fopen("decimal1.txt", "r");
    if (file1 == NULL) {
        printf("Unable to open decimal1.txt\n");
        return 1;
    }
//Read numbers from first file
    while (fscanf(file1, "%lf", &num) == 1) {
        if (count < 100) {
            numbers[count++] = num;
        }
    }
    fclose(file1);

//Opens the second input file and checks for errors
    file2 = fopen("decimal2.txt", "r");
    if (file2 == NULL) {
        printf("Unable to open decimal2.txt\n");
        return 1;
    }
//Read numbers from second file
    while (fscanf(file2, "%lf", &num) == 1) {
        if (count < 100) {
            numbers[count++] = num;
        }
    }
    fclose(file2);

//Sort the combined numbers
    bubblesort(numbers, count);

//Open output file for writing sorted numbers
    outfile = fopen("sorted_decimals.txt", "w");
    if (outfile == NULL) {
        printf("Unable to open sorted_decimals.txt for writing\n");
        return 1;
    }

//Displays the sorted numbers to output file
    for (int i = 0; i < count; i++) {
        fprintf(outfile, "%.1f ", numbers[i]);
    }
    fprintf(outfile, "\n"); 

    fclose(outfile);

    printf("Sorted numbers written to sorted_decimals.txt\n");

    return 0;
}
