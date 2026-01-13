#ifndef QUEUE_H
#define QUEUE_H

typedef struct Queue *Queue;

Queue createQueue(int maxSize);
void freeQueue(Queue q);
void Enfiler(Queue q, int value);  
int Defiler(Queue q);               
int isEmptyQueue(Queue q);

#endif