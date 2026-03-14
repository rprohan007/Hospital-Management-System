#ifndef HASH_H
#define HASH_H
#include "patient.h"
#define TABLE_SIZE 101

typedef struct Node {
    Patient data;
    struct Node *next;
} Node;

typedef struct {
    Node *table[TABLE_SIZE];
} HashTable;

void hash_init(HashTable *h);
unsigned int hash_func(const char *key);
void hash_insert(HashTable *h, Patient *p);
Patient *hash_search(HashTable *h, const char *name);
void hash_free(HashTable *h);

#endif
