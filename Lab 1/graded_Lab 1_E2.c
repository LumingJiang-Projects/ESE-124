#include <stdio.h>

int main () {

    //Creating 2 variables 
    float num;
    float total;

    //Asks for an number as an input
    printf ("Enter one number: ");
    scanf("%f", &total); 

    //Starts an infinite loop to continuously accepting number until receiving 0
    while (1) {
        // Asking user for another input 
        printf ("Enter one number: ");
        scanf("%f", &num); 
        
        // Adds number to the total 
        total += num;
       
        //Displays result of the addition
        printf ("result: %.1f + %.1f = %.1f \n" , total-num, num, total);
        
        //When receiving the number 0 the program terminates
        if (num == 0){
            break;
        }
    }
    return 0;
}
//==============================================================================
// Summary:
// Final grade: 100
//==============================================================================
