#include <stdio.h> // For standard I/O functions
#include <stdlib.h> // For file operations
#include <string.h> // For strlen() and strcmp()
#include <ctype.h> // For tolower() and isalpha()

#define MAX_WORD_LEN 100 

int main() {
// Variable declarations
    FILE *inFile, *outFile;
    char word[MAX_WORD_LEN];
    char display[MAX_WORD_LEN]; 
    char guess;
    int maxTries, triesLeft;
    int length, correctGuesses = 0;
    int guessed[26] = {0}; 

// Open files
    inFile = fopen("input.txt", "r");
    outFile = fopen("output.txt", "w");

//Check if files opened successfully
    if (inFile == NULL || outFile == NULL) {
        printf("Error opening input or output file.\n");
        return 1;
    }

 // Read the word from input file
    fgets(word, MAX_WORD_LEN, inFile);
    fclose(inFile);
    word[strcspn(word, "\n")] = 0; 
    length = strlen(word);

//Prompt users for number of tries
    printf("Number of tries: ");
    fprintf(outFile, "Number of tries: ");
    scanf("%d", &maxTries);
    fprintf(outFile, "%d\n", maxTries);

    triesLeft = maxTries;

//Initialize display with underscores
    for (int i = 0; i < length; i++) {
        display[i] = '_';
    }
    display[length] = '\0';

// Print initial underscores to console and file
    for (int i = 0; i < length; i++) {
        printf("_");
        fprintf(outFile, "_");
    }
    printf("\n");
    fprintf(outFile, "\n");

//Loop until word is guessed or tries run out
    while (triesLeft > 0 && correctGuesses < length) {
// Prompts user for letter input 
        printf("letter: ");

// Read letter input from user
        scanf(" %c", &guess);
        guess = tolower(guess);

        // Write letter prompt and letter to file
        fprintf(outFile, "letter: %c\n", guess);


        if (!isalpha(guess)) {
            continue;
        }

// Check if letter has already been guessed
        if (guessed[guess - 'a']) {
            printf("You've guessed this letter already!\n");
            fprintf(outFile, "You've guessed this letter already!\n");
            continue;
        }

        guessed[guess - 'a'] = 1;

//Check if guessed letter is in the word
        int found = 0;
        for (int i = 0; i < length; i++) {
            if (tolower(word[i]) == guess && display[i] == '_') {
                display[i] = word[i]; // Preserve original case
                correctGuesses++;
                found = 1;
            }
        }

//Print updated display to console and file
        for (int i = 0; i < length; i++) {
            printf("%c", display[i]);
            fprintf(outFile, "%c", display[i]);
        }
        printf("\n");
        fprintf(outFile, "\n");

//If guess was incorrect, decrement tries left and inform user
        if (!found) {
            triesLeft--;
            if (triesLeft > 0) {
                printf("You have %d tries left!\n", triesLeft);
                fprintf(outFile, "You have %d tries left!\n", triesLeft);
            }
        }
    }

// Print final result to console and file   
    if (correctGuesses == length) {
        printf("You guessed the correct word!\n");
        fprintf(outFile, "You guessed the correct word!\n");
    } else {
        printf("You've run out of tries!\n");
        fprintf(outFile, "You've run out of tries!\n");
    }

    fclose(outFile);
    return 0;
}
