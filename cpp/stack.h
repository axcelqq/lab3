#ifndef STACK_H
#define STACK_H
#include <string>
#include <vector>
#include <ostream>

class Stack {
private:
    struct Node {
        std::string data;
        Node* next;
    };
    Node* top;
    int size;

public:
    Stack();
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const std::string& val);
    std::string pop();
    std::string peek() const;
    int getSize() const;
    void print(std::ostream& os) const;
    std::vector<std::string> values() const;
};

#endif