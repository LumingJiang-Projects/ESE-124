#include <stdio.h> 

int main (){
   
    //Creates 3 variables for month, day, and year
    int month, day, year;

    while (1) {

        //Asks for input in the format of "mm/dd/yyyy"
        printf ("Enter the date:");
        scanf ("%d/%d/%d" , &month , &day, &year);
       
        //Converts the input from the format mm/dd/yyyy to mm-dd-yyyy
        printf("Converted date: %02d-%02d-%04d\n", month, day, year);

    }
    return 0;
}
//==============================================================================
// Summary:
// Final grade: 100
//==============================================================================
