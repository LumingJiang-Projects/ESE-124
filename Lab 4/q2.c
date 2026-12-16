#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main() {
//Declaring variables    
    char inputfile[100], outputfile[100]; // Arrays to store file names
    FILE *infile, *outfile;
    char line[1024];
    char word[100];
    int i, j, k;

//Prompts user for input and output file names
    printf("Enter input file name: ");
    scanf("%s", inputfile);

    printf("Enter output file name: ");
    scanf("%s", outputfile);

//Open input file for reading
    infile = fopen(inputfile, "r");
    if (infile == NULL) {
        printf("Cannot open file \"%s\"\n", inputfile);
        return 1;
    }

//Output file for writing
    outfile = fopen(outputfile, "w");
    if (outfile == NULL) {
        printf("Cannot open file \"%s\"\n", outputfile);
        fclose(infile);
        return 1;
    }

//Reads each line from the input file 
    while (fgets(line, sizeof(line), infile) != NULL) {
        i = 0;
        while (line[i] != '\0') {

// Skip non-identifier starting characters
            if (isalpha(line[i]) || line[i] == '_') {
                j = 0;
                word[j++] = line[i++];
// Continue while it's alphanumeric or underscore
                while (isalnum(line[i]) || line[i] == '_') {
                    if (j < sizeof(word) - 1) {
                        word[j++] = line[i++];
                    } else {
                        i++;
                    }
                }
                word[j] = '\0';
                fprintf(outfile, "%s", word);
                if (line[i] != '\n' && line[i] != '\0') {
                    fprintf(outfile, " ");
                }
            } else if (line[i] == '\n') {
                fprintf(outfile, "\n");
                i++;
            } else {
// Skip other characters (spaces, punctuation, etc.)
                i++;
            }
        }
        // If line did not end with \n (e.g., last line), add it
        if (line[strlen(line) - 1] != '\n') {
            fprintf(outfile, "\n");
        }
    }

    printf("Formatted identifiers written to %s\n", outputfile);

    fclose(infile);
    fclose(outfile);

    return 0;
}


