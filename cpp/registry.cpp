#include "registry.h"
#include <cstring>
#include <iostream>
using namespace std;

void regInit(Registry& r) {
    r.head = nullptr;
    r.count = 0;
}

Entry* regFind(Registry& r, const char* name) {
    Entry* cur = r.head;
    while (cur) {
        if (strcmp(cur->name, name) == 0) return cur;
        cur = cur->next;
    }
    return nullptr;
}

Entry* regCreate(Registry& r, const char* name, char type) {
    // Конструкторы Array, SList, DList, Stack, Queue, HashTable,
    // CompleteBinaryTree вызываются автоматически как члены Entry.
    Entry* e = new Entry;
    strncpy(e->name, name, 63);
    e->name[63] = 0;
    e->type = type;

    e->next = r.head;
    r.head = e;
    r.count++;
    return e;
}

Entry* regGetOrCreate(Registry& r, const char* name, char type) {
    Entry* e = regFind(r, name);
    if (e) {
        if (e->type != type) {
            cout << "ERROR: name '" << name
                 << "' already used for another type\n";
            return nullptr;
        }
        return e;
    }
    return regCreate(r, name, type);
}

void regFree(Registry& r) {
    // Деструкторы членов Entry (Array, SList, DList, Stack, Queue,
    // HashTable, CompleteBinaryTree) освобождают память автоматически.
    Entry* cur = r.head;
    while (cur) {
        Entry* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    r.head = nullptr;
    r.count = 0;
}