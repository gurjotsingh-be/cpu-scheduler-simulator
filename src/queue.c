#include <stdio.h>
#include <stdlib.h>
#include "../include/process.h"

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = NULL;
    q->rear = NULL;
    return q;
}

void enqueue(Queue* q, Process p) {
    ProcessNode* newNode = (ProcessNode*)malloc(sizeof(ProcessNode));
    newNode->process = p;
    newNode->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    
    q->rear->next = newNode;
    q->rear = newNode;
}

Process dequeue(Queue* q) {
    if (q->front == NULL) {
        Process empty = {0};
        return empty;
    }
    
    ProcessNode* temp = q->front;
    Process p = temp->process;
    q->front = q->front->next;
    
    if (q->front == NULL)
        q->rear = NULL;
    
    free(temp);
    return p;
}

int isEmpty(Queue* q) {
    return q->front == NULL;
}

void displayQueue(Queue* q) {
    ProcessNode* current = q->front;
    printf("Queue: ");
    while (current != NULL) {
        printf("P%d ", current->process.pid);
        current = current->next;
    }
    printf("\n");
}

void destroyQueue(Queue* q) {
    while (!isEmpty(q)) {
        dequeue(q);
    }
    free(q);
}
