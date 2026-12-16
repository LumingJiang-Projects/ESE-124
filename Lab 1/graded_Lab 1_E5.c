#include <stdio.h>
#include <ctype.h>

int main() {
    // Variable to store users character input 
    char ch;

    //Asks User to input a character
    printf("Enter a character: ");
    scanf(" %c", &ch); 

    // Check if the input is an alphabetic character
    if (isalpha(ch)) {
        
        char lower = tolower(ch);

        // Check if the character is a vowel
        if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u') {
            printf("'%c' is a vowel.\n", ch);
        } else {
            printf("'%c' is a consonant.\n", ch);
        }
    } else {
        printf("'%c' is not an alphabetic character.\n", ch);
    }

  // Prints the ASCII value of the entered character
    printf("ASCII value of '%c' is: %d\n", ch, ch);

    return 0;
}
//==============================================================================
// Summary:
// Final grade: 100
//==============================================================================
