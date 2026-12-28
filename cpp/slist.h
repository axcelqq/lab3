#ifndef SLIST_H
#define SLIST_H
#include <string>
#include <vector>
#include <ostream>

class SList {
private:
    struct Node {
        std::string data;
        Node* next;
    };
    Node* head;
    Node* tail;
    int size;

public:
    SList();
    ~SList();
    SList(const SList&) = delete;
    SList& operator=(const SList&) = delete;

    void addHead(const std::string& val);
    void addTail(const std::string& val);
    void addAfterHead(const std::string& val);
    void addBeforeTail(const std::string& val);
    void removeHead();
    void removeTail();
    void removeAfterHead();
    void removeBeforeTail();
    void removeBeforeValue(const std::string& val);
    void removeAfterValue(const std::string& val);
    void removeByValue(const std::string& val);
    int searchByValue(const std::string& val) const;
    int getSize() const;
    void print(std::ostream& os) const;
    void printWithIndices(std::ostream& os) const;
    std::vector<std::string> values() const;
};

#endif