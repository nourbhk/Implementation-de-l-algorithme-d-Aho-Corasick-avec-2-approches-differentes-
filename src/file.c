#include "file.h"
#include <stdlib.h>
#include <stdio.h>

struct Queue {
    int *data;
    int front, rear, size, capacity;
};

Queue createQueue(int maxSize) {
    Queue q = malloc(sizeof(*q));
    if (!q) { perror("malloc queue"); exit(1); }
    
    q->data = malloc(maxSize * sizeof(int));
    if (!q->data) { perror("malloc queue data"); exit(1); }
    
    q->front = q->size = 0;
    q->rear = maxSize - 1;
    q->capacity = maxSize;
    return q;
}

void freeQueue(Queue q) {
    if (q) {
        free(q->data);
        free(q);
    }
}

void Enfiler(Queue q, int value) {
    if (q->size >= q->capacity) {
        fprintf(stderr, "Error: Queue overflow\n");
        exit(1);
    }
    q->rear = (q->rear + 1) % q->capacity;
    q->data[q->rear] = value;
    q->size++;
}

int Defiler(Queue q) {
    if (q->size == 0) {
        fprintf(stderr, "Error: Queue underflow\n");
        exit(1);
    }
    int item = q->data[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->size--;
    return item;
}

int isEmptyQueue(Queue q) {
    return q->size == 0;
}