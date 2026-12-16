#ifndef FLOODFILL_H
#define FLOODFILL_H

#define MAX_ROWS 50
#define MAX_COLS 50
#define MAX_QUEUE_SIZE 2500

// no changes needed for floodfill.h

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    Position data[MAX_QUEUE_SIZE];
    int front, rear, size;
} Queue;

// Queue function prototypes
void queue_init(Queue q[]);
int queue_enqueue(Queue q[], Position pos);
int queue_dequeue(Queue q[], Position *out);
int queue_empty(Queue q[]);

// Flood fill function prototype
void floodFill(int grid[][MAX_COLS], int rows, int cols, int startRow, int startCol, int newColor);
void printGrid(int grid[][MAX_COLS], int rows, int cols);

#endif