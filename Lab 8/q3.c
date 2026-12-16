#include <stdio.h>

int main() {
    int input;          // Current input bit
    int state = 0;      // FSM current state
    int output;         // Output bit (0 or 1)

    // Example input sequence
    int seq[] = {1, 0, 1, 0, 1, 0};
    int n = sizeof(seq) / sizeof(seq[0]);

// Print input and output sequences
    printf("Input : ");
    for (int i = 0; i < n; i++)
        printf("%d ", seq[i]);
    printf("\nOutput: ");

    for (int i = 0; i < n; i++) {
        input = seq[i];
        output = 0;  // Default output is 0

        switch (state) {
            case 0: // Start state
                if (input == 1)
                    state = 1; // possible start of 1010
                else
                    state = 4; // possible start of 0110
                break;

            case 1: // matched '1'
                if (input == 0)
                    state = 2; // got "10"
                else
                    state = 1; // stay in 1
                break;

            case 2: // matched '10'
                if (input == 1)
                    state = 3; // got "101"
                else
                    state = 4; // maybe start of "0"
                break;

            case 3: // matched '101'
                if (input == 0) {
                    output = 1;  // found 1010!
                    state = 2;   // overlap -> last "10"
                } else {
                    state = 1;   // got '1011' -> maybe new start "1"
                }
                break;

            case 4: // matched '0'
                if (input == 1)
                    state = 5; // got "01"
                else
                    state = 4; // stay in "0"
                break;

            case 5: // matched '01'
                if (input == 1)
                    state = 6; // got "011"
                else
                    state = 4; // maybe new start "0"
                break;

            case 6: // matched '011'
                if (input == 0) {
                    output = 1; // found 0110!
                    state = 4;  // overlap -> last "0"
                } else {
                    state = 5;  // got "0111" -> last "01"
                }
                break;

            default:
                state = 0;
                break;
        }

// Print the output for the current input
        printf("%d ", output);
    }

    printf("\n");
    return 0;
}
