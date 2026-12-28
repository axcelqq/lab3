#include "hash_table.h"
#include <iostream>

size_t HashTable::hash1(const std::string& key, size_t mod) {
    size_t h = 5381;
    for (char c : key) h = ((h << 5) + h) + c;
    return h % mod;
}

size_t HashTable::hash2(const std::string& key, size_t mod) {
    size_t h = 0;
    for (char c : key) h = c + (h << 6) + (h << 16) - h;
    size_t step = h % mod;
    if (step == 0) step = 1;
    return step;
}

size_t HashTable::nextPrime(size_t n) {
    while (true) {
        if (n <= 1) { n++; continue; }
        if (n == 2) return n;
        if (n % 2 == 0) { n++; continue; }
        bool prime = true;
        for (size_t i = 3; i * i <= n; i += 2)
            if (n % i == 0) { prime = false; break; }
        if (prime) return n;
        n++;
    }
}

HashTable::HashTable(size_t cap, int method)
    : capacity(nextPrime(cap)), size(0), method(method), collisions(0) {
    table = new Slot[capacity];
    for (size_t i = 0; i < capacity; ++i) table[i].state = EMPTY;
}

HashTable::~HashTable() { delete[] table; }

void HashTable::rehash() {
    size_t oldCap = capacity;
    Slot* oldTable = table;
    size_t oldCollisions = collisions;

    capacity = nextPrime(capacity * 2);
    table = new Slot[capacity];
    for (size_t i = 0; i < capacity; ++i) table[i].state = EMPTY;
    size = 0;
    collisions = 0;

    for (size_t i = 0; i < oldCap; ++i) {
        if (oldTable[i].state == OCCUPIED) {
            insert(oldTable[i].key, oldTable[i].value);
        }
    }
    delete[] oldTable;
    collisions = oldCollisions + collisions;
}

void HashTable::insert(const std::string& key, const std::string& value) {
    if ((size + 1) * 10 >= capacity * 9) rehash();

    size_t idx = hash1(key, capacity);
    size_t step = hash2(key, capacity);
    size_t freePos = capacity;
    for (size_t i = 0; i < capacity; ++i) {
        size_t pos = (method == 1) ? (idx + i) % capacity : (idx + i * step) % capacity;
        if (table[pos].state == OCCUPIED && table[pos].key == key) {
            table[pos].value = value;
            return;
        }
        if (table[pos].state != OCCUPIED && freePos == capacity) freePos = pos;
        if (table[pos].state == EMPTY) break;
        if (table[pos].state == OCCUPIED) ++collisions;
    }
    table[freePos] = Slot{key, value, OCCUPIED};
    ++size;
}

bool HashTable::search(const std::string& key) const {
    size_t idx = hash1(key, capacity);
    size_t step = hash2(key, capacity);
    size_t i = 0;

    while (i <= capacity) {
        size_t pos = (method == 1) ? (idx + i) % capacity
                                   : (idx + i * step) % capacity;
        if (table[pos].state == EMPTY) return false;
        if (table[pos].state == OCCUPIED && table[pos].key == key) return true;
        ++i;
    }
    return false;
}

std::string HashTable::get(const std::string& key) const {
    size_t idx = hash1(key, capacity);
    size_t step = hash2(key, capacity);
    size_t i = 0;

    while (i <= capacity) {
        size_t pos = (method == 1) ? (idx + i) % capacity
                                   : (idx + i * step) % capacity;
        if (table[pos].state == EMPTY) return "";
        if (table[pos].state == OCCUPIED && table[pos].key == key)
            return table[pos].value;
        ++i;
    }
    return "";
}

void HashTable::remove(const std::string& key) {
    size_t idx = hash1(key, capacity);
    size_t step = hash2(key, capacity);
    size_t i = 0;

    while (i <= capacity) {
        size_t pos = (method == 1) ? (idx + i) % capacity
                                   : (idx + i * step) % capacity;
        if (table[pos].state == EMPTY) return;
        if (table[pos].state == OCCUPIED && table[pos].key == key) {
            table[pos].state = DELETED;
            --size;
            return;
        }
        ++i;
    }
}

size_t HashTable::getSize() const { return size; }
size_t HashTable::getCollisions() const { return collisions; }

std::vector<std::pair<std::string, std::string>> HashTable::items() const {
    std::vector<std::pair<std::string, std::string>> result;
    for (size_t i = 0; i < capacity; ++i)
        if (table[i].state == OCCUPIED) result.emplace_back(table[i].key, table[i].value);
    return result;
}
