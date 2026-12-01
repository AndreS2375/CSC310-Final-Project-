#include "Benchmark.h"

#include "BSTMap.h"
#include "HashTable.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;

struct TimingResult {
    double hashInsertMs = 0;
    double bstInsertMs = 0;
    double hashSearchMs = 0;
    double bstSearchMs = 0;
    double hashDeleteMs = 0;
    double bstDeleteMs = 0;
};

static std::string makeKey(int number) {
    std::string digits = std::to_string(number);
    return "key_" + std::string(8 - std::min<std::size_t>(8, digits.size()), '0') + digits;
}

static std::vector<std::pair<std::string, int>> makeData(int count, unsigned seed) {
    std::vector<std::pair<std::string, int>> data;
    data.reserve(count);

    for (int i = 0; i < count; ++i) {
        data.push_back({makeKey(i), i * 10});
    }

    std::mt19937 generator(seed);
    std::shuffle(data.begin(), data.end(), generator);
    return data;
}

template <typename Function>
static double timeMilliseconds(Function function) {
    const auto start = Clock::now();
    function();
    const auto stop = Clock::now();

    return std::chrono::duration<double, std::milli>(stop - start).count();
}

static TimingResult benchmarkOneSize(
    const std::vector<std::pair<std::string, int>>& data) {

    TimingResult result;
    const std::size_t n = data.size();
    const int repetitions = 3;

    for (int run = 0; run < repetitions; ++run) {
        HashTable hashMap(n * 2 + 1);
        BSTMap treeMap;

        result.hashInsertMs += timeMilliseconds([&]() {
            for (const auto& item : data) hashMap.insert(item.first, item.second);
        });

        result.bstInsertMs += timeMilliseconds([&]() {
            for (const auto& item : data) treeMap.insert(item.first, item.second);
        });

        // Search every inserted key.
        result.hashSearchMs += timeMilliseconds([&]() {
            for (const auto& item : data) {
                volatile bool found = hashMap.contains(item.first);
                (void)found;
            }
        });

        result.bstSearchMs += timeMilliseconds([&]() {
            for (const auto& item : data) {
                volatile bool found = treeMap.contains(item.first);
                (void)found;
            }
        });

        result.hashDeleteMs += timeMilliseconds([&]() {
            for (const auto& item : data) hashMap.erase(item.first);
        });

        result.bstDeleteMs += timeMilliseconds([&]() {
            for (const auto& item : data) treeMap.erase(item.first);
        });

        // Basic correctness checks after all removals.
        if (hashMap.size() != 0 || treeMap.size() != 0) {
            std::cerr << "ERROR: a map still contains entries after deletion.\n";
        }
    }

    result.hashInsertMs /= repetitions;
    result.bstInsertMs /= repetitions;
    result.hashSearchMs /= repetitions;
    result.bstSearchMs /= repetitions;
    result.hashDeleteMs /= repetitions;
    result.bstDeleteMs /= repetitions;
    return result;
}

void runBenchmarks() {
    const std::vector<int> sizes = {100, 1000, 10000, 100000};

    std::ofstream csv("benchmark_results.csv");
    if (!csv) {
        std::cerr << "Could not create benchmark_results.csv\n";
        return;
    }

    csv << "dataset_size,hash_insert_ms,bst_insert_ms,"
           "hash_search_ms,bst_search_ms,hash_delete_ms,bst_delete_ms\n";

    std::cout << "\n=== RANDOMIZED DATASET BENCHMARKS ===\n";
    std::cout << "Times are average milliseconds across 3 runs.\n\n";
    std::cout << std::left << std::setw(12) << "N"
              << std::setw(15) << "Hash insert"
              << std::setw(15) << "BST insert"
              << std::setw(15) << "Hash search"
              << std::setw(15) << "BST search"
              << std::setw(15) << "Hash delete"
              << std::setw(15) << "BST delete" << '\n';

    for (int n : sizes) {
        auto data = makeData(n, 2026u + static_cast<unsigned>(n));
        TimingResult t = benchmarkOneSize(data);

        std::cout << std::fixed << std::setprecision(3)
                  << std::left << std::setw(12) << n
                  << std::setw(15) << t.hashInsertMs
                  << std::setw(15) << t.bstInsertMs
                  << std::setw(15) << t.hashSearchMs
                  << std::setw(15) << t.bstSearchMs
                  << std::setw(15) << t.hashDeleteMs
                  << std::setw(15) << t.bstDeleteMs << '\n';

        csv << n << ','
            << t.hashInsertMs << ','
            << t.bstInsertMs << ','
            << t.hashSearchMs << ','
            << t.bstSearchMs << ','
            << t.hashDeleteMs << ','
            << t.bstDeleteMs << '\n';
    }

    csv.close();
    std::cout << "\nSaved results to benchmark_results.csv\n";
}

void runWorstCaseDemonstrations() {
    std::cout << "\n=== WORST-CASE DEMONSTRATIONS ===\n";

    // Deliberately force all keys into one hash bucket.
    const int collisionCount = 3000;
    HashTable collisionMap(1, true);

    const double collisionInsertMs = timeMilliseconds([&]() {
        for (int i = 0; i < collisionCount; ++i) {
            collisionMap.insert(makeKey(i), i);
        }
    });

    const std::string lastKey = makeKey(collisionCount - 1);
    const double collisionSearchMs = timeMilliseconds([&]() {
        volatile bool found = collisionMap.contains(lastKey);
        (void)found;
    });

    std::cout << "Forced-collision hash table:\n"
              << "  Entries: " << collisionMap.size() << '\n'
              << "  Buckets: " << collisionMap.bucketCount() << '\n'
              << "  Longest chain: " << collisionMap.maxChainLength() << '\n'
              << "  Insert time: " << collisionInsertMs << " ms\n"
              << "  Search-last-key time: " << collisionSearchMs << " ms\n";

    // Sorted insertion into a plain BST creates a one-sided tree.
    const int sortedCount = 5000;
    BSTMap skewedTree;

    const double sortedInsertMs = timeMilliseconds([&]() {
        for (int i = 0; i < sortedCount; ++i) {
            skewedTree.insert(makeKey(i), i);
        }
    });

    std::cout << "\nSorted-input BST:\n"
              << "  Entries: " << skewedTree.size() << '\n'
              << "  Tree height: " << skewedTree.height() << '\n'
              << "  Insert time: " << sortedInsertMs << " ms\n";

    std::cout << "\nThese are intentionally poor input conditions used to demonstrate "
                 "worst-case behavior.\n";
}
