#include <stdio.h>
#include <math.h>

int main() {
   
    while (1){
       
        //Stores the input and operation input 
        float x;
        char op;

        //Makes the user input a decimal value and a operation symbol 
         printf("Enter decimal value and operations (e->exp, /->ln, r->sqrt, m->abs): ");
         scanf( "%f %c" , &x, &op);

         //The code checks user operation input and performs on the decimal value 
         if (op == 'e' ){
            printf("Result: %f\n" , exp(x));
        
        } else if (op == '/') {
        //If statement to check the value of x when the "/" operator is inputted 
            if(x>0){
              printf("Result : %f\n" , log(x));
            } else {
              printf("Ln is undefined for non positive number: ");
            }
           
        
        } else if (op == 'r'){
        //If statement to check the value of x when the "r" operator is inputted
            if(x>=0){
              printf("Result : %f\n" , sqrt(x));
            } else {
              printf("Sqrt is undefined for negative values: ");
            }
       
        } else if (op == 'm'){
              printf("Result : %f\n" , fabs(x));
        } else {
            //Unrecognizabled Operation
            printf("Invalid Operation: ");
        }

     }

}
//==============================================================================
// Summary:
// Final grade: 100
//==============================================================================
