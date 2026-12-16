#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

// internal stack storage
static position *s = NULL;
static int top = -1;
static int capacity = 0;

// Create stack of given size
void create_stack(int size){
	if (s) free(s);
	s = (position *) malloc(sizeof(position) * size);
	if (!s){
		fprintf(stderr, "Failed to allocate stack of size %d\n", size);
		exit(EXIT_FAILURE);
	}
	capacity = size;
	top = -1;
}
// Clear the stack and free memory
void clear_stack(){
	if (s) free(s);
	s = NULL;
	capacity = 0;
	top = -1;
}
// Check if stack is empty
int isEmpty(){
	return (top == -1);
}
// Check if stack is full
int isFull(int size){
	if (capacity > 0) return (top + 1 == capacity);
	return (top + 1 == size);
}
// Push element onto the stack
void push(int row, int col, int size){
	if (s == NULL) create_stack(size);
	if (isFull(size)){
		fprintf(stderr, "Stack is full, cannot push (%d,%d)\n", row, col);
		return;
	}
	top++;
	s[top].row = row;
	s[top].col = col;
}
// Pop element from the stack
position pop(){
	position p;
	p.row = -1; p.col = -1;
	if (isEmpty()) return p;
	p = s[top];
	top--;
	return p;
}
