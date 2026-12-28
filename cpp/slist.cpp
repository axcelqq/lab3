#include "slist.h"

SList::SList() : head(nullptr), tail(nullptr), size(0) {}

SList::~SList() {
    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

void SList::addHead(const std::string& val) {
    Node* n = new Node{val, head};
    if (!head) tail = n;
    head = n;
    ++size;
}

void SList::addTail(const std::string& val) {
    Node* n = new Node{val, nullptr};
    if (!head) {
        head = tail = n;
    } else {
        tail->next = n;
        tail = n;
    }
    ++size;
}

void SList::addAfterHead(const std::string& val) {
    if (!head || !head->next) {
        addTail(val);
        return;
    }
    Node* n = new Node{val, head->next};
    head->next = n;
    ++size;
}

void SList::addBeforeTail(const std::string& val) {
    if (!head || head == tail) {
        addHead(val);
        return;
    }
    Node* cur = head;
    while (cur->next != tail && cur->next) cur = cur->next;
    Node* n = new Node{val, tail};
    cur->next = n;
    ++size;
}

void SList::removeHead() {
    if (!head) return;
    Node* tmp = head;
    head = head->next;
    if (!head) tail = nullptr;
    delete tmp;
    --size;
}

void SList::removeTail() {
    if (!head) return;
    if (head == tail) {
        delete head;
        head = tail = nullptr;
        --size;
        return;
    }
    Node* cur = head;
    while (cur->next != tail) cur = cur->next;
    delete tail;
    tail = cur;
    tail->next = nullptr;
    --size;
}

void SList::removeAfterHead() {
    if (!head || !head->next) return;
    Node* tmp = head->next;
    head->next = tmp->next;
    if (tmp == tail) tail = head;
    delete tmp;
    --size;
}

void SList::removeBeforeTail() {
    if (!head || head == tail || head->next == tail) {
        removeHead();
        return;
    }
    Node* cur = head;
    while (cur->next != tail && cur->next->next != tail) cur = cur->next;
    Node* tmp = cur->next;
    cur->next = tail;
    delete tmp;
    --size;
}

void SList::removeBeforeValue(const std::string& val) {
    if (!head) return;
    Node* cur = head;
    Node* prev = nullptr;
    Node* prevPrev = nullptr;
    while (cur && cur->data != val) {
        prevPrev = prev;
        prev = cur;
        cur = cur->next;
    }
    if (!cur || !prev) return;
    if (prevPrev) prevPrev->next = cur;
    else head = cur;
    delete prev;
    --size;
}

void SList::removeAfterValue(const std::string& val) {
    Node* cur = head;
    while (cur && cur->data != val) cur = cur->next;
    if (!cur || !cur->next) return;
    Node* tmp = cur->next;
    cur->next = tmp->next;
    if (tmp == tail) tail = cur;
    delete tmp;
    --size;
}

void SList::removeByValue(const std::string& val) {
    if (!head) return;
    if (head->data == val) { removeHead(); return; }
    Node* cur = head;
    while (cur->next && cur->next->data != val) cur = cur->next;
    if (!cur->next) return;
    Node* tmp = cur->next;
    cur->next = tmp->next;
    if (tmp == tail) tail = cur;
    delete tmp;
    --size;
}

int SList::searchByValue(const std::string& val) const {
    Node* cur = head;
    int idx = 0;
    while (cur) {
        if (cur->data == val) return idx;
        cur = cur->next;
        ++idx;
    }
    return -1;
}

int SList::getSize() const { return size; }

void SList::print(std::ostream& os) const {
    for (Node* cur = head; cur; cur = cur->next) os << cur->data << " ";
    os << "\n";
}

void SList::printWithIndices(std::ostream& os) const {
    int idx = 0;
    for (Node* cur = head; cur; cur = cur->next, ++idx)
        os << "[" << idx << "]=" << cur->data << " ";
    os << "\n";
}

std::vector<std::string> SList::values() const {
    std::vector<std::string> out;
    for (Node* cur = head; cur; cur = cur->next) out.push_back(cur->data);
    return out;
}