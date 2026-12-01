#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

// An ordinary (not self-balancing) binary search tree map: string -> int.
// Iterative operations avoid recursion-depth problems on a skewed tree.
class BSTMap {
public:
    BSTMap();
    ~BSTMap();

    BSTMap(const BSTMap&) = delete;
    BSTMap& operator=(const BSTMap&) = delete;

    void insert(const std::string& key, int value);
    bool contains(const std::string& key) const;
    std::optional<int> get(const std::string& key) const;
    bool erase(const std::string& key);

    std::size_t size() const;
    int height() const;
    std::size_t estimatedMemoryBytes() const;
    std::vector<std::pair<std::string, int>> inOrder() const;

private:
    struct Node {
        std::string key;
        int value;
        Node* left;
        Node* right;

        Node(const std::string& k, int v)
            : key(k), value(v), left(nullptr), right(nullptr) {}
    };

    Node* root_;
    std::size_t size_;

    void clear();
};
