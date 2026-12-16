#include <stdio.h>
#include <math.h>

int main() {
    double x, a;

//Prompts the user to enter a value for x
    printf("Please enter a value for x: ");
    scanf("%lf", &x);

//Ensure x is within the (-1,1) range
    if (x <= -1 || x >= 1) {
        printf("Invalid input. x must be between -1 and 1.\n");
        return 1;
    }
//Prompts the user to enter a precision value for a
    printf("Please enter a precision value for a: ");
    scanf("%lf", &a);

//Declaring Variables with initial condition
    double total = 1.0;   
    double term = 1.0;   
    int n = 0;

    printf("\nTaylor Series 1 / (1 - x) %dth Order Sum = %.6f.\n", n, total);

//Calculate 1st term before entering the loop
    n++;
    term *= x;
    total += term;
    printf("Taylor Series 1 / (1 - x) %dth Order Sum = %.6f.\n", n, total);

//Loops until the precision of the term drops below a
    while (fabs(term) >= a) {
        n++;
        term *= x;
        total += term;
    
    if (fabs(term) < a) {
        break; //Makes sure that the term is greater than the pecision value
    }
        printf("Taylor Series 1 / (1 - x) %dth Order Sum = %.6f.\n", n, total);
    }

 //Part B
 
    printf("\nComputing cos(x) using Taylor series:\n");

//Declaring variables and initializing for cos(x)
    double cosx = 1.0;  // 0th term
    double cos_sum = cosx;
    int k = 0;

//Prints the 0th order sum
    printf("Taylor Series cos(x) %dth Order Sum = %.6f.\n", k, cos_sum);

//Calculate 1st term of cosx
    k = 1;
    cosx = -1 * x * x / (2.0 * k * (2.0 * k - 1)); 
    cos_sum += cosx;
    printf("Taylor Series cos(x) %dth Order Sum = %.6f.\n", k, cos_sum);

//Calculates the all the terms until precision is reached
    while (fabs(cosx) >= a) {
        k++;
        cosx *= -1 * x * x / (2.0 * k * (2.0 * k - 1));  // Update term using recurrence
        cos_sum += cosx;
        printf("Taylor Series cos(x) %dth Order Sum = %.6f.\n", k, cos_sum);
    }

    return 0;
}
