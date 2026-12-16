#include <stdio.h>
#include <string.h>

int main() {
    char str[100];  // buffer for input string

    //Prompts the user to enter a string and reads it 
    printf("Enter a string: ");
    scanf("%s", str);

    int len = strlen(str);  // find the length of the string

    // Loop until only one character remains
    for (int i = 0; i < len; i++) {
        printf("%s\n", str + i);  // print the substring starting from index i
    }

    return 0;
}
