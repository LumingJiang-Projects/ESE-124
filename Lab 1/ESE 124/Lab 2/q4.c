//#include <stdio.h>

//int main (){


//Declaring variables
    //unsigned char x;
    //int p , n;
    //char command;

//Prompts the user to input a Hexadecimal
    //printf("Enter a Hexadecimal input:");
    //scanf("%hhx" , &x);
    //while (getchar() != '\n'); //clears input buffer

//Prompts User to enter P and N
    //printf("Enter P and N (p,n): ");
    //scanf("%d  %d" , &p , &n);
    //while (getchar() != '\n'); //clears input buffer

//Infinite loops to take command 
    //while (1){
        //printf("Please Enter an operation(S,R,F,D,I): ");
        //scanf(" %c" , &command);

//Creating a bit mask
        //unsigned char mask = ((1 << n) - 1 ) << ( p - n + 1);

//Performs operation based on command 
        //switch (command){
            //case 'S': //Set the n bits starting at position p to 1
            //x |= mask;
            //printf("0x%02x\n", x);
            //break;

            //case 'R': //Reset the n bits starting at position p to 0
            //x &= ~mask;
            //printf("0x%02x\n", x);
            //break;

            //case 'F': //Flip the n bits starting at position p to their inverse bit
            //x ^= mask;
            //printf("0x%02x\n", x);
            //break;

            //case 'D': //Display current value of the variable
            //printf("Value of Input is: %d (0x%02x)\n", x, x);
            //break;

            //case 'I':// Read a new hexadecimal
        //printf("Enter a new hexadecimal value: ");
        //scanf("%hhx", &x);
        //while (getchar() != '\n');  // Optional: flush input buffer
        //break;

            //default:
            //printf("Invalid command. Please enter S, R, F, D, or I.\n");
            //break;


        //}
    //}
    //return 0;
//}

//Q4 b) The differences between the two programs is that one uses char other one uses int
//Using Int requires more memory than using char
//Char uses %hhx while int uses %x

#include <stdio.h>

int main (){


//Declaring variables
   unsigned int x;
    int p , n;
    char command;

//Prompts the user to input a Hexadecimal
   printf("Enter a Hexadecimal input:");
    scanf("%x" , &x);
    while (getchar() != '\n'); //clears input buffer

//Prompts User to enter P and N
    printf("Enter P and N (p,n): ");
    scanf("%d  %d" , &p , &n);
    while (getchar() != '\n'); //clears input buffer

//Infinite loops to take command 
    while (1){
        printf("Please Enter an operation(S,R,F,D,I): ");
        scanf(" %c" , &command);

//Creating a bit mask
        unsigned int mask = ((1 << n) - 1 ) << ( p - n + 1);

//Performs operation based on command 
        switch (command){
            case 'S': //Set the n bits starting at position p to 1
            x |= mask;
            printf("0x%08x\n", x);
            break;

            case 'R': //Reset the n bits starting at position p to 0
            x &= ~mask;
            printf("0x%08x\n", x);
            break;

            case 'F': //Flip the n bits starting at position p to their inverse bit
            x ^= mask;
            printf("0x%08x\n", x);
            break;

            case 'D': //Display current value of the variable
            printf("Value of Input is: %u (0x%08x)\n", x, x);
            break;

            case 'I':// Read a new hexadecimal
            printf("Enter a new hexadecimal value: ");
            scanf("%x", &x);
            while (getchar() != '\n');  // Optional: flush input buffer
            break;

            default:
            printf("Invalid command. Please enter S, R, F, D, or I.\n");
            break;

        }
    }
    return 0;
}