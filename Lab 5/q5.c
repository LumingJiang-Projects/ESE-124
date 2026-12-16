#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100

//Check if character is vowel
int is_vowel(char c, int pos) {
    c = tolower(c);
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') return 1;
    if (c == 'y' && pos != 0) return 1;  // 'y' is vowel if not at the start
    return 0;
}

//Capitalize first letter, lowercase the rest
void fix_capitalization(char *word, int was_capitalized) {
    if (was_capitalized) {
        word[0] = toupper(word[0]);
        for (int i = 1; word[i]; i++) {
            word[i] = tolower(word[i]);
        }
    }
}

//Function to encode a word into Pig Latin
void encode_piglatin(const char *word, char *result) {
    int len = strlen(word);
    int was_capitalized = isupper(word[0]);

    char lower_word[MAX_WORD_LEN];
    for (int i = 0; i < len; i++) {
        lower_word[i] = tolower(word[i]);
    }
    lower_word[len] = '\0';

//If first letter is a vowel → add "way"
    if (is_vowel(lower_word[0], 0)) {
        strcpy(result, lower_word);
        strcat(result, "way");
    }
//Else, move consonants to end and add "ay"
    else {
        int first_vowel_index = -1;
        for (int i = 0; i < len; i++) {
            if (is_vowel(lower_word[i], i)) {
                first_vowel_index = i;
                break;
            }
        }

        if (first_vowel_index == -1) {
//No vowel found → treat whole word as consonant
            strcpy(result, lower_word);
            strcat(result, "ay");
        } else {
// Move leading consonants to the end
            strcpy(result, &lower_word[first_vowel_index]);
            strncat(result, lower_word, first_vowel_index);
            strcat(result, "ay");
        }
    }

    fix_capitalization(result, was_capitalized);
}

int main() {
//Open input and output files
    FILE *in = fopen("input.txt", "r");
    FILE *out = fopen("output.txt", "w");

//Check if files opened successfully
    if (!in || !out) {
        printf("Error: Could not open input or output file.\n");
        return 1;
    }

    char line[1024];           
    char piglatin[MAX_WORD_LEN];

// Read the input file line by line
    while (fgets(line, sizeof(line), in)) {
        char *word = strtok(line, " \t\n");

// Process each word into Pig Latin and write to output file
        while (word != NULL) {
            encode_piglatin(word, piglatin);
            fprintf(out, "%s ", piglatin);  
            word = strtok(NULL, " \t\n");
        }

        fprintf(out, "\n");  // Write newline after each input line
    }

// Close files
    fclose(in);
    fclose(out);

//Displays message after encoding is completed
    printf("Encoding complete! Check 'output.txt'.\n");
    return 0;
}
