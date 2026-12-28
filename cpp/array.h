#ifndef ARRAY_H
#define ARRAY_H
#include <string>
#include <vector>
#include <ostream>

class Array {
private:
    std::string* data;
    int size;
    int capacity;

public:
    explicit Array(int cap = 100);
    ~Array();

    Array(const Array& other);
    Array& operator=(const Array& other);
    Array(Array&& other) noexcept;
    Array& operator=(Array&& other) noexcept;

    void addAtEnd(const std::string& val);
    void addAtIndex(int idx, const std::string& val);
    std::string get(int idx) const;
    void removeAt(int idx);
    void replace(int idx, const std::string& val);
    int getSize() const;
    void print(std::ostream& os) const;

    std::vector<std::string> values() const;
    void loadValues(const std::vector<std::string>& vals);
};

#endif