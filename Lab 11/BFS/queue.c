#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

// Internal queue representation
static position *q = NULL;
static int front = 0;
static int rear = -1;
static int count = 0;
static int capacity = 0;

// Create queue of given size
void create_queue(int size){
	if (q != NULL) {
		free(q);
	}
	q = (position *) malloc(sizeof(position) * size);
	if (!q){
		fprintf(stderr, "Failed to allocate queue of size %d\n", size);
		exit(EXIT_FAILURE);
	}
	capacity = size;
	front = 0;
	rear = -1;
	count = 0;
}
// Clear the queue and free memory
void clear_q(){
	if (q) free(q);
	q = NULL;
	capacity = 0;
	front = 0;
	rear = -1;
	count = 0;
}
// Check if queue is full
int isFull(int size){
	// prefer internal capacity if set, otherwise use provided size
	if (capacity > 0) return (count == capacity);
	return (count == size);
}
// Check if queue is empty
int isEmpty(){
	return (count == 0);
}
// Add element to the rear of the queue
void add(int row, int col, int size){
	if (q == NULL) {
		// lazy initialize if not created
		create_queue(size);
	}
	if (isFull(size)){
		fprintf(stderr, "Queue is full, cannot add (%d, %d)\n", row, col);
		return;
	}
	rear = (rear + 1) % capacity;
	q[rear].row = row;
	q[rear].col = col;
	count++;
}
// Remove and return element from the front of the queue
position remove_q(){
	position p;
	p.row = -1; p.col = -1;
	if (isEmpty()){
		return p;
	}
	p = q[front];
	front = (front + 1) % capacity;
	count--;
	return p;
}
// Display the elements of the queue
void display_queue(){
	if (isEmpty()){
		printf("Queue is empty\n");
		return;
	}
	printf("Queue contents (front->rear): ");
	int i, idx;
	for (i = 0, idx = front; i < count; i++, idx = (idx + 1) % capacity){
		printf("(%d,%d) ", q[idx].row, q[idx].col);
	}
	printf("\n");
}
