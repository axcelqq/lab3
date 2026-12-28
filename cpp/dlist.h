#ifndef DLIST_H
#define DLIST_H
#include <string>
#include <vector>
#include <ostream>

class DList {
private:
    struct Node {
        std::string data;
        Node* prev;
        Node* next;
    };
    Node* head;
    Node* tail;
    int size;

public:
    DList();
    ~DList();
    DList(const DList&) = delete;
    DList& operator=(const DList&) = delete;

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
    void printForward(std::ostream& os) const;
    void printBackward(std::ostream& os) const;
    std::vector<std::string> values() const;
};

#endif