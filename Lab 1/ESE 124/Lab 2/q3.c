#include <stdio.h>

int main(){

//Declaring variables
    unsigned char x , y;
    int p , n;

//Prompts the User to enter two hexadecumal values
    printf("Enter the first Hexadecimal value: ");
    scanf("%hhx" , &x);

    printf("Enter the Second Hexadecimal value: ");
    scanf("%hhx" , &y);

//Prompts the User to enter the value of p and n
    printf("Enter p and n (p,n): ");
    scanf("%d %d" , &p , &n);

// Extract the least significant n bits from y
    unsigned char b = y & ((1 << n) - 1);

// Create a mask to clear n bits in x starting from position p downwards
    unsigned char mask = ~(((1 << n) - 1) << (p - n +1));

//Clear the n bits in x at the target position using the mask
    unsigned char x_clr = x & mask;

//Shift the extracted bits from y to align it with position p in x
    unsigned char result = x_clr | (b << (p - n + 1));

//Prints result hex value
    printf("Output: %x \n" , result);

    return 0;
}