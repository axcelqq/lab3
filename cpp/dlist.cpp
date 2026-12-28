#include "dlist.h"

DList::DList() : head(nullptr), tail(nullptr), size(0) {}

DList::~DList() {
    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

void DList::addHead(const std::string& val) {
    Node* n = new Node{val, nullptr, head};
    if (head) head->prev = n;
    else tail = n;
    head = n;
    ++size;
}

void DList::addTail(const std::string& val) {
    Node* n = new Node{val, tail, nullptr};
    if (tail) tail->next = n;
    else head = n;
    tail = n;
    ++size;
}

void DList::addAfterHead(const std::string& val) {
    if (!head || !head->next) { addTail(val); return; }
    Node* n = new Node{val, head, head->next};
    head->next->prev = n;
    head->next = n;
    ++size;
}

void DList::addBeforeTail(const std::string& val) {
    if (!head || head == tail) { addHead(val); return; }
    Node* n = new Node{val, tail->prev, tail};
    tail->prev->next = n;
    tail->prev = n;
    ++size;
}

void DList::removeHead() {
    if (!head) return;
    Node* tmp = head;
    head = head->next;
    if (head) head->prev = nullptr;
    else tail = nullptr;
    delete tmp;
    --size;
}

void DList::removeTail() {
    if (!tail) return;
    Node* tmp = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete tmp;
    --size;
}

void DList::removeAfterHead() {
    if (!head || !head->next) return;
    Node* tmp = head->next;
    head->next = tmp->next;
    if (tmp->next) tmp->next->prev = head;
    else tail = head;
    delete tmp;
    --size;
}

void DList::removeBeforeTail() {
    if (!tail || !tail->prev) { removeHead(); return; }
    Node* tmp = tail->prev;
    tail->prev = tmp->prev;
    if (tmp->prev) tmp->prev->next = tail;
    else head = tail;
    delete tmp;
    --size;
}

void DList::removeBeforeValue(const std::string& val) {
    Node* cur = head;
    while (cur && cur->data != val) cur = cur->next;
    if (!cur || !cur->prev) return;
    Node* tmp = cur->prev;
    if (tmp->prev) {
        tmp->prev->next = cur;
        cur->prev = tmp->prev;
    } else {
        head = cur;
        cur->prev = nullptr;
    }
    delete tmp;
    --size;
}

void DList::removeAfterValue(const std::string& val) {
    Node* cur = head;
    while (cur && cur->data != val) cur = cur->next;
    if (!cur || !cur->next) return;
    Node* tmp = cur->next;
    if (tmp->next) {
        tmp->next->prev = cur;
        cur->next = tmp->next;
    } else {
        tail = cur;
        cur->next = nullptr;
    }
    delete tmp;
    --size;
}

void DList::removeByValue(const std::string& val) {
    Node* cur = head;
    while (cur && cur->data != val) cur = cur->next;
    if (!cur) return;
    if (cur->prev) cur->prev->next = cur->next;
    else head = cur->next;
    if (cur->next) cur->next->prev = cur->prev;
    else tail = cur->prev;
    delete cur;
    --size;
}

int DList::searchByValue(const std::string& val) const {
    Node* cur = head;
    int idx = 0;
    while (cur) {
        if (cur->data == val) return idx;
        cur = cur->next;
        ++idx;
    }
    return -1;
}

int DList::getSize() const { return size; }

void DList::printForward(std::ostream& os) const {
    for (Node* cur = head; cur; cur = cur->next) os << cur->data << " ";
    os << "\n";
}

void DList::printBackward(std::ostream& os) const {
    for (Node* cur = tail; cur; cur = cur->prev) os << cur->data << " ";
    os << "\n";
}

std::vector<std::string> DList::values() const {
    std::vector<std::string> out;
    for (Node* cur = head; cur; cur = cur->next) out.push_back(cur->data);
    return out;
}