#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
//Declaring variables
    FILE *inputFile, *outputFile;
    char command[20];
    float x = 0, y = 0;
    float value;

//Open input and output files
    inputFile = fopen("input.txt", "r");
    outputFile = fopen("output.txt", "w");

    if (inputFile == NULL || outputFile == NULL) {
        return 1;
    }

//Read and process each command from input file
    while (fscanf(inputFile, "%s", command) != EOF) {
        if (strcmp(command, "INITIAL") == 0) {
            fscanf(inputFile, "%f %f", &x, &y);
        } else if (strcmp(command, "UP") == 0) {
            fscanf(inputFile, "%f", &value);
            y += value;
        } else if (strcmp(command, "DOWN") == 0) {
            fscanf(inputFile, "%f", &value);
            y -= value;
        } else if (strcmp(command, "LEFT") == 0) {
            fscanf(inputFile, "%f", &value);
            x -= value;
        } else if (strcmp(command, "RIGHT") == 0) {
            fscanf(inputFile, "%f", &value);
            x += value;
        }

// Write current position to output file
        fprintf(outputFile, "Position: %.2f %.2f\n", x, y);
    }

//Close files
    fclose(inputFile);
    fclose(outputFile);

    printf("Position Updated In Output.txt!\n");
   
    return 0;
}
