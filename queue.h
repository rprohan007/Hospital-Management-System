#ifndef QUEUE_H
#define QUEUE_H

typedef struct {
    int id;
    char patient_name[100];
    char doctor_name[100];
    char date[50];
} Appointment;

typedef struct QueueNode {
    Appointment data;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
} Queue;

void init_queue(Queue *q);
int is_empty(Queue *q);
void queue_enqueue(Queue *q, Appointment *a);
Appointment dequeue(Queue *q);
void queue_display(Queue *q);
int dequeue_by_name(Queue *q, const char *patient_name);

#endif