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

//int main(){

//Declaring variables
    //unsigned int inp;
    //int p , n;

//Prompts the user to enter a hexadecimal value between (0x00 - 0xff)
   // printf("Enter a Hexadecimal value (0x00 - 0xff): ");
   // scanf("%x", &inp);

//Prompts the user to enter value for p and n
    //printf("Enter p & n (p,n): ");
    //scanf("%d %d" , &p , &n);

//Calculate the starting bit position from the left (MSB side)
    //int start = 7 - p;

//Performing bit manipulation
    //unsigned int answer = (inp >> (start - n + 1)) & ((1 << n) - 1);
   
//Prints the extracted bits a hex value   
    //printf("0x%x\n" , answer);

    //return 0;

//}