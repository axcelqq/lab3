#include "registry.h"
#include <chrono>
#include <iostream>

template <class F>
void measure(const char* name, F operation) {
    const int n = 100000;
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < n; ++i) operation();
    auto finish = std::chrono::steady_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(finish - start).count();
    std::cout << name << ": " << double(ns) / n << " ns/pair (" << n << " repetitions)\n";
}
int main() {
    Array a; SList sl; DList dl; Stack s; Queue q; HashTable h; CompleteBinaryTree t;
    measure("Array", [&]{ a.addAtEnd("x"); a.removeAt(0); });
    measure("SList", [&]{ sl.addHead("x"); sl.removeHead(); });
    measure("DList", [&]{ dl.addHead("x"); dl.removeHead(); });
    measure("Stack", [&]{ s.push("x"); s.pop(); });
    measure("Queue", [&]{ q.push("x"); q.pop(); });
    measure("HashTable", [&]{ h.insert("x","v"); h.remove("x"); });
    measure("Tree", [&]{ t.insert("x"); t.remove("x"); });
}
