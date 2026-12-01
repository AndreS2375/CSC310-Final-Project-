#include "BSTMap.h"

#include <algorithm>
#include <queue>
#include <stack>

BSTMap::BSTMap() : root_(nullptr), size_(0) {}

BSTMap::~BSTMap() {
    clear();
}

void BSTMap::clear() {
    if (root_ == nullptr) {
        return;
    }

    std::stack<Node*> pending;
    pending.push(root_);

    while (!pending.empty()) {
        Node* current = pending.top();
        pending.pop();

        if (current->left) pending.push(current->left);
        if (current->right) pending.push(current->right);
        delete current;
    }

    root_ = nullptr;
    size_ = 0;
}

void BSTMap::insert(const std::string& key, int value) {
    Node** current = &root_;

    while (*current != nullptr) {
        if (key == (*current)->key) {
            (*current)->value = value;
            return;
        }

        if (key < (*current)->key) {
            current = &((*current)->left);
        } else {
            current = &((*current)->right);
        }
    }

    *current = new Node(key, value);
    ++size_;
}

std::optional<int> BSTMap::get(const std::string& key) const {
    Node* current = root_;

    while (current != nullptr) {
        if (key == current->key) {
            return current->value;
        }
        current = (key < current->key) ? current->left : current->right;
    }

    return std::nullopt;
}

bool BSTMap::contains(const std::string& key) const {
    return get(key).has_value();
}

bool BSTMap::erase(const std::string& key) {
    Node** link = &root_;

    while (*link != nullptr && (*link)->key != key) {
        if (key < (*link)->key) {
            link = &((*link)->left);
        } else {
            link = &((*link)->right);
        }
    }

    if (*link == nullptr) {
        return false;
    }

    Node* target = *link;

    // Case 1 or 2: zero or one child.
    if (target->left == nullptr || target->right == nullptr) {
        *link = (target->left != nullptr) ? target->left : target->right;
        delete target;
        --size_;
        return true;
    }

    // Case 3: two children. Replace with in-order successor.
    Node** successorLink = &(target->right);
    while ((*successorLink)->left != nullptr) {
        successorLink = &((*successorLink)->left);
    }

    Node* successor = *successorLink;
    target->key = successor->key;
    target->value = successor->value;

    *successorLink = successor->right;
    delete successor;
    --size_;
    return true;
}

std::size_t BSTMap::size() const {
    return size_;
}

int BSTMap::height() const {
    if (root_ == nullptr) {
        return 0;
    }

    // Height is counted in nodes: an empty tree is 0; a one-node tree is 1.
    std::queue<std::pair<Node*, int>> pending;
    pending.push({root_, 1});
    int maxHeight = 0;

    while (!pending.empty()) {
        auto item = pending.front();
        pending.pop();

        Node* current = item.first;
        int depth = item.second;
        maxHeight = std::max(maxHeight, depth);

        if (current->left) pending.push({current->left, depth + 1});
        if (current->right) pending.push({current->right, depth + 1});
    }

    return maxHeight;
}

std::size_t BSTMap::estimatedMemoryBytes() const {
    // Approximation: node object, two child pointers, and key capacity.
    std::size_t total = 0;
    std::stack<Node*> pending;
    if (root_) pending.push(root_);

    while (!pending.empty()) {
        Node* current = pending.top();
        pending.pop();

        total += sizeof(Node) + current->key.capacity() + 1;
        if (current->left) pending.push(current->left);
        if (current->right) pending.push(current->right);
    }

    return total;
}

std::vector<std::pair<std::string, int>> BSTMap::inOrder() const {
    std::vector<std::pair<std::string, int>> result;
    std::stack<Node*> pending;
    Node* current = root_;

    while (current != nullptr || !pending.empty()) {
        while (current != nullptr) {
            pending.push(current);
            current = current->left;
        }

        current = pending.top();
        pending.pop();
        result.push_back({current->key, current->value});
        current = current->right;
    }

    return result;
}
