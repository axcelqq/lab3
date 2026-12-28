#include "complete_binary_tree.h"
#include <queue>
#include <iostream>

using std::cout;

CompleteBinaryTree::CompleteBinaryTree() : root(nullptr), size(0) {}

CompleteBinaryTree::~CompleteBinaryTree() {
    clear();
}

void CompleteBinaryTree::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void CompleteBinaryTree::clear() {
    destroy(root);
    root = nullptr;
    size = 0;
}

auto CompleteBinaryTree::insertNode(Node* node, const std::string& value, bool& added) -> Node* {
    if (!node) {
        added = true;
        return new Node(value);
    }
    if (value < node->value) {
        node->left = insertNode(node->left, value, added);
    } else if (value > node->value) {
        node->right = insertNode(node->right, value, added);
    }
    return node;
}

bool CompleteBinaryTree::insert(const std::string& value) {
    bool added = false;
    root = insertNode(root, value, added);
    if (added) ++size;
    return added;
}

bool CompleteBinaryTree::search(const std::string& value) const {
    Node* cur = root;
    while (cur) {
        if (value == cur->value) return true;
        cur = (value < cur->value) ? cur->left : cur->right;
    }
    return false;
}

auto CompleteBinaryTree::findMin(Node* node) -> Node* {
    while (node && node->left) node = node->left;
    return node;
}

auto CompleteBinaryTree::removeNode(Node* node, const std::string& value, bool& removed) -> Node* {
    if (!node) return nullptr;

    if (value < node->value) {
        node->left = removeNode(node->left, value, removed);
    } else if (value > node->value) {
        node->right = removeNode(node->right, value, removed);
    } else {
        removed = true;
        if (!node->left) {
            Node* right = node->right;
            delete node;
            return right;
        }
        if (!node->right) {
            Node* left = node->left;
            delete node;
            return left;
        }
        Node* minNode = findMin(node->right);
        node->value = minNode->value;
        bool tmp = false;
        node->right = removeNode(node->right, minNode->value, tmp);
    }
    return node;
}

bool CompleteBinaryTree::remove(const std::string& value) {
    bool removed = false;
    root = removeNode(root, value, removed);
    if (removed) --size;
    return removed;
}

bool CompleteBinaryTree::isComplete() const {
    if (!root) return true;

    std::queue<Node*> q;
    q.push(root);
    bool seenGap = false;

    while (!q.empty()) {
        Node* n = q.front();
        q.pop();

        if (n->left) {
            if (seenGap) return false;
            q.push(n->left);
        } else {
            seenGap = true;
        }

        if (n->right) {
            if (seenGap) return false;
            q.push(n->right);
        } else {
            seenGap = true;
        }
    }
    return true;
}

void CompleteBinaryTree::print() const {
    cout << "Дерево(по уровням): [";
    if (root) {
        std::queue<Node*> q;
        q.push(root);
        bool first = true;
        while (!q.empty()) {
            Node* n = q.front();
            q.pop();
            if (!first) cout << ", ";
            cout << n->value;
            first = false;
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
    }
    cout << "]\n";
}

void CompleteBinaryTree::printPreOrder(Node* node) {
    if (!node) return;
    cout << node->value << " ";
    printPreOrder(node->left);
    printPreOrder(node->right);
}

void CompleteBinaryTree::printInOrder(Node* node) {
    if (!node) return;
    printInOrder(node->left);
    cout << node->value << " ";
    printInOrder(node->right);
}

void CompleteBinaryTree::printPostOrder(Node* node) {
    if (!node) return;
    printPostOrder(node->left);
    printPostOrder(node->right);
    cout << node->value << " ";
}

void CompleteBinaryTree::printPre() const {
    cout << "Pre-order: [ ";
    printPreOrder(root);
    cout << "]\n";
}

void CompleteBinaryTree::printIn() const {
    cout << "In-order: [ ";
    printInOrder(root);
    cout << "]\n";
}

void CompleteBinaryTree::printPost() const {
    cout << "Post-order: [ ";
    printPostOrder(root);
    cout << "]\n";
}

void CompleteBinaryTree::collectPreOrder(Node* node, std::vector<std::string>& out) {
    if (!node) return;
    out.push_back(node->value);
    collectPreOrder(node->left, out);
    collectPreOrder(node->right, out);
}

std::vector<std::string> CompleteBinaryTree::getElements() const {
    std::vector<std::string> out;
    collectPreOrder(root, out);
    return out;
}

std::string CompleteBinaryTree::getElement(int index) const {
    auto elements = getElements();
    if (index >= 0 && index < static_cast<int>(elements.size())) {
        return elements[index];
    }
    return "";
}