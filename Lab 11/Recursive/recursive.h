#ifndef RECURSIVE_H
#define RECURSIVE_H

typedef struct {
    int row;
    int col;
} position;

// Recursive DFS function
int dfs_recursive(int r, int c);

// Helper function prototypes (implemented in main.c)
void load_maze();
void print_maze();
int in_bounds(int r, int c);
int is_exit(int r, int c);
int available(int r, int c);
void mark(int r, int c);
position find_random_start();

#endif