#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LEN 1000

int main() {
// Open input and output files
    FILE *inFile = fopen("input.txt", "r");
    FILE *outFile = fopen("output.txt", "w");

// Check if files opened successfully
    if (!inFile || !outFile) {
        printf("Error opening files.\n");
        return 1;
    }

    char line[MAX_LINE_LEN];

// Read each line from input file
    while (fgets(line, sizeof(line), inFile)) {
        int seen[26] = {0};  
        char result[MAX_LINE_LEN];
        int idx = 0;

//Process each character in the line
        for (int i = 0; line[i] != '\0' && line[i] != '\n'; i++) {
            char ch = line[i];

//Check if character is an alphabet
            if (isalpha(ch)) {
                char lower = tolower(ch);
                if (!seen[lower - 'a']) {
                    seen[lower - 'a'] = 1;
                    result[idx++] = lower; 
                }
            } else {
                result[idx++] = ch;
            }
        }

        result[idx] = '\0';

// Write processed line to output file
        fprintf(outFile, "%s\n", result);
    }

// Close files
    fclose(inFile);
    fclose(outFile);

//Prints the completion message after duplicate letters are removed
    printf("Duplicate letters removed, output saved in output.txt\n");
    return 0;
}
