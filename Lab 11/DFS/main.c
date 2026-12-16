#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "stack.h"   // stack ADT

#define MAX 8     // max maze size

char maze[MAX][MAX];

/******** FUNCTION PROTOTYPES ********/
void load_maze();
void print_maze();
int in_bounds(int r, int c);
int is_exit(int r, int c);
int available(int r, int c);
void mark(int r, int c);
position find_random_start();

/************** MAIN **************/

int main() {

    printf("Enter stack size: ");
    int ssize = 0;
    if (scanf("%d", &ssize) != 1){
        fprintf(stderr, "Failed to read stack size\n");
        return 1;
    }
    if (ssize <= 0) ssize = 50;
    create_stack(ssize);

    // maze loading and printing 
    load_maze();
    printf("Maze loaded:\n");
    print_maze();

// Choose random start
    position curr = find_random_start();
    if (curr.row == -1){
        fprintf(stderr, "No available starting cell found. Exiting.\n");
        clear_stack();
        return 1;
    }
    printf("Random start: (%d, %d)\n", curr.row, curr.col);

    // push start
    push(curr.row, curr.col, ssize);
    printf("Pushed (%d, %d)\n", curr.row, curr.col);

// DFS using stack
    while (!isEmpty()){
        position p = pop();
        if (p.row == -1) break;
        printf("Popped (%d, %d)\n", p.row, p.col);

        // mark visited
        mark(p.row, p.col);
        print_maze();

        // neighbors: left, right, up, down (push in this order so stack pops deep-first)
        int dr[4] = {0, 0, -1, 1};
        int dc[4] = {-1, 1, 0, 0};
        for (int k = 0; k < 4; k++){
            int nr = p.row + dr[k];
            int nc = p.col + dc[k];
            if (!in_bounds(nr, nc)){
                printf("EXIT found at (%d, %d)\n", nr, nc);
                clear_stack();
                return 0;
            }
            if (available(nr, nc)){
                push(nr, nc, ssize);
                printf("Pushed (%d, %d)\n", nr, nc);
                // mark as queued/stacked to avoid duplicates
                maze[nr][nc] = '.';
            }
        }
    }

    printf("No exit found.\n");
    clear_stack();
    return 0;
}


// Helper functions
void load_maze(){
    char buf[256];
    int row = 0;
    int c = getchar();
    if (c != '\n' && c != EOF) ungetc(c, stdin);

    // Read up to MAX lines; skip leading empty lines
    while (row < MAX && fgets(buf, sizeof(buf), stdin)){
        // strip newline
        size_t len = strlen(buf);
        while (len > 0 && (buf[len-1] == '\n' || buf[len-1] == '\r')){ buf[--len] = '\0'; }
        if (len == 0) continue;
        for (int col = 0; col < MAX; col++){
            if (col < (int)len && buf[col] == '*') maze[row][col] = '*';
            else maze[row][col] = ' ';
        }
        row++;
    }
    if (row < MAX){
        const char *def[MAX] = {
            "********",
            "*  **  *",
            "* *** **",
            "* *    *",
            "*** ** *",
            "*      *",
            "* **** *",
            "*      *"
        };
        if (row == 0){
            for (int r = 0; r < MAX; r++){
                for (int cc = 0; cc < MAX; cc++){
                    maze[r][cc] = def[r][cc] == '*' ? '*' : ' ';
                }
            }
        } else {
            for (int r = row; r < MAX; r++){
                for (int cc = 0; cc < MAX; cc++) maze[r][cc] = ' ';
            }
        }
    }
}
// Print the maze to stdout
void print_maze(){
    for (int r = 0; r < MAX; r++){
        for (int c = 0; c < MAX; c++){
            printf("%c", maze[r][c]);
        }
        printf("\n");
    }
}
// Check if (r,c) is within maze bounds
int in_bounds(int r, int c){
    return (r >= 0 && r < MAX && c >= 0 && c < MAX);
}
// Check if cell (r,c) is an exit (outside bounds)
int is_exit(int r, int c){
    return !in_bounds(r,c);
}
// Check if cell (r,c) is available (within bounds and open space)
int available(int r, int c){
    if (!in_bounds(r,c)) return 0;
    return (maze[r][c] == ' ');
}
// Mark cell (r,c) as visited
void mark(int r, int c){
    if (in_bounds(r,c)) maze[r][c] = '+';
}
// Find a random available starting position in the maze
position find_random_start(){
    position list[MAX*MAX];
    int count = 0;
    for (int r = 0; r < MAX; r++){
        for (int c = 0; c < MAX; c++){
            if (available(r,c)){
                list[count].row = r;
                list[count].col = c;
                count++;
            }
        }
    }

    if (count == 0){ position p; p.row = -1; p.col = -1; return p; }
    srand((unsigned) time(NULL));
    int idx = rand() % count;
    return list[idx];
}