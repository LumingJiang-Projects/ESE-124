// include necessary libraries
#include <stdio.h>
#include <stdlib.h>
#include "recursive.h"

extern char maze[8][8];   // maze is defined in main.c

// Prototypes provided by main.c
int in_bounds(int r, int c);
int is_exit(int r, int c);
int available(int r, int c);
void mark(int r, int c);
void print_maze();

// Recursive DFS implementation
// Returns 1 if exit found (stepped outside bounds), 0 otherwise
int dfs_recursive(int r, int c){
	// If stepped outside, we've found the exit
	if (!in_bounds(r,c)){
		printf("EXIT reached at (%d, %d) — out of boundary!\n", r, c);
		return 1;
	}

	// If not available (wall or already visited/queued), stop this path
	if (!available(r,c)) return 0;

	// Mark current cell as visited and print maze
	mark(r,c);
	print_maze();

	// Explore neighbors in order: left, right, up, down
	int dr[4] = {0, 0, -1, 1};
	int dc[4] = {-1, 1, 0, 0};
	for (int k = 0; k < 4; k++){
		int nr = r + dr[k];
		int nc = c + dc[k];
		if (dfs_recursive(nr, nc)) return 1;
	}

	// No exit found along this path
	return 0;
}