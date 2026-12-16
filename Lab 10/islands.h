#ifndef ISLANDS_H
#define ISLANDS_H

#define MAX_ROWS 50
#define MAX_COLS 50

// Helper function: explores one island starting from (row, col)
void dfs(int grid[][MAX_COLS], int rows, int cols, int row, int col);

// Main function: counts total number of islands
int countIslands(int grid[][MAX_COLS], int rows, int cols);

void printGrid(int grid[][MAX_COLS], int rows, int cols);

#endif