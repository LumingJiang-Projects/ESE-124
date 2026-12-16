//stack.c
#include<stdio.h>
#include<stdlib.h>
#include "stack.h"
#define MAX_SIZE 100

static char stack[MAX_SIZE];
static int top = -1;

void clear_stack()
{
    top = -1;
}

int is_empty()
{
    return top == -1;
}

int is_full()
{
    return top == MAX_SIZE - 1;
}

char peek()
{
    if(is_empty())
    {
        return '\0';
    }
    return stack[top];
}

char pop()
{
    if(is_empty())
    {
        return '\0';
    }
    return stack[top--];
}

void push(char c)
{
    if(is_full())
    {
        printf("Error: stack overflow\n");
        exit(1);
    }
    stack[++top] = c;
}