#include <stdio.h>
#include <ctype.h>  // for isalpha() function

// Function prototype
int isSparse(char *ptr);

int main() {
    char str[16];  // 15 characters + 1 for '\0' (null terminator)
    FILE *fp;

    // Open input file for reading and check for erros 
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read string from file (up to 15 characters)
    fscanf(fp, "%15s", str);
    fclose(fp);

    printf("Input file: %s\n", str);

    // Check if the string is sparse
    if (isSparse(str))
        printf("This is a sparse string\n");
    else
        printf("This is not a sparse string\n");

    return 0;
}

// Function to check if the string is sparse using pointer arithmetic
int isSparse(char *ptr) {
    int letterCount = 0, nonLetterCount = 0;

    // Traverse the array using pointer arithmetic
    while (*ptr != '\0') {
        if (isalpha(*ptr))  // check if it's a letter (A-Z or a-z)
            letterCount++;
        else
            nonLetterCount++;
        ptr++;  // move pointer to next character
    }

    // Sparse condition: letters >= 2 × non-letters
    if (letterCount >= 2 * nonLetterCount)
        return 1;  // true
    else
        return 0;  // false
}
