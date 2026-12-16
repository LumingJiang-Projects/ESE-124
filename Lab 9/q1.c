#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

//Data structure for Queue and Stack
typedef struct {
    int data[MAX_SIZE];
    int front, rear, count;
} Queue;

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

//Queue Functions for initialization, enqueue, dequeue, and size check
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int isQueueEmpty(Queue *q) {
    return q->count == 0;
}

int queueSize(Queue *q) {
    return q->count;
}

void enqueue(Queue *q, int value) {
    if (q->count == MAX_SIZE) {
        printf("Queue is full!\n");
        return;
    }
    q->rear = (q->rear + 1) % MAX_SIZE;
    q->data[q->rear] = value;
    q->count++;
}

int dequeue(Queue *q) {
    if (isQueueEmpty(q)) {
        printf("Queue is empty!\n");
        return -1;
    }
    int val = q->data[q->front];
    q->front = (q->front + 1) % MAX_SIZE;
    q->count--;
    return val;
}

//Stack Functions for initialization, push, and pop
void initStack(Stack *s) {
    s->top = -1;
}

void push(Stack *s, int value) {
    if (s->top == MAX_SIZE - 1) {
        printf("Stack is full!\n");
        return;
    }
    s->data[++s->top] = value;
}

int pop(Stack *s) {
    if (s->top == -1) {
        printf("Stack is empty!\n");
        return -1;
    }
    return s->data[s->top--];
}

//Function to reverse first K elements of the queue
void reverseKElements(Queue *q, int k) {
    if (k <= 0 || k > queueSize(q)) {
        printf("Invalid value of K!\n");
        return;
    }

    Stack s;
    initStack(&s);

//Dequeue first K elements and push them onto the stack
    for (int i = 0; i < k; i++) {
        push(&s, dequeue(q));
    }

//Pop from stack and enqueue back to queue
    while (s.top != -1) {
        enqueue(q, pop(&s));
    }

//Move remaining elements to back of queue
    int remaining = q->count - k;
    for (int i = 0; i < remaining; i++) {
        enqueue(q, dequeue(q));
    }
}

//Function to print the queue
void printQueue(Queue *q) {
    if (isQueueEmpty(q)) {
        printf("[]\n");
        return;
    }

    printf("[");
    int idx = q->front;
    for (int i = 0; i < q->count; i++) {
        printf("%d", q->data[idx]);
        if (i < q->count - 1)
            printf(", ");
        idx = (idx + 1) % MAX_SIZE;
    }
    printf("]\n");
}

//Main function to demonstrate the reverseKElements function
int main() {
    Queue q;
    initQueue(&q);
    int n, k, value;

//Input number of elements and the elements themselves
    printf("Enter number of elements in the queue: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX_SIZE) {
        printf("Invalid number of elements!\n");
        return 0;
    }

    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        enqueue(&q, value);
    }

//Input value of K and reverse first K elements
    printf("Original Queue: ");
    printQueue(&q);

    printf("Enter value of K (number of elements to reverse): ");
    scanf("%d", &k);

    reverseKElements(&q, k);

//Print the modified queue
    printf("Queue after reversing first %d elements: ", k);
    printQueue(&q);

    return 0;
}
