#include <stdio.h>

int main() { 

    // Declaring variables 
    char inputfile[100], outputfile[100]; // Arrays to store file names
    FILE *infile, *outfile; // File pointers
    int cha, next;  // Use int for fgetc
    int wrote_on_line = 0; // Track if anything written on the current line

    // Prompts user for input and output file names 
    printf("Enter input file name: "); 
    scanf("%s", inputfile);
    printf("Enter output file name: "); 
    scanf("%s", outputfile);

    // Open input file in read mode and checks for errors
    infile = fopen(inputfile, "r"); 
    if (infile == NULL) {
        printf("Cannot open file '%s'\n", inputfile); 
        return 1;
    }

    // Open output file in write mode and checks for errors
    outfile = fopen(outputfile, "w"); 
    if (outfile == NULL) {
        printf("Cannot open file '%s'\n", outputfile); 
        fclose(infile);
        return 1;
    }

    // While loop to read each character from the input file 
    while ((cha = fgetc(infile)) != EOF) {
        switch (cha) {
            case '+':
                next = fgetc(infile);
                if (next == '+') {
                    fprintf(outfile, "PLUSPLUS ");
                    wrote_on_line = 1;
                } else {
                    fprintf(outfile, "PLUS ");
                    wrote_on_line = 1;
                    if (next != EOF) ungetc(next, infile);
                }
                break;
            case '-':
                next = fgetc(infile);
                if (next == '-') {
                    fprintf(outfile, "MINUSMINUS ");
                    wrote_on_line = 1;
                } else {
                    fprintf(outfile, "MINUS ");
                    wrote_on_line = 1;
                    if (next != EOF) ungetc(next, infile);
                }
                break;
            case '*':
                fprintf(outfile, "MULTIPLY ");
                wrote_on_line = 1;
                break;
            case '/':
                fprintf(outfile, "DIVIDE ");
                wrote_on_line = 1;
                break;
            case '%':
                fprintf(outfile, "MODULO ");
                wrote_on_line = 1;
                break;
            case '@':
                fprintf(outfile, "AT ");
                wrote_on_line = 1;
                break;
            case '&':
                next = fgetc(infile);
                if (next == '&') {
                    fprintf(outfile, "BITWISE ANDBITWISE AND ");
                    wrote_on_line = 1;
                } else {
                    fprintf(outfile, "BITWISE AND ");
                    wrote_on_line = 1;
                    if (next != EOF) ungetc(next, infile);
                }
                break;
            case '^':
                fprintf(outfile, "BITWISE OR ");
                wrote_on_line = 1;
                break;
            case '\n': // Add newlines only if something was written on the line
                if (wrote_on_line) {
                    fprintf(outfile, "\n");
                    wrote_on_line = 0;
                }
// If nothing was written, don't write a blank line
                break;
            default:
             
                break;
        }
    }


    if (wrote_on_line) {
        fprintf(outfile, "\n");
    }

    printf("Operators have been written to %s\n\n", outputfile);

    fclose(infile);
    fclose(outfile); 

    return 0;
}
