#include <stdio.h>

#define SIZE 3   // Fixed 3x3 matrix for simplicity

int main() {
// File pointers
    FILE *infile, *outfile;
    float A[SIZE][SIZE], transpose[SIZE][SIZE], result[SIZE][SIZE];
    float sumUpper = 0;
    int i, j;

// Open files and check for errors
    infile = fopen("input.txt", "r");
    outfile = fopen("output.txt", "w");
// Error handling for file operations
    if (infile == NULL || outfile == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

// Read matrix from file
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            fscanf(infile, "%f", &A[i][j]);
        }
    }

// Display original matrix
    fprintf(outfile, "2D matrix from input file:\n--------------------\n");
    printf("2D matrix from input file:\n--------------------\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            fprintf(outfile, "%.2f ", A[i][j]);
            printf("%.2f ", A[i][j]);
        }
        fprintf(outfile, "\n");
        printf("\n");
    }

    // Upper Triangular
    fprintf(outfile, "\nUpper Triangular Matrix:\n--------------------\n");
    printf("\nUpper Triangular Matrix:\n--------------------\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (i <= j) {
                fprintf(outfile, "%.1f ", A[i][j]);// Print upper triangular element
                printf("%.1f ", A[i][j]);// Print upper triangular element
                sumUpper += A[i][j];// Sum calculation
            } else {
                fprintf(outfile, "0 ");
                printf("0 ");
            }
        }
        fprintf(outfile, "\n");
        printf("\n");
    }

// Sum of upper triangular
    fprintf(outfile, "Sum of upper triangular = %.2f\n", sumUpper);
    printf("Sum of upper triangular = %.2f\n", sumUpper);

// Sum of each row
    for (i = 0; i < SIZE; i++) {
        float rowSum = 0;
        for (j = 0; j < SIZE; j++)
            rowSum += A[i][j];// Row sum calculation
        fprintf(outfile, "Sum of %d row = %.1f\n", i + 1, rowSum);
        printf("Sum of %d row = %.1f\n", i + 1, rowSum);
    }

// Swap rows 2 and 3 (to match your expected output)
    int m = 1, n = 2; // 0-based: swap row index 1 and 2
    fprintf(outfile, "\nSwapping rows %d and %d...\n--------------------\n", m + 1, n + 1);
    printf("\nSwapping rows %d and %d...\n--------------------\n", m + 1, n + 1);

    for (j = 0; j < SIZE; j++) {
        float temp = A[m][j];// Swap logic
        A[m][j] = A[n][j];
        A[n][j] = temp;
    }

    // Print swapped matrix
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            fprintf(outfile, "%.2f ", A[i][j]);
            printf("%.2f ", A[i][j]);
        }
        fprintf(outfile, "\n");
        printf("\n");
    }

    // Transpose
    fprintf(outfile, "\nTranspose Matrix:\n--------------------\n");
    printf("\nTranspose Matrix:\n--------------------\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            transpose[i][j] = A[j][i]; // Transpose logic
            fprintf(outfile, "%.2f ", transpose[i][j]);
            printf("%.2f ", transpose[i][j]);
        }
        fprintf(outfile, "\n");
        printf("\n");
    }

    // Multiply A * A(T)
    fprintf(outfile, "\nMatrix multiplication A * A(T):\n--------------------\n");
    printf("\nMatrix multiplication A * A(T):\n--------------------\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            result[i][j] = 0;
            for (int k = 0; k < SIZE; k++) {
                result[i][j] += A[i][k] * transpose[k][j]; // Matrix multiplication logic
            }
            fprintf(outfile, "%.2f ", result[i][j]);
            printf("%.2f ", result[i][j]);
        }
        fprintf(outfile, "\n");
        printf("\n");
    }
// Close files
    fclose(infile);
    fclose(outfile);
    printf("\nResults written to output.txt successfully!\n");

    return 0;
}
