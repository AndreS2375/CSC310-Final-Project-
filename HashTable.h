#pragma once

#include <cstddef>
#include <functional>
#include <list>
#include <optional>
#include <string>
#include <utility>
#include <vector>

// A string -> int hash map using separate chaining.
// forceCollisions=true is provided for the project's worst-case demonstration.
class HashTable {
public:
    explicit HashTable(std::size_t bucketCount = 101,
                       bool forceCollisions = false);

    void insert(const std::string& key, int value);
    bool contains(const std::string& key) const;
    std::optional<int> get(const std::string& key) const;
    bool erase(const std::string& key);

    std::size_t size() const;
    std::size_t bucketCount() const;
    std::size_t maxChainLength() const;
    double loadFactor() const;
    std::size_t estimatedMemoryBytes() const;

private:
    using Entry = std::pair<std::string, int>;

    std::vector<std::list<Entry>> buckets_;
    std::size_t size_;
    bool forceCollisions_;

    std::size_t indexFor(const std::string& key) const;
};
