#include <stdio.h>

int main() {
//Declaring Variables
    int num, prev;
    int posC = 0, negC = 0, zeroC = 0; //Variables for the Positive/Negative/Zero counter
    int FirstInt = 1;

    while (1) {
//Prompts the User to Enter numbers
        printf("Enter a number: ");
        scanf("%d", &num);

        // Update counter based on User Input
        if (num > 0) {
            posC++;
        } else if (num < 0) {
            negC++;
        } else {
            zeroC++;
        }

//Updates print after every inputted number
        printf("Positive Count: %d, Negative Count: %d, Zero Count: %d\n", posC, negC, zeroC);

//If the same numebr were inputted twice the program will end
        if (!FirstInt && num == prev) {
            break;
        }

        prev = num;
        FirstInt = 0;
    }

    return 0;
}