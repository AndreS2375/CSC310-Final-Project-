#include "HashTable.h"

#include <algorithm>

HashTable::HashTable(std::size_t bucketCount, bool forceCollisions)
    : buckets_(bucketCount == 0 ? 1 : bucketCount),
      size_(0),
      forceCollisions_(forceCollisions) {}

std::size_t HashTable::indexFor(const std::string& key) const {
    if (forceCollisions_) {
        return 0; // Every key goes into the same bucket for stress testing.
    }
    return std::hash<std::string>{}(key) % buckets_.size();
}

void HashTable::insert(const std::string& key, int value) {
    auto& bucket = buckets_[indexFor(key)];

    for (auto& entry : bucket) {
        if (entry.first == key) {
            entry.second = value; // Map semantics: update an existing key.
            return;
        }
    }

    bucket.emplace_back(key, value);
    ++size_;
}

bool HashTable::contains(const std::string& key) const {
    return get(key).has_value();
}

std::optional<int> HashTable::get(const std::string& key) const {
    const auto& bucket = buckets_[indexFor(key)];

    for (const auto& entry : bucket) {
        if (entry.first == key) {
            return entry.second;
        }
    }
    return std::nullopt;
}

bool HashTable::erase(const std::string& key) {
    auto& bucket = buckets_[indexFor(key)];

    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (it->first == key) {
            bucket.erase(it);
            --size_;
            return true;
        }
    }
    return false;
}

std::size_t HashTable::size() const {
    return size_;
}

std::size_t HashTable::bucketCount() const {
    return buckets_.size();
}

std::size_t HashTable::maxChainLength() const {
    std::size_t longest = 0;
    for (const auto& bucket : buckets_) {
        longest = std::max(longest, bucket.size());
    }
    return longest;
}

double HashTable::loadFactor() const {
    return static_cast<double>(size_) / static_cast<double>(buckets_.size());
}

std::size_t HashTable::estimatedMemoryBytes() const {
    // Approximation: bucket-vector storage plus entry/list-node and key capacity.
    std::size_t total = buckets_.capacity() * sizeof(std::list<Entry>);
    for (const auto& bucket : buckets_) {
        for (const auto& entry : bucket) {
            total += sizeof(Entry) + sizeof(void*) * 2;
            total += entry.first.capacity() + 1;
        }
    }
    return total;
}
