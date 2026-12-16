#include <stdio.h>
#include <string.h>
#include <math.h>

//convert binary string to decimal
int BtoD(const char * binary) {
    int result = 0;
    int len = strlen(binary);

//Loops through the binary to check if the input is valid    
    for (int i = 0; i < len; i++) {
        if (binary[i] != '0' && binary[i] != '1') {
            printf("Invalid binary digit: %c\n", binary[i]);
            return -1;
        }
        result = result * 2 + (binary[i] - '0');
    }

    return result; //returns the decimal value 
}

//Convert hexadecimal string to decimal
int HtoD(const char *hex) {
    int result = 0;
    sscanf(hex, "%x", &result); //converts hexadecimal string to binary
    return result;
}

int main() {
//Declaring variables (Max digits + null terminator)
    char binary_input[65];  
    char hex_input[17];     

 //Prompts the User to enter a binary number
    printf("Input the binary number (e.g., 1010101): ");
    scanf("%64s", binary_input);

//Comverts Binary to decimal
    int binary_result = BtoD(binary_input);
    if (binary_result != -1) {
        printf("The equivalent decimal number is: %d\n", binary_result);
    }

//Prompts for hexadecimal value
    printf("Input the binary number in hexadecimal format (e.g., 55): ");
    scanf("%16s", hex_input);

//Converts hexadecimal to decimal
    int hex_result = HtoD(hex_input);
    printf("The equivalent decimal number is: %d\n", hex_result);

    return 0;
}
