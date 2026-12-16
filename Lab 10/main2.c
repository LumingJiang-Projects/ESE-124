#include <stdio.h>
#include "floodfill.h"

// no changes needed here

int main() {
    // Test Case 1
    printf("=== TEST CASE 1 ===\n");
    int grid1[MAX_ROWS][MAX_COLS] = {
        {1, 1, 1, 0, 0},
        {1, 1, 0, 0, 0},
        {1, 0, 0, 1, 1},
        {0, 0, 0, 1, 1},
        {0, 0, 0, 0, 0}
    };
 
// Print original grid
    printf("Original grid:\n");
    printGrid(grid1, 5, 5);
    
    floodFill(grid1, 5, 5, 0, 0, 2);

// Print grid after flood fill
    printf("\nAfter flood fill from (0,0) with color 2:\n");
    printGrid(grid1, 5, 5);
    
    // Test Case 2
    printf("\n\n=== TEST CASE 2 ===\n");
    int grid2[MAX_ROWS][MAX_COLS] = {
        {3, 3, 3, 3, 2, 2},
        {3, 1, 1, 3, 2, 2},
        {3, 1, 1, 3, 3, 3},
        {3, 3, 3, 1, 1, 1}
    };
    
    printf("Original grid:\n");
    printGrid(grid2, 4, 6);
    
    floodFill(grid2, 4, 6, 1, 1, 5);

// Print grid after flood fill
    printf("\nAfter flood fill from (1,1) with color 5:\n");
    printGrid(grid2, 4, 6);
    
    // Test Case 3 - Edge case: single cell
    printf("\n\n=== TEST CASE 3 (Edge Case) ===\n");
    int grid3[MAX_ROWS][MAX_COLS] = {
        {0, 0, 0},
        {0, 1, 0},
        {0, 0, 0}
    };

// Print original grid
    printf("Original grid:\n");
    printGrid(grid3, 3, 3);
    
    floodFill(grid3, 3, 3, 1, 1, 9);
 
// Print grid after flood fill
    printf("\nAfter flood fill from (1,1) with color 9:\n");
    printGrid(grid3, 3, 3);
    
    return 0;
}