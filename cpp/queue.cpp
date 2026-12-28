#include "queue.h"

Queue::Queue() : front(nullptr), rear(nullptr), size(0) {}

Queue::~Queue() {
    while (front) {
        Node* tmp = front;
        front = front->next;
        delete tmp;
    }
}

void Queue::push(const std::string& val) {
    Node* n = new Node{val, nullptr};
    if (!rear) {
        front = rear = n;
    } else {
        rear->next = n;
        rear = n;
    }
    ++size;
}

std::string Queue::pop() {
    if (!front) return "";
    Node* tmp = front;
    std::string val = tmp->data;
    front = front->next;
    if (!front) rear = nullptr;
    delete tmp;
    --size;
    return val;
}

std::string Queue::getFront() const {
    return front ? front->data : "";
}

int Queue::getSize() const { return size; }

void Queue::print(std::ostream& os) const {
    for (Node* cur = front; cur; cur = cur->next) os << cur->data << " ";
    os << "\n";
}

std::vector<std::string> Queue::values() const {
    std::vector<std::string> out;
    for (Node* cur = front; cur; cur = cur->next) out.push_back(cur->data);
    return out;
}