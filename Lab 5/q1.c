#include <stdio.h>
#include <string.h>

//Maximum number of lines, words, and word length
#define MAX_LINES 10
#define MAX_WORDS 10
#define MAX_WORD_LENGTH 32

char text[MAX_LINES][MAX_WORDS][MAX_WORD_LENGTH + 1];

//Declaring vairables 
int wordsPerLine[MAX_LINES];
int lineCount = 0;

//Function to print the current text
void printText() {
    for (int i = 0; i < lineCount; i++) {
        for (int j = 0; j < wordsPerLine[i]; j++) {
            printf("%s", text[i][j]);
            if (j < wordsPerLine[i] - 1) printf(" ");
        }
        printf("\n");
    }
}

//Reads the content from the input file 
void readInputFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening input file.\n"); //If file cannot be opened
        return;
    }

//Reads each line and splits it into words
    char line[512];
    while (fgets(line, sizeof(line), file) && lineCount < MAX_LINES) {
        line[strcspn(line, "\n")] = '\0'; //Removing newline character

//Tokenizing the line into words
        int wordCount = 0;
        char *token = strtok(line, " ");

//Storing each word in the text array
        while (token != NULL && wordCount < MAX_WORDS) {
            strncpy(text[lineCount][wordCount], token, MAX_WORD_LENGTH);
            text[lineCount][wordCount][MAX_WORD_LENGTH] = '\0';
            wordCount++;
            token = strtok(NULL, " ");
        }
        wordsPerLine[lineCount] = wordCount;
        lineCount++;
    }
    fclose(file);
}

//Function to shift lines down when inserting a new line
void shiftLinesDown(int index) {
    if (lineCount == MAX_LINES) {
        printf("Cannot insert: max lines reached.\n");
        return;
    }
//Shifting lines down to make space for new line
    for (int i = lineCount; i > index; i--) {
        wordsPerLine[i] = wordsPerLine[i - 1];
        for (int j = 0; j < wordsPerLine[i]; j++) {
            strcpy(text[i][j], text[i - 1][j]);
        }
    }
    lineCount++;
}
//Function to insert a new line after line m
void insertLine(int m) {
    if (m < 0 || m > lineCount || lineCount == MAX_LINES) {
        printf("Invalid line number or no space to insert.\n");
        return;
    }

    shiftLinesDown(m);

//Reading the new line to insert
    printf("Enter new line to insert after line %d:\n", m);
    char input[512];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

//Tokenizing and storing the new line
    int wordCount = 0;
    char *token = strtok(input, " ");
    while (token != NULL && wordCount < MAX_WORDS) {
        strncpy(text[m][wordCount], token, MAX_WORD_LENGTH);
        text[m][wordCount][MAX_WORD_LENGTH] = '\0';
        wordCount++;
        token = strtok(NULL, " ");
    }
    wordsPerLine[m] = wordCount;
}

//Function to shift lines up when deleting a line
void shiftLinesUp(int index) {
    for (int i = index; i < lineCount - 1; i++) {
        wordsPerLine[i] = wordsPerLine[i + 1];
        for (int j = 0; j < wordsPerLine[i]; j++) {
            strcpy(text[i][j], text[i + 1][j]);
        }
    }
    lineCount--;
}

//Function to delete line m
void deleteLine(int m) {
    if (m < 1 || m > lineCount) {
        printf("Invalid line number.\n");
        return;
    }
    shiftLinesUp(m - 1);
}
//Function to append a new line at the end
void appendLine() {
    if (lineCount == MAX_LINES) {
        printf("Cannot append: max lines reached.\n");
        return;
    }

//Reading the new line to append
    printf("Enter new line to append:\n");
    char input[512];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

//Tokenizing and storing the new line
    int wordCount = 0;
    char *token = strtok(input, " ");
    while (token != NULL && wordCount < MAX_WORDS) {
//string copying each word into the text array
        strncpy(text[lineCount][wordCount], token, MAX_WORD_LENGTH);
        text[lineCount][wordCount][MAX_WORD_LENGTH] = '\0';
        wordCount++;
        token = strtok(NULL, " ");
    }
    wordsPerLine[lineCount] = wordCount;
    lineCount++;
}

//Function to save the current text to an output file
void saveToFile(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening output file.\n");
        return;
    }

//Writing each line to the file
    for (int i = 0; i < lineCount; i++) {
        for (int j = 0; j < wordsPerLine[i]; j++) {
            fprintf(file, "%s", text[i][j]);
            if (j < wordsPerLine[i] - 1) fprintf(file, " ");
        }
        fprintf(file, "\n");
    }

    fclose(file);
}


int main() {
    readInputFile("input.txt");
//Declaring variables 
    char command[20];
    int lineNumber;

    while (1) {
//Displaying current text
        printf("\nCurrent Text:\n");
        printText();

//Displaying command options
        printf("\nCommands:\n");
        printf("I m : Insert new line after line m\n");
        printf("D m : Delete line m\n");
        printf("A   : Append new line\n");
        printf("E   : End editing\n");

        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);

//If statemnents to handle each command
        if (command[0] == 'I' || command[0] == 'i') {
            if (sscanf(command + 1, "%d", &lineNumber) == 1)
                insertLine(lineNumber);
            else
                printf("Invalid insert command.\n");
        }
        else if (command[0] == 'D' || command[0] == 'd') {
            if (sscanf(command + 1, "%d", &lineNumber) == 1)
                deleteLine(lineNumber);
            else
                printf("Invalid delete command.\n");
        }
        else if (command[0] == 'A' || command[0] == 'a') {
            appendLine();
        }
        else if (command[0] == 'E' || command[0] == 'e') {
            saveToFile("output.txt");
            printf("Editing ended. Changes saved to output.txt\n");
            break;
        }
        else {
//Handling invalid commands
            printf("Invalid command.\n");
        }
    }

    return 0;
}
