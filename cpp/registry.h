#ifndef REGISTRY_H
#define REGISTRY_H

#include "array.h"
#include "slist.h"
#include "dlist.h"
#include "stack.h"
#include "queue.h"
#include "hash_table.h"
#include "complete_binary_tree.h"

struct Entry {
    char name[64];
    char type;                  // 'M','F','L','S','Q','T','H'
    Array arr;
    SList fl;
    DList dl;
    Stack st;
    Queue q;
    HashTable ht;
    CompleteBinaryTree tr;
    Entry* next;

    Entry() : type(0), next(nullptr) {
        name[0] = 0;
    }
};

struct Registry {
    Entry* head;
    int count;
};

void   regInit(Registry& r);
Entry* regFind(Registry& r, const char* name);
Entry* regCreate(Registry& r, const char* name, char type);
Entry* regGetOrCreate(Registry& r, const char* name, char type);
void   regFree(Registry& r);

#endif