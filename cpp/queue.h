#ifndef QUEUE_H
#define QUEUE_H
#include <string>
#include <vector>
#include <ostream>

class Queue {
private:
    struct Node {
        std::string data;
        Node* next;
    };
    Node* front;
    Node* rear;
    int size;

public:
    Queue();
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void push(const std::string& val);
    std::string pop();
    std::string getFront() const;
    int getSize() const;
    void print(std::ostream& os) const;
    std::vector<std::string> values() const;
};

#endif