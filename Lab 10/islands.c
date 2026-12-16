#include <stdio.h>
#include "islands.h"

// Helper function: explores one island starting from (row, col) using DFS
void dfs(int grid[][MAX_COLS], int rows, int cols, int row, int col) {
    // Check boundaries
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return;
    }
    
    // Check if the cell is water (0) or already visited (2)
    if (grid[row][col] != 1) {
        return;
    }
    
    // Mark the current cell as visited (change 1 to 2)
    grid[row][col] = 2;
    
    // Recursively explore all 4 directions: up, down, left, right
    dfs(grid, rows, cols, row - 1, col);  // Up
    dfs(grid, rows, cols, row + 1, col);  // Down
    dfs(grid, rows, cols, row, col - 1);  // Left
    dfs(grid, rows, cols, row, col + 1);  // Right
}

// Main function: counts total number of islands
int countIslands(int grid[][MAX_COLS], int rows, int cols) {
    int islandCount = 0;
    
    // Traverse the entire grid
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // If we find a land cell (1), it's a new island
            if (grid[i][j] == 1) {
                islandCount++;
                // Explore and mark this entire island using DFS
                dfs(grid, rows, cols, i, j);
            }
        }
    }
    
    return islandCount;
}

// Helper function to print the grid
void printGrid(int grid[][MAX_COLS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}