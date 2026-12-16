#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "queue.h"   // queue ADT
#include <ctype.h>//used for isspac function for input parsing 
#include <unistd.h> // This is used for sleep function

#define MAX 8     // Maze dimension 8x8

char maze[MAX][MAX];

/*********** FUNCTION PROTOTYPES ***********/
void load_maze();
void print_maze();
int in_bounds(int r, int c);
int is_exit(int r, int c);
int available(int r, int c);
void mark(int r, int c);
position find_random_start();

/*********** MAIN PROGRAM ***********/
int main() {

    printf("Enter the queue size: ");
    int qsize = 0;
    if (scanf("%d", &qsize) != 1){
        fprintf(stderr, "Failed to read queue size\n");
        return 1;
    }
    if (qsize <= 0) qsize = 20; // default fallback
    create_queue(qsize);

    load_maze();
    printf("Maze loaded successfully:\n");
    print_maze();

    // Choose random start
    position curr = find_random_start();
    if (curr.row == -1) {
        fprintf(stderr, "No available starting cell found. Exiting.\n");
        clear_q();
        return 1;
    }
    printf("Random starting point: (%d, %d)\n", curr.row, curr.col);

    // Enqueue start
    add(curr.row, curr.col, qsize);

    while (!isEmpty()){
        position p = remove_q();
        printf("Dequeued (%d, %d)\n", p.row, p.col);

        // mark visited (visited when dequeued)
        mark(p.row, p.col);
        print_maze();

        // Explore neighbors: up, down, left, right
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++){
            int nr = p.row + dr[k];
            int nc = p.col + dc[k];
            if (!in_bounds(nr, nc)){
                printf("EXIT found at (%d, %d) — out of boundary!\n", nr, nc);
                clear_q();
                return 0;
            }
            if (available(nr, nc)){
                // mark as queued to avoid duplicates
                maze[nr][nc] = '.';
                add(nr, nc, qsize);
            }
        }
    }

    printf("No exit found.\n");
    clear_q();
    return 0;
}

/*********** HELPER FUNCTIONS ***********/
// Try to read 8 lines of maze from stdin; if not available, use a default maze.
void load_maze(){
    char buf[256];
    int row = 0;
    // Read up to MAX lines; skip leading empty lines
    while (row < MAX && fgets(buf, sizeof(buf), stdin)){
        // strip newline
        size_t len = strlen(buf);
        while (len > 0 && (buf[len-1] == '\n' || buf[len-1] == '\r')){ buf[--len] = '\0'; }
        // if the line is empty, skip it
        if (len == 0) continue;
        for (int col = 0; col < MAX; col++){
            if (col < (int)len && buf[col] == '*') maze[row][col] = '*';
            else maze[row][col] = ' ';
        }
        row++;
    }
    // If we read fewer than MAX rows, fill remaining rows with spaces (or a default maze)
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
        // If we didn't read any lines from input, use the default maze
        if (row == 0){
            for (int r = 0; r < MAX; r++){
                for (int c = 0; c < MAX; c++){
                    maze[r][c] = def[r][c] == '*' ? '*' : ' ';
                }
            }
        } else {
            for (int r = row; r < MAX; r++){
                for (int c = 0; c < MAX; c++) maze[r][c] = ' ';
            }
        }
    }
}

void print_maze(){
    for (int r = 0; r < MAX; r++){
        for (int c = 0; c < MAX; c++){
            printf("%c", maze[r][c]);
        }
        printf("\n");
    }
}

int in_bounds(int r, int c){
    return (r >= 0 && r < MAX && c >= 0 && c < MAX);
}

int is_exit(int r, int c){
    // exit is stepping outside bounds
    return !in_bounds(r, c);
}
// Check if cell is available (within bounds and not a wall or visited)
int available(int r, int c){
    if (!in_bounds(r,c)) return 0;
    return (maze[r][c] == ' ');
}
// Mark cell as visited
void mark(int r, int c){
    if (in_bounds(r,c)) maze[r][c] = '+';
}

position find_random_start(){
    // Collect all available cells then pick one at random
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
    if (count == 0){
        position p; p.row = -1; p.col = -1; return p; // no start available
    }
    srand((unsigned) time(NULL));
    int idx = rand() % count;
    return list[idx];
}