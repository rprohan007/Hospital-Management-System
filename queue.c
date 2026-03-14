#include "queue.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Initialize queue
void init_queue(Queue *q) {
    q->front = q->rear = NULL;
}

// Check if queue is empty
int is_empty(Queue *q) {
    return q->front == NULL;
}

// Enqueue an appointment
void queue_enqueue(Queue *q, Appointment *a) {
    QueueNode *newnode = malloc(sizeof(QueueNode));
    if (!newnode) return;
    newnode->data = *a;
    newnode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newnode;
    } else {
        q->rear->next = newnode;
        q->rear = newnode;
    }
}

// Dequeue the front appointment
Appointment dequeue(Queue *q) {
    Appointment a = {0};
    if (is_empty(q)) return a;

    QueueNode *temp = q->front;
    a = temp->data;
    q->front = temp->next;
    if (q->front == NULL)
        q->rear = NULL;

    free(temp);
    return a;
}

// Display all appointments (for reports)
void queue_display(Queue *q) {
    printf("\n---Appointments Queue---\n");
    QueueNode *temp = q->front;
    while (temp) {
        printf("ID:%d  Patient:%s  Doctor:%s  Date:%s\n",
               temp->data.id,
               temp->data.patient_name,
               temp->data.doctor_name,
               temp->data.date);
        temp = temp->next;
    }
}

// Dequeue by patient name
int dequeue_by_name(Queue *q, const char *patient_name) {
    if (is_empty(q)) return 0;

    Queue temp;
    init_queue(&temp);
    int removed = 0;

    while (!is_empty(q)) {
        Appointment a = dequeue(q);
        if (strcmp(a.patient_name, patient_name) == 0) {
            removed = 1;
            continue;
        }
        queue_enqueue(&temp, &a);
    }

    *q = temp;
    return removed;
}