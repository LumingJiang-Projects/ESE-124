#include <stdio.h>
#include <ctype.h>

int main() {
    // Declaring variables
    char inputfile[100], outputfile[100];
    FILE *infile, *outfile;
    char cha;
    char word[100];
    int i;
    int StartLine = 1;       
    int Spaces = 0;  

    // Prompt user for input and output file names 
    printf("Enter input file name: ");
    scanf("%s", inputfile);

    printf("Enter output file name: ");
    scanf("%s", outputfile);

    // Open input file for reading and checks for errors
    infile = fopen(inputfile, "r");
    if (infile == NULL) {
        printf("Cannot open file \"%s\"\n", inputfile);
        return 1;
    }

    // Open output file for writing and check for erros
    outfile = fopen(outputfile, "w");
    if (outfile == NULL) {
        fclose(infile);
        printf("Cannot open file \"%s\"\n", outputfile);
        return 1;
    }

    // Read the input file character by character 
    while ((cha = fgetc(infile)) != EOF) {
        // Check if the character is a valid identifier starting character
        if (isalpha(cha) || cha == '_') {
            i = 0;
            word[i++] = cha;

            // Read the rest of the identifier while it's alphanumeric or underscore
            while ((cha = fgetc(infile)) != EOF && (isalnum(cha) || cha == '_')) {
                if (i < 99) {
                    word[i++] = cha;
                }
            }

            word[i] = '\0'; 

            // Convert word to uppercase
            for (int j = 0; word[j] != '\0'; j++) {
                word[j] = toupper(word[j]);
            }

            // If we were at the start of the line and there was space before, skip it
            if (!StartLine && Spaces) {
                fprintf(outfile, " ");
            }

            fprintf(outfile, "%s", word);
            StartLine = 0;
            Spaces = 0;

            // Put back non-identifier character into the stream 
            if (cha != EOF && !(isalnum(cha) || cha == '_')) {
                ungetc(cha, infile);
            }

        } else if (cha == '\n') {
            fprintf(outfile, "\n");
            StartLine = 1;
            Spaces = 0;
        } else if (cha == ' ') {
            // Only allow one space between words, and none at start of line
            if (!StartLine && !Spaces) {
                Spaces = 1;
            }
        }
        // Ignore other characters
    }

    printf("Formatted Identifiers have been written to %s\n", outputfile);

    fclose(infile);
    fclose(outfile);

    return 0;
}
