#include <stdio.h>
#include <string.h>
#include "queue.h"

// Initialize the queue
void initQueue(Queue q[]) {
    q[0].count = 0;
}

// Check if queue is empty
int isQueueEmpty(Queue q[]) {
    return q[0].count == 0;
}

// Check if queue is full
int isQueueFull(Queue q[]) {
    return q[0].count >= QSIZE;
}

// Enqueue patient (append to end)
void enqueue(Queue q[], Patient p) {
    if (isQueueFull(q)) {
        printf("Queue full!\n");
        return;
    }
    q[0].data[q[0].count++] = p;
}

// Dequeue patient with **lowest severity number**
Patient dequeue(Queue q[]) {
    Patient empty = { -1, "", -1 };
    if (isQueueEmpty(q)) return empty;

    // Find patient with smallest severity (earliest arrival on ties)
    int minIdx = 0;
    for (int i = 1; i < q[0].count; ++i) {
        if (q[0].data[i].severity < q[0].data[minIdx].severity) {
            minIdx = i;
        }
        // On tie, keep earlier arrival (lower index), so no action needed
    }

    Patient out = q[0].data[minIdx];

    // Shift remaining elements left
    for (int j = minIdx; j < q[0].count - 1; ++j)
        q[0].data[j] = q[0].data[j + 1];

    q[0].count--;
    return out;
}

// Display queue contents
void displayQueue(Queue q[]) {
    if (isQueueEmpty(q)) {
        printf("empty\n");
        return;
    }

    // Sort by severity (bubble sort for display only)
    Patient temp[QSIZE];
    for (int i = 0; i < q[0].count; ++i) {
        temp[i] = q[0].data[i];
    }
    
    for (int i = 0; i < q[0].count - 1; ++i) {
        for (int j = 0; j < q[0].count - 1 - i; ++j) {
            if (temp[j].severity > temp[j + 1].severity) {
                Patient swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
        }
    }

    for (int i = 0; i < q[0].count; ++i) {
        printf("[%d] %s sev=%d\n", temp[i].id, temp[i].name, temp[i].severity);
    }
}

