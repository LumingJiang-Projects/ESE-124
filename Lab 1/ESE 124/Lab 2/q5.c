#include <stdio.h>
#include <string.h>

int main (){

//Declaring variables
      char binary [33]; //Stores 32 bits binary number and +1 for the null terminator
      int ones = 0;
      int zeros = 0;

//Prompts the user to enter a 32 bit binary number
      printf("Please enter a 32-bit binary number: ");
      scanf("%32s" , binary);

//Makes sure the string length of the binary is 32 characters
      if (strlen(binary) != 32){
        printf("Please enter a valid 32-bit binary number");
        return 1;
      }

//For loop to count the numbers of 0 and 1 in the input
      for (int i = 0; i < 32; i++){
        if (binary[i] == '1'){
            ones++;
        } else if (binary[i] == '0'){
            zeros++;
        } else {
            printf("Your Input contains invalid characters");
            return 1;
        }
      }

//Displays the result of your input
      printf("Number of bits set to 1: %d\n" , ones);
      printf("Number of bits set to 0: %d\n" , zeros);

      return 0;
}