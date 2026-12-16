#include <stdio.h>

int main() {
    
    // Creates an variable number input and stores non integer character input 
    int num;
    int evensum = 0;
    int oddsum = 0;
    char ch;

    printf("Enter integers (press # to stop):\n");

    //Infinite loop until "#" is pressed and checks whether the number is even or odd
    while (1) {
        if (scanf("%d", &num) == 1) {
            if (num % 2 == 0) {
                evensum += num;
            } else {
                oddsum += num;
            }
        } else { 
            //Reads the character instead if an integer can't be read
            scanf("%c", &ch);
            
            if (ch == '#') {
                //Exits loop if "#" is pressd
                break; 
            } else if (ch == '\n' || ch == ' ') {
                continue;
            } else {
                //If unrecognizable is typed sentence below will display
                printf("please enter integers or '#' to quit.\n");
            }
        }
    }

    //Outputs the result at the end once the loop ends
    printf("Sum of even numbers: %d\n", evensum);
    printf("Sum of odd numbers: %d\n", oddsum);

    return 0;
}
//==============================================================================
// Summary:
// Final grade: 100
//==============================================================================
