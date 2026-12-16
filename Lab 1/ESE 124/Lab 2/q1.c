#include <stdio.h>

int main(){

//Creating a variable for different types of inputs
    int i;
    float f;
    char c;
    double d;

//Asks for user input either its a integer, float, char, or double
    printf("Enter an int: ");
    scanf("%d", &i);

    printf("Enter a float: ");
    scanf("%f", &f);

    printf("Enter a char: ");
    scanf(" %c", &c);

    printf("Enter a double: ");
    scanf("%lf", &d);

//Displays the number of byte size of the inputted value
    printf("The amount of bytes stored in int is %zu\n" , sizeof(i));
    printf("The amount of bytes stored in float is %zu\n" , sizeof(f));
    printf("The amount of bytes stored in char is %zu\n" , sizeof(c));
    printf("The amount of bytes stored in double is %zu\n" , sizeof(d));

//Q1(B) Sets least significant 4 bits to 1111

    unsigned int HexNum;

//Makes the User to input a Hexadecimal number in the form of (Ox1A)
    printf("Enter a Hexadecimal number (Example: 0x1A): ");
    scanf("%x" , &HexNum);

//Uses bitwise OR to set the last 4 bits to 1
    HexNum = HexNum | 0xF;

//Displays the new value with the last 4 bits modified
    printf("Number with the last 4 bits set : 0x%X\n" , HexNum);

    return 0;
}