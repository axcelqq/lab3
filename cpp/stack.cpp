#include "stack.h"

Stack::Stack() : top(nullptr), size(0) {}

Stack::~Stack() {
    while (top) {
        Node* tmp = top;
        top = top->next;
        delete tmp;
    }
}

void Stack::push(const std::string& val) {
    Node* n = new Node{val, top};
    top = n;
    ++size;
}

std::string Stack::pop() {
    if (!top) return "";
    Node* tmp = top;
    std::string val = tmp->data;
    top = top->next;
    delete tmp;
    --size;
    return val;
}

std::string Stack::peek() const {
    return top ? top->data : "";
}

int Stack::getSize() const { return size; }

void Stack::print(std::ostream& os) const {
    for (Node* cur = top; cur; cur = cur->next) os << cur->data << " ";
    os << "\n";
}

std::vector<std::string> Stack::values() const {
    std::vector<std::string> out;
    for (Node* cur = top; cur; cur = cur->next) out.push_back(cur->data);
    return out;
}