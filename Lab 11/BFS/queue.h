# ifndef QUEUE_H
# define QUEUE_H

typedef struct{
    int row;
    int col;
}position;

void create_queue(int size);
void clear_q();
int isFull(int size);
int isEmpty();
void add(int row, int col, int size);
position remove_q();
void display_queue(); // Function to display the elements of the queue

#endif