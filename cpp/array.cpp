#include "array.h"
#include <utility>
Array::Array(int cap) : data(new std::string[cap > 0 ? cap : 0]), size(0), capacity(cap > 0 ? cap : 0) {}
Array::~Array() { delete[] data; }
Array::Array(const Array& other)
    : data(new std::string[other.capacity]), size(other.size), capacity(other.capacity) {
    for (int i = 0; i < size; ++i) data[i] = other.data[i];
}
Array& Array::operator=(const Array& other) {
    if (this == &other) return *this;
    Array copy(other);
    return *this = std::move(copy);
}
Array::Array(Array&& other) noexcept
    : data(other.data), size(other.size), capacity(other.capacity) {
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}
Array& Array::operator=(Array&& other) noexcept {
    if (this == &other) return *this;
    delete[] data;
    data = other.data;
    size = other.size;
    capacity = other.capacity;
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
    return *this;
}
void Array::addAtEnd(const std::string& val) {
    if (size >= capacity) return;
    data[size++] = val;
}
void Array::addAtIndex(int idx, const std::string& val) {
    if (idx < 0 || idx > size || size >= capacity) return;
    for (int i = size; i > idx; --i) data[i] = data[i - 1];
    data[idx] = val;
    ++size;
}
std::string Array::get(int idx) const {
    return (idx >= 0 && idx < size) ? data[idx] : "";
}
void Array::removeAt(int idx) {
    if (idx < 0 || idx >= size) return;
    for (int i = idx; i < size - 1; ++i) data[i] = data[i + 1];
    --size;
}
void Array::replace(int idx, const std::string& val) {
    if (idx >= 0 && idx < size) data[idx] = val;
}
int Array::getSize() const { return size; }
void Array::print(std::ostream& os) const {
    for (int i = 0; i < size; ++i) os << data[i] << " ";
    os << "\n";
}
std::vector<std::string> Array::values() const {
    if (size == 0) return {};
    return std::vector<std::string>(data, data + size);
}
void Array::loadValues(const std::vector<std::string>& vals) {
    size = 0;
    for (const auto& v : vals) addAtEnd(v);
}
