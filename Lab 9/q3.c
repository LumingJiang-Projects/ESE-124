#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

//Stack structure for characters
typedef struct {
    char items[MAX_SIZE];
    int top;  
} Stack;

//Stack operations for initialization, push, pop, and print
void initStack(Stack *s) {
    s->top = -1;
}

// Push character onto stack
void push(Stack *s, char value) {
    if (s->top >= MAX_SIZE - 1) {
        printf("Stack overflow!\n");
        return;
    }
    s->items[++(s->top)] = value;
}

// Pop character from stack
char pop(Stack *s) {
    if (s->top < 0) {
        printf("Stack underflow!\n");
        return '\0';
    }
    return s->items[(s->top)--];
}

// Print stack contents
void printStack(Stack *s) {
    printf("[");
    for (int i = s->top; i >= 0; i--) {
        printf("%c", s->items[i]);
        if (i > 0) printf(", ");
    }
    printf("]\n");
}

// Transformation a) [A,B,C,D] -> [A,B,D,C]
void transformABDC(Stack *s1, Stack *s2, Stack *s3) {
  
    s2->top = -1;
    s3->top = -1;

//s1 initially: [A,B,C,D] (A on top)
//We want s3: [A,B,D,C] (A on top)

//Pop A and B into s2
    char a = pop(s1); // s1=[B,C,D]
    char b = pop(s1); // s1=[C,D]
    
//Pop C and D
    char c = pop(s1); // s1=[D]
    char d = pop(s1); // s1=[]

//Build s3 in correct order: push C, D, B, A (so A is on top)
    push(s3, c);      // s3=[C]
    push(s3, d);      // s3=[C,D]
    push(s3, b);      // s3=[C,D,B]
    push(s3, a);      // s3=[C,D,B,A] (A on top, prints A,B,D,C)
}

//Transformation b) [A,B,C,D] -> [B,D,A,C]
void transformBDAC(Stack *s1, Stack *s2, Stack *s3) {
    s2->top = -1;
    s3->top = -1;

//Pop all into s2 to reverse
    char a = pop(s1); 
    char b = pop(s1); 
    char c = pop(s1); 
    char d = pop(s1); 

//Build s3 in correct order: push C, A, D, B (so B is on top)
    push(s3, c);      // s3=[C]
    push(s3, a);      // s3=[C,A]
    push(s3, d);      // s3=[C,A,D]
    push(s3, b);      // s3=[C,A,D,B] (B on top, prints B,D,A,C)
}

int main() {
//Test the stack transformations
    Stack s1, s2, s3;
    initStack(&s1);
    initStack(&s2);
    initStack(&s3);

    printf("Transformation 1: [A,B,C,D] -> [A,B,D,C]\n");

//Initialize s1 with [A,B,C,D] (A top, D bottom)
    push(&s1, 'D');
    push(&s1, 'C');
    push(&s1, 'B');
    push(&s1, 'A');

    printf("Initial s1: ");
    printStack(&s1);

    transformABDC(&s1, &s2, &s3);

    printf("Final s3: ");
    printStack(&s3);
    printf("s2 (should be empty): ");
    printStack(&s2);

//Reset stacks for second transformation
    initStack(&s1);
    initStack(&s2);
    initStack(&s3);

//Initialize s1 again
    push(&s1, 'D');
    push(&s1, 'C');
    push(&s1, 'B');
    push(&s1, 'A');

//Perform second transformation
    printf("\nTransformation 2: [A,B,C,D] -> [B,D,A,C]\n");
    printf("Initial s1: ");
    printStack(&s1);

    transformBDAC(&s1, &s2, &s3);

//Display results
    printf("Final s3: ");
    printStack(&s3);
    printf("s2 (should be empty): ");
    printStack(&s2);

    return 0;
}
