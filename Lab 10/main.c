//stack_main.c
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include "stack.h"
#define MAX 100

int main()
{
    char c, top_c;
    
    clear_stack(); // initialize the stack
	
    // open a file right before you need to access it
    // open the file, and check the status immediately
    FILE *f = fopen("input.txt", "r");
	if(f == NULL)
	{
		printf("Error: cannot open the file.\n");
		exit(1);
	}
// read characters from the file one by one until EOF   
    while((c=(char)fgetc(f)) != EOF)
    {
        if(c=='(' || c=='[' || c=='{')
        {
            // Push opening bracket onto the stack
            printf("%c", c);
            push(c);
        }
        else if(c==')' || c==']' || c=='}')
        {
            printf("%c", c);
            if(is_empty())  // replace 1 by writing some condition here
            {
                printf("\n\nBrackets are not well balanced\n");
                fclose(f);
                exit(1);
            }
// Check if the top of the stack matches the closing bracket          
            top_c = peek();
            if( !((top_c == '(' && c == ')') || 
                  (top_c == '[' && c == ']') || 
                  (top_c == '{' && c == '}')))  // replace 1 by writing some condition here
            {
                printf("\n\nBrackets are not well balanced\n");
                fclose(f);
                exit(1);
            }
            
            // Pop the matching opening bracket
            pop();
        }
    }
    
    // close the file right after you are done with it
    fclose(f);

    
    if(!is_empty())  // replace 1 by writing some condition here
    {
        printf("\n\nBrackets are not well balanced\n");
        exit(1);
    }
    
    printf("\n\nBrackets are well balanced\n");
    return 0;
}
