#include "hash.h"
#include <stdlib.h>
#include <string.h>

unsigned int hash_func(const char *key){
    unsigned int h=0;
    while(*key) h=(h*31)+*key++;
    return h%TABLE_SIZE;
}

void hash_init(HashTable *h){
    for(int i=0;i<TABLE_SIZE;i++) h->table[i]=NULL;
}

void hash_insert(HashTable *h, Patient *p){
    unsigned int idx=hash_func(p->name);
    Node *n=malloc(sizeof(Node));
    n->data=*p; n->next=h->table[idx];
    h->table[idx]=n;
}

Patient *hash_search(HashTable *h,const char *name){
    unsigned int idx=hash_func(name);
    for(Node *n=h->table[idx];n;n=n->next)
        if(strcmp(n->data.name,name)==0)
            return &n->data;
    return NULL;
}

void hash_free(HashTable *h){
    for(int i=0;i<TABLE_SIZE;i++){
        Node *n=h->table[i];
        while(n){Node *t=n; n=n->next; free(t);}
    }
}
