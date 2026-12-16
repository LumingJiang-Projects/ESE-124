#include <stdio.h>
#include "islands.h"

int main() {
    printf("=== ISLAND COUNTER TEST ===\n\n");
    
    // Test Case 1
    printf("Test Case 1:\n");
    int grid1[MAX_ROWS][MAX_COLS] = {
        {1, 1, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 0, 1, 1}
    };
// Print original grid 
    printf("Original Map:\n");
    printGrid(grid1, 5, 5);
 // Count islands   
    int islands1 = countIslands(grid1, 5, 5);
    printf("\nNumber of islands: %d\n", islands1);
    printf("Expected: 3\n\n");
    
    // Test Case 2
    printf("---\nTest Case 2:\n");
    int grid2[MAX_ROWS][MAX_COLS] = {
        {1, 0, 0, 0, 1},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 1},
        {1, 1, 0, 0, 0}
    };
 // Print original grid   
    printf("Original Map:\n");
    printGrid(grid2, 4, 5);
 // Count islands   
    int islands2 = countIslands(grid2, 4, 5);
    printf("\nNumber of islands: %d\n", islands2);
    printf("Expected: 5\n\n");
    
    // Test Case 3
    printf("---\nTest Case 3:\n");
    int grid3[MAX_ROWS][MAX_COLS] = {
        {1, 1, 1, 0, 0, 0},
        {1, 1, 1, 0, 0, 1},
        {0, 0, 0, 0, 0, 1},
        {0, 1, 1, 0, 0, 0},
        {0, 1, 1, 0, 1, 1},
        {0, 0, 0, 0, 1, 1}
    };
    
    printf("Original Map:\n");
    printGrid(grid3, 6, 6);
 // Count islands   
    int islands3 = countIslands(grid3, 6, 6);
    printf("\nNumber of islands: %d\n", islands3);
    printf("Expected: 4\n");
    
    return 0;
}