#include "BSTMap.h"
#include "HashTable.h"
#include "Benchmark.h"

#include <iostream>

static void runBasicCorrectnessDemo() {
    std::cout << "=== BASIC MAP OPERATION DEMO ===\n";

    HashTable hashMap(11);
    BSTMap treeMap;

    hashMap.insert("apple", 10);
    hashMap.insert("banana", 20);
    hashMap.insert("cherry", 30);

    treeMap.insert("apple", 10);
    treeMap.insert("banana", 20);
    treeMap.insert("cherry", 30);

    std::cout << "Hash table: apple = ";
    auto hashValue = hashMap.get("apple");
    if (hashValue) std::cout << *hashValue << '\n';

    std::cout << "BST map: apple = ";
    auto treeValue = treeMap.get("apple");
    if (treeValue) std::cout << *treeValue << '\n';

    std::cout << "Both contain banana? "
              << (hashMap.contains("banana") && treeMap.contains("banana") ? "yes" : "no")
              << '\n';

    hashMap.erase("banana");
    treeMap.erase("banana");

    std::cout << "After deleting banana, both contain it? "
              << (hashMap.contains("banana") || treeMap.contains("banana") ? "yes" : "no")
              << '\n';

    std::cout << "BST in-order keys: ";
    for (const auto& item : treeMap.inOrder()) {
        std::cout << item.first << ' ';
    }
    std::cout << "\nBST height: " << treeMap.height() << '\n';

    std::cout << "Estimated hash-table memory: "
              << hashMap.estimatedMemoryBytes() << " bytes\n";
    std::cout << "Estimated BST memory: "
              << treeMap.estimatedMemoryBytes() << " bytes\n\n";
}

int main() {
    runBasicCorrectnessDemo();
    runWorstCaseDemonstrations();
    runBenchmarks();

    std::cout << "\nProgram finished. Review benchmark_results.csv for your measurements.\n";
    return 0;
}
