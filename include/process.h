#ifndef PROCESS_H
#define PROCESS_H

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int remaining_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
    int start_time;
    int is_completed;
    int first_run;
} Process;

typedef struct ProcessNode {
    Process process;
    struct ProcessNode* next;
} ProcessNode;

typedef struct {
    ProcessNode* front;
    ProcessNode* rear;
} Queue;

Queue* createQueue();
void enqueue(Queue* q, Process p);
Process dequeue(Queue* q);
int isEmpty(Queue* q);
void displayQueue(Queue* q);
void destroyQueue(Queue* q);

#endif
