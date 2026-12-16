#include <stdio.h>
#include <string.h>

int main() {
    char str[100];
    char pattern[] = "FRFR";
    int count = 0;
    int i, len_str, len_pat;

    // Read input string
    printf("Enter a string: ");
    scanf("%s", str);  // reads until whitespace

    len_str = strlen(str);
    len_pat = strlen(pattern);

    // Loop to check for overlapping occurrences
    for (i = 0; i <= len_str - len_pat; i++) {
        if (strncmp(&str[i], pattern, len_pat) == 0) {
            count++;
        }
    }

    // Output in required format
    printf("%s has %d occurrences of string %s.\n", str, count, pattern);

    return 0;
}
