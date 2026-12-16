#ifndef QUEUE_H
#define QUEUE_H 
#define QSIZE 100

// Patient structure
typedef struct {
    int id;
    char name[50];
    int severity;
} Patient;

// Queue structure
typedef struct {
    Patient data[QSIZE];
    int count;
} Queue;

void initQueue(Queue q[]);
int isQueueEmpty(Queue q[]);
int isQueueFull(Queue q[]);
void enqueue(Queue q[], Patient p);
Patient dequeue(Queue q[]);
void displayQueue(Queue q[]);

#endif
