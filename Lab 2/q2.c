#include <stdio.h>

int main(){

//Declaring variables
    unsigned char inp;
    int p , n;

//Prompst the user to evnter a hexadecimal value between (0x00 - 0xff)
//%hhx is used to read hexadecimal 
    printf("Enter a Hexadecimal value (0x00 - 0xff): ");
    scanf("%hhx", &inp);

//Prompts the user to enter value for p and n
//P is the position and n is the number of bits to extract
    printf("Enter p & n (p,n): ");
    scanf("%d %d" , &p , &n);

//Calculate the starting bit position from the left (MSB side)
    int start = 7 - p;

//Performing bit manipulation
    unsigned char result = (inp >> (start - n + 1)) & ((1 << n) - 1);

//Prints the extracted bits a hex value
    printf("0x%x\n" , result);

    return 0;

}

//Q2 b)

//The difference between the two implementations is the part b needs %x instead of %hhx
//Int can hold more bytes than Char, but char is more efficient

//#include <stdio.h>

//nt main() {
//Declaring variables
    //unsigned int x;
    //int p, n;

    //Prompts the user to enter the hexadecimal form  
    //printf("Enter the hexadecimal (from 0 - ffffffff): ");
    //scanf("%x", &x);  

    //Prompts the User to enter the value for p and n
    //printf("Enter p and n (p,n): ");
    //scanf("%d %d", &p, &n);

    // Create mask of n bits
    //unsigned int mask = (1U << n) - 1;

    // Extract bits starting at position p
    //unsigned int result = (x >> (p - n + 1)) & mask;

    // Print hex, decimal, and binary (for clarity)
    //printf("Print the new num: Hex: %x -> Dec: %u ---\n", result, result);

    //Print binary (32-bit)
    //for (int i = 31; i >= 0; i--) {
        //printf("%d", (result >> i) & 1);
        //if (i % 4 == 0) printf(" "); 
    //}
    //printf("\n");

    //return 0;
//}