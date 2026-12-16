#include <stdio.h>
#include "floodfill.h"

// Initialize queue
void queue_init(Queue q[]) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

// Enqueue a position to the queue
int queue_enqueue(Queue q[], Position pos) {
    if (q->size >= MAX_QUEUE_SIZE) {
        return 0; // Queue full
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->data[q->rear] = pos;
    q->size++;
    return 1; // Success
}

// Dequeue a position from the queue
int queue_dequeue(Queue q[], Position *out) {
    if (q->size == 0) {
        return 0; // Queue empty
    }
    *out = q->data[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    q->size--;
    return 1; // Success
}

// Check if queue is empty
int queue_empty(Queue q[]) {
    return q->size == 0;
}

// Flood fill algorithm using BFS
void floodFill(int grid[][MAX_COLS], int rows, int cols, int startRow, int startCol, int newColor) {
    int originalColor = grid[startRow][startCol];
    
    // If the color is already the new color, no need to fill
    if (originalColor == newColor) {
        return;
    }
    
    // Initialize queue
    Queue q;
    queue_init(&q);
    
    // Start with the initial position
    Position start = {startRow, startCol};
    queue_enqueue(&q, start);
    grid[startRow][startCol] = newColor;
    
    // Direction arrays for 4 directions: up, down, left, right
    int dRow[] = {-1, 1, 0, 0};
    int dCol[] = {0, 0, -1, 1};
    
    // BFS traversal
    Position current;
    while (!queue_empty(&q)) {
        queue_dequeue(&q, &current);
        
        // Check all 4 directions
        for (int i = 0; i < 4; i++) {
            int newRow = current.row + dRow[i];
            int newCol = current.col + dCol[i];
            
            // Check boundaries
            if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) {
                // Check if the cell has the original color
                if (grid[newRow][newCol] == originalColor) {
                    grid[newRow][newCol] = newColor;
                    Position nextPos = {newRow, newCol};
                    queue_enqueue(&q, nextPos);
                }
            }
        }
    }
}

// Print the grid
void printGrid(int grid[][MAX_COLS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}