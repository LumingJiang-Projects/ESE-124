#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Check if character can start an identifier
int is_ident_start(int c){
    return (isalpha(c) || c == '_');
}

// Check if character can be part of an identifier
int is_ident_part(int c){
    return (isalnum(c) || c == '_');
}

// Convert a string to uppercase in place
void str_toupper(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

int main() {
//Declaring variables
    char inputfile[100], outputfile[100];
    FILE *infile, *outfile;
    char cha, next;
    char word[100];
    int i;

//Prompt user for input and output file names
    printf("Enter input file name: ");
    scanf("%s", inputfile);
    printf("Enter output file name: ");
    scanf("%s", outputfile);

//Open input and output files and checks for errors
    infile = fopen(inputfile, "r");
    if (infile == NULL){
        printf("Cannot open input file '%s'\n", inputfile);
        return 1;
    }
    outfile = fopen(outputfile, "w");
    if (outfile == NULL) {
        printf("Cannot open output file '%s'\n", outputfile);
        fclose(infile);
        return 1;
    }

//Read the input file character by character
//Identify operators and compound operators and write to output file
    while ((cha = fgetc(infile)) != EOF) {
        if (is_ident_start(cha)) {
            i = 0;
            word[i++] = cha;
            while ((next = fgetc(infile)), is_ident_part(next) && i < 99) {
                word[i++] = next;
            }
            word[i] = '\0';

            str_toupper(word);  // Convert identifier to uppercase

            fprintf(outfile, "%s ", word);
            if (next != EOF) ungetc(next, infile);
            continue;
        }
// Handle operators and compound operators
        if (cha == '+') {
            next = fgetc(infile);
            if (next == '+') {
                fprintf(outfile, "(INCREMENT)");
            } else if (next == '=') {
                fprintf(outfile, "(ADD ASSIGN) ");
            } else {
                fprintf(outfile, "PLUS ");
                if (next != EOF) ungetc(next, infile);
            }
        } else if (cha == '-') {
            next = fgetc(infile);
            if (next == '-') {
                fprintf(outfile, "(DECREMENT)");
            } else {
                fprintf(outfile, "MINUS");
                if (next != EOF) ungetc(next, infile);
            }
        } else if (cha == '*') {
            next = fgetc(infile);
            if (next == '=') {
                fprintf(outfile, "(MULTIPLY ASSIGN) ");
            } else {
                fprintf(outfile, "MULTIPLY ");
                if (next != EOF) ungetc(next, infile);
            }
        } else if (cha == '=') {
            next = fgetc(infile);
            if (next == '=') {
                fprintf(outfile, "(EQUAL) ");
            } else {
                fprintf(outfile, "ASSIGN ");
                if (next != EOF) ungetc(next, infile);
            }
        } else if (cha == '/') {
            fprintf(outfile, "DIVIDE ");
        } else if (cha == '%') {
            fprintf(outfile, "MODULUO ");
        } else if (cha == '@') {
            fprintf(outfile, "AT ");
        } else if (cha == '&') {
            fprintf(outfile, "BITWISE AND ");
        } else if (cha == '^') {
            fprintf(outfile, "BITWISE OR ");
        } else if (cha == '.') {
            fprintf(outfile, "(DOT) ");
        } else if (cha == ',') {
            fprintf(outfile, "(COMMA) ");
        } else if (cha == ';') {
            fprintf(outfile, "(SEMICOLON) ");
        } else if (cha == ':') {
            fprintf(outfile, "(COLON) ");
        } else if (cha == '\n') {
            fprintf(outfile, "\n");
        }
    }
//Prints after processing is complete
    printf("Operators have been written to %s\n", outputfile);
    fclose(infile);
    fclose(outfile);

    return 0;
}
