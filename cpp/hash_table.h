#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include <string>
#include <vector>
#include <utility>

class HashTable {
private:
    static const int EMPTY = 0;
    static const int OCCUPIED = 1;
    static const int DELETED = 2;

    struct Slot {
        std::string key;
        std::string value;
        int state;
    };

    Slot* table;
    size_t capacity;
    size_t size;
    int method;
    size_t collisions;

    static size_t hash1(const std::string& key, size_t mod);
    static size_t hash2(const std::string& key, size_t mod);
    static size_t nextPrime(size_t n);
    void rehash();

public:
    HashTable(size_t cap = 8, int method = 1);
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insert(const std::string& key, const std::string& value);
    bool search(const std::string& key) const;
    std::string get(const std::string& key) const;
    void remove(const std::string& key);
    std::vector<std::pair<std::string, std::string>> items() const;
    size_t getSize() const;
    size_t getCollisions() const;
};

#endif