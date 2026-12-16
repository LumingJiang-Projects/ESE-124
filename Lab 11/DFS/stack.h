#ifndef STACK_H
#define STACK_H

typedef struct {
    int row;
    int col;
} position;

void create_stack(int size);
void clear_stack();
int isEmpty();
int isFull(int size);
void push(int row, int col, int size);
position pop();

#endif