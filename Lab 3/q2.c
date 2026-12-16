#include <stdio.h>
#include <limits.h>  

int main() {

//Declaring variables
    int n;
    unsigned long long term = 9; 
    unsigned long long sum = 0;
    int i;

//Prompts the user to input values
    printf("Please enter a value for n: ");
    scanf("%d", &n);

//The code loops to run the code from i to nth term
    for (i = 1; i <= n; i++) {

//Checks whether the series will cause an overflow
    if (ULLONG_MAX - sum < term) {
   
//Prints the largest previous term that won't cause an overflow
        printf("\nOverflow occurred before reach %d terms\n", n);
        printf("Largest term can be calculated without error is: %d\n", i - 1);
        break; //Exits the loop to prevent overflow
    }

        sum += term; //Adds the series of number up

        printf("%llu", term); //prints the current term

//Checks if the next term will cause an overflow        
        if (i < n) {

        if (term > (ULLONG_MAX - 9) / 10) {
  
//If theres an overflow this message will print
            printf("\nOverflow occurred before reach %d terms\n", n);
            printf("Largest term can be calculated without error is: %d\n", i);
            break;
            }
            else {
                printf(" + "); 
            }
        }

//Prints the next term of the series if theres no overflow 
        term = term * 10 + 9;
    }

//If there isnt overflow this message will print
    if (i > n) {
        printf("\nSum of %d terms is: %llu\n", n, sum);
    }

    return 0;
}