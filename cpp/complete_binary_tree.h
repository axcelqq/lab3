#ifndef COMPLETE_BINARY_TREE_H
#define COMPLETE_BINARY_TREE_H

#include <string>
#include <vector>
#include <iostream>

class CompleteBinaryTree {
private:
    struct Node {
        std::string value;
        Node* left;
        Node* right;
        explicit Node(const std::string& v)
            : value(v), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int size;

    static void destroy(Node* node);
    static Node* insertNode(Node* node, const std::string& value, bool& added);
    static Node* findMin(Node* node);
    static Node* removeNode(Node* node, const std::string& value, bool& removed);
    static void collectPreOrder(Node* node, std::vector<std::string>& out);
    static void printPreOrder(Node* node);
    static void printInOrder(Node* node);
    static void printPostOrder(Node* node);

public:
    CompleteBinaryTree();
    ~CompleteBinaryTree();

    CompleteBinaryTree(const CompleteBinaryTree&) = delete;
    CompleteBinaryTree& operator=(const CompleteBinaryTree&) = delete;

    bool insert(const std::string& value);
    bool search(const std::string& value) const;
    bool remove(const std::string& value);
    bool isComplete() const;
    void clear();

    int getSize() const { return size; }
    std::vector<std::string> getElements() const;
    std::string getElement(int index) const;

    void print() const;
    void printPre() const;
    void printIn() const;
    void printPost() const;
};

#endif