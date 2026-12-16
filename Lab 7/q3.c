#include <stdio.h>

int main() {
    int total = 0;
    char input;
    int n, d, c, b, r, p;

//Prompts user for input and displays instructions on console 
    printf("Vending Machine (Product = 15 cents)\n");
    printf("Enter coin or cancel:\n");
    printf("n = nickel (5¢), d = dime (10¢), x = invalid coin, c = cancel, q = quit\n\n");

    while (1) {
// Reset output signals
        n = d = c = b = r = p = 0;
// Prompts users for input
        printf("Insert coin or command: ");
        scanf(" %c", &input);

    
        if (input == 'q') {
            printf("Exiting vending machine.\n");
            break;
        }

        // Handle inputs based on FSM design 
        if (input == 'n') {
            n = 1;
            total += 5;
            printf("Nickel inserted (5¢). Total = %d¢\n", total);
        } 
        else if (input == 'd') {
            d = 1;
            total += 10;
            printf("Dime inserted (10¢). Total = %d¢\n", total);
        } 
        else if (input == 'c') {
            c = 1;
            r = 1;
            printf("Cancel pressed. Returning %d¢\n", total);
            total = 0;
        } 
        else if (input == 'x') {
            b = 1;
            printf("Invalid coin detected! Coin returned.\n");
        } 
        else {
            printf("Invalid input! Use n, d, c, x, or q.\n");
            continue;
        }

        // FSM Logic where product is delivered or change is returned
        if (total == 15) {
            p = 1;
            printf("Product delivered! (p = %d)\n", p);
            total = 0; // Reset after delivery
        } 
        else if (total > 15) {
            p = 1;
            r = 1;
            printf("Product delivered! (p = %d) Returning extra %d¢ (r = %d)\n", p, total - 15, r);
            total = 0; // Reset after overpayment
        }

        // Display FSM state outputs
        printf("FSM Outputs -> b=%d, r=%d, p=%d\n", b, r, p);
        printf("----------------------------\n");
    }

    return 0;
}
