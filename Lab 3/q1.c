#include <stdio.h>

int main (){

//Declaring variables
    float number;
    float PositiveSum = 0 , NegativeSum = 0;
    int Positivecount = 0 , Negativecount = 0;

//Reads 15 user inputs 
    for (int i = 0; i<15; i++){
       
//Prompts the User to enter decimal values       
        printf("Please input a decimal value: ");
        scanf("%f", &number);

//Checks if the number is positive
        if (number > 0){
            PositiveSum += number;
            Positivecount++;
       
//Checks if the number is negative       
        } else if (number < 0){
            NegativeSum += number;
            Negativecount++;
        }

//Calculates and displays the average of positive numbers
        if (Positivecount > 0) {
            printf("Average of Positive Numbers = %f.\n", PositiveSum / Positivecount);
        } else {
            printf("No Average of Positive Numbers.\n");
        }

//Calculates and displays the average of negative numbers
        if (Negativecount > 0) {
            printf("Average of Negative Numbers = %f.\n", NegativeSum / Negativecount);
        } else {
            printf("No Average of Negative Numbers.\n");
        }
    }
    return 0;
}