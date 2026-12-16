#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int main() {
//Open input files and output file
    FILE *file1 = fopen("file1.txt", "r");
    FILE *file2 = fopen("file2.txt", "r");
    FILE *output = fopen("output.txt", "w");

//Check if files opened successfully
    if (!file1 || !file2 || !output) {
        printf("Error: Could not open input/output files.\n");
        return 1;
    }

//Arrays to hold the numbers
    float arr1[MAX_SIZE], arr2[MAX_SIZE], merged[MAX_SIZE * 2];
    int n1 = 0, n2 = 0;

//Read first array from file1.txt
    while (fscanf(file1, "%f", &arr1[n1]) == 1 && n1 < MAX_SIZE) {
        n1++;
    }

//Read second array from file2.txt
    while (fscanf(file2, "%f", &arr2[n2]) == 1 && n2 < MAX_SIZE) {
        n2++;
    }

    fclose(file1);
    fclose(file2);

// Merge two sorted arrays without duplicates
    int i = 0, j = 0, k = 0;
    while (i < n1 && j < n2) {
        if (arr1[i] < arr2[j]) {

            if (k == 0 || merged[k-1] != arr1[i]) {
                merged[k++] = arr1[i];
            }
            i++;
        } else if (arr1[i] > arr2[j]) {
            if (k == 0 || merged[k-1] != arr2[j]) {
                merged[k++] = arr2[j];
            }
            j++;
        } else {
            if (k == 0 || merged[k-1] != arr1[i]) {
                merged[k++] = arr1[i];
            }
            i++;
            j++;
        }
    }

//Copy remaining elements from arr1
    while (i < n1) {
        if (k == 0 || merged[k-1] != arr1[i]) {
            merged[k++] = arr1[i];
        }
        i++;
    }

//Copy remaining elements from arr2
    while (j < n2) {
        if (k == 0 || merged[k-1] != arr2[j]) {
            merged[k++] = arr2[j];
        }
        j++;
    }

// Write merged array to output file
    for (int idx = 0; idx < k; idx++) {
        fprintf(output, "%.1f ", merged[idx]);
    }
    fprintf(output, "\n");

    fclose(output);

    printf("Merging complete! Check 'output.txt'.\n");
    return 0;
}
