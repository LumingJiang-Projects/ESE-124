#include <stdio.h>

int main() {
    // Declaring variables
    char inputfile[100], outputfile[100];
    FILE *infile, *outfile;
    int cha, next;
    int wrote_on_line = 0;  // Flag to track if something was written on current line

    // Prompts User for input and output file names
    printf("Enter input file name: ");
    scanf("%99s", inputfile);
    printf("Enter output file name: ");
    scanf("%99s", outputfile);

    // Open input and output files and checks for errors
    infile = fopen(inputfile, "r");
    if (infile == NULL) {
        printf("Cannot open input file '%s'\n", inputfile);
        return 1;
    }

    outfile = fopen(outputfile, "w");
    if (outfile == NULL) {
        printf("Cannot open output file '%s'\n", outputfile);
        fclose(infile);
        return 1;
    }

    // Reads the input file character by character
    // Identifies operators and compound operators and writes to output file
    while ((cha = fgetc(infile)) != EOF) {
        if (cha == '+') {
            next = fgetc(infile);
            if (next == '+') {
                fprintf(outfile, "PLUS (INCREMENT)");
                wrote_on_line = 1;
            } else if (next == '=') {
                fprintf(outfile, "(ADD ASSIGN)");
                wrote_on_line = 1;
            } else {
                if (next != EOF) ungetc(next, infile);

            }
        } else if (cha == '-') {
            next = fgetc(infile);
            if (next == '-') {
                fprintf(outfile, "(DECREMENT)");
                wrote_on_line = 1;
            } else if (next == '=') {
                fprintf(outfile, " MINUSASSIGN");
                wrote_on_line = 1;
            } else {
                fprintf(outfile, "MINUS");
                wrote_on_line = 1;
                if (next != EOF) ungetc(next, infile);
            }
        } else if (cha == '*') {
            next = fgetc(infile);
            if (next == '=') {
                fprintf(outfile, " (MULTIPLY ASSIGN)");
                wrote_on_line = 1;
            } else {
                fprintf(outfile, "MULTIPLY");
                wrote_on_line = 1;
                if (next != EOF) ungetc(next, infile);
            }
        } else if (cha == '=') {
            next = fgetc(infile);
            if (next == '=') {
                fprintf(outfile, "ASSIGN (EQUAL)");
                wrote_on_line = 1;
            } else {
                if (next != EOF) ungetc(next, infile);
            }
        } else if (cha == '/') {
            fprintf(outfile, "DIVIDE");
            wrote_on_line = 1;
        } else if (cha == '%') {
            fprintf(outfile, "MODULUO");
            wrote_on_line = 1;
        } else if (cha == '@') {
            fprintf(outfile, "AT");
            wrote_on_line = 1;
        } else if (cha == '|') {
            fprintf(outfile, "BITWISE OR");
            wrote_on_line = 1;
        } else if (cha == '&') {
            next = fgetc(infile);
            if (next == '&') {
                fprintf(outfile, "BITWISE ANDBITWISE AND");
                wrote_on_line = 1;
            } else {
                fprintf(outfile, "BITWISE AND ");
                wrote_on_line = 1;
                if (next != EOF) ungetc(next, infile);
            }
        } else if (cha == '^') {
            fprintf(outfile, "BITWISE OR ");
            wrote_on_line = 1;
        } else if (cha == '.') {
            fprintf(outfile, "(DOT)");
            wrote_on_line = 1;
        } else if (cha == ',') {
            fprintf(outfile, "(COMMA)");
            wrote_on_line = 1;
        } else if (cha == ';') {
            fprintf(outfile, "(SEMICOLON)");
            wrote_on_line = 1;
        } else if (cha == ':') {
            fprintf(outfile, "(COLON)");
            wrote_on_line = 1;
        } else if (cha == '\n') {
            if (wrote_on_line) {
                fprintf(outfile, "\n");
                wrote_on_line = 0;
            }
            
        }
       
    }

    // If file ends and something was written on last line without newline, add newline
    if (wrote_on_line) {
        fprintf(outfile, "\n");
    }
//Prints after processing is complete
    printf("Operators & Compound Operators have been written to %s\n", outputfile);

    fclose(infile);
    fclose(outfile);

    return 0;
}
