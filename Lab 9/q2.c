#include <stdio.h>
#include <string.h>
#include "queue.h"

// Simple driver supporting commands:
// N followed by N lines: id name severity  -> enqueue each
// Then a single D integer: number of dequeues to perform
// Prints the queue, then performs D dequeues printing each, then prints remaining queue.

int main() {
    Queue q[1];               // Queue as an array (per your header design)
    initQueue(q);             // Initialize queue

// Enqueue patients
    int n = 0;
    printf("Enter number of patients to enqueue: ");
    if (scanf("%d", &n) != 1) return 0;

// Read and enqueue each patient
    for (int i = 0; i < n; ++i) {
        Patient p; p.name[0] = '\0';
        printf("Enter patient id, name, severity: (integer string integer)\n");
        if (scanf("%d %49s %d", &p.id, p.name, &p.severity) != 3) return 0;
        enqueue(q, p);
    }

// Dequeue patients
    int d = 0; 
    printf("Enter number of dequeues to perform: ");
    if (scanf("%d", &d) != 1) d = 0;

// Display initial queue
    printf("\nInitial queue (arrival order):\n");
    displayQueue(q);

// Perform dequeues
    printf("\nDequeues (highest priority first):\n");
    for (int i = 0; i < d; ++i) {
        Patient out = dequeue(q);
        if (out.id == -1) { 
            printf("empty\n"); 
            break; 
        }
        printf("Dequeued -> [%d] %s sev=%d\n", out.id, out.name, out.severity);
    }

// Display remaining queue
    printf("\nRemaining queue:\n");
    displayQueue(q);

    return 0;
}


//gcc q2.c queue.c -o q2
//./q2