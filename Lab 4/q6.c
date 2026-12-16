#include <stdio.h>
#include <string.h>

void bubblesort(char arr[], int n) { // Bubble sort for characters
    int i, j;
    char temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) { 
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {

//Declaring variab;es
    FILE *infile, *outfile;
    char str[200];

//Opens input files checks for errors
    infile = fopen("input.txt1", "r"); 
    if (infile == NULL) {
        printf("Cannot open input.txt1 \n"); 
        return 1;
    }
    if (fgets(str, sizeof(str), infile) == NULL) { 
        printf("input.txt1 is empty or ERROR\n");
        fclose(infile);
        return 1;
    }
    fclose(infile);

    int len = strlen(str);
    if (str[len - 1] == '\n') { // Remove trailing newline if present
        str[len - 1] = '\0';
        len--;
    }

    bubblesort(str, len); // Sort the characters in the string

//Opens Output file and checks for errors
    outfile = fopen("output.txt1", "w"); 
    if (outfile == NULL) {
        printf("Cannot open output.txt1 \n"); 
        return 1;
    }
//Displays the sorted string
    fprintf(outfile, "%s", str); 
    fclose(outfile);

    printf("Sorted string written to output.txt1 \n");
    return 0;
}
