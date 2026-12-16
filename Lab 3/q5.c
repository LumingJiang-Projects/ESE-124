#include <stdio.h>
#include <ctype.h>  

//Declaring variable
int checkVowelOrConsonant(char c);

//Check whether a character is vowel or consonant or its not a alphabet
int checkVowelOrConsonant(char c) {
    c = tolower(c); 

//Conditional statement to check what the inputted letter is 
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
        return 1; // vowel
    } else if ((c >= 'a' && c <= 'z')) {
        return 0; // consonant
    } else {
        return -1; // not a letter
    }
}

int main() {
//Declaring variable
    char ch;

//Prompts the User to enter a character
    while (1) {
        printf("Please enter a character: ");
        scanf(" %c", &ch); 

//The program will terminate once "#" is entered
        if (ch == '#') {
            break;  
        }

//Based on result 1 , 0 , or -1 it identifies whether its a vowel consonant or invalid inoput
        int result = checkVowelOrConsonant(ch);
        if (result == 1) {
            printf("Character %c is a vowel.\n", ch);
        } else if (result == 0) {
            printf("Character %c is a consonant.\n", ch);
        } else {
            printf("Character %c is not an alphabet letter.\n", ch);
        }
    }

    return 0;
}
