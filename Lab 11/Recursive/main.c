#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "recursive.h"   // recursive DFS header

#define MAX 8

char maze[MAX][MAX];  // shared with recursive.c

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

    // call maze loading and printing
    // Choose random start
    load_maze();
    printf("Maze loaded:\n");
    print_maze();
// Find random start
    position start = find_random_start();
    if (start.row == -1){
        fprintf(stderr, "No available starting cell found. Exiting.\n");
        return 1;
    }
    printf("Random start: (%d, %d)\n", start.row, start.col);

    // Call recursive DFS
    if (dfs_recursive(start.row, start.col)){
        // dfs_recursive prints exit message when it finds the exit
    } else {
        printf("No exit found.\n");
    }

    return 0;
}

/******** HELPER FUNCTIONS ********/
// Here give your own implementations.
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
    // If fewer than MAX lines read, fill the rest with default maze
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
// Check if (r,c) is an exit (outside bounds)
int is_exit(int r, int c){
    return !in_bounds(r,c);
}
// Check if cell (r,c) is available (not wall or visited)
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