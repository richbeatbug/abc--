/**
 * @file example_vec_adapters.cpp
 * @brief Example demonstrating Vec adapter modern C++ usage.
 *
 * This example shows how to use STL-compatible adapters for
 * ABC's Vec data structures with automatic memory management.
 */

#include <iostream>
#include <algorithm>
#include "misc/vec/vec_adapters.h"

using namespace abc;
using namespace abc::vec;

int main() {
    std::cout << "=== Vec Adapters Example ===" << std::endl;

    // Example 1: VecPtrAdapter
    std::cout << "\n--- VecPtrAdapter ---" << std::endl;
    std::cout << "Creating VecPtrAdapter with owned Vec_Ptr_t..." << std::endl;

    auto adapter = makeVecPtrAdapter(16);
    std::cout << "Initial size: " << adapter.size() << std::endl;
    std::cout << "Initial capacity: " << adapter.capacity() << std::endl;

    // Add some pointers
    int a = 1, b = 2, c = 3;
    adapter.push_back(&a);
    adapter.push_back(&b);
    adapter.push_back(&c);

    std::cout << "After adding 3 elements:" << std::endl;
    std::cout << "  Size: " << adapter.size() << std::endl;
    std::cout << "  Front: " << *static_cast<int*>(adapter.front()) << std::endl;
    std::cout << "  Back: " << *static_cast<int*>(adapter.back()) << std::endl;

    // STL-style iteration
    std::cout << "Iteration: ";
    for (auto* p : adapter) {
        std::cout << *static_cast<int*>(p) << " ";
    }
    std::cout << std::endl;

    // Using at() with bounds checking
    std::cout << "adapter.at(1) = " << *static_cast<int*>(adapter.at(1)) << std::endl;

    // Using STL algorithms
    std::cout << "\n--- Using STL algorithms ---" << std::endl;

    // Create a regular std::vector of pointers for sorting
    std::vector<void*> ptrs;
    for (auto* p : adapter) ptrs.push_back(p);
    std::sort(ptrs.begin(), ptrs.end(), [](void* a, void* b) {
        return *static_cast<int*>(a) < *static_cast<int*>(b);
    });

    std::cout << "Sorted pointers: ";
    for (auto p : ptrs) {
        std::cout << *static_cast<int*>(p) << " ";
    }
    std::cout << std::endl;

    // Example 2: VecIntAdapter
    std::cout << "\n--- VecIntAdapter ---" << std::endl;
    std::cout << "Creating VecIntAdapter..." << std::endl;

    auto intAdapter = makeVecIntAdapter(8);
    std::cout << "Initial size: " << intAdapter.size() << std::endl;

    // Add integers
    intAdapter.push_back(5);
    intAdapter.push_back(2);
    intAdapter.push_back(8);
    intAdapter.push_back(1);

    std::cout << "After adding 4 integers: " << intAdapter.size() << std::endl;

    // Direct access
    std::cout << "intAdapter[0] = " << intAdapter[0] << std::endl;
    std::cout << "intAdapter.at(2) = " << intAdapter.at(2) << std::endl;

    // Using STL iteration
    std::cout << "STL iteration: ";
    std::copy(intAdapter.begin(), intAdapter.end(),
               std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    // Sorting
    intAdapter.sort();
    std::cout << "After sort: ";
    std::copy(intAdapter.begin(), intAdapter.end(),
               std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    // Finding
    int idx = intAdapter.find(8);
    std::cout << "Find 8 at index: " << idx << std::endl;
    std::cout << "Contains 5: " << intAdapter.contains(5) << std::endl;
    std::cout << "Contains 99: " << intAdapter.contains(99) << std::endl;

    // Example 3: VecWecAdapter (Vec of Vec)
    std::cout << "\n--- VecWecAdapter ---" << std::endl;
    std::cout << "Creating VecWecAdapter..." << std::endl;

    auto wecAdapter = VecWecAdapter::make(4);  // 4 levels
    std::cout << "Level count: " << wecAdapter.levelCount() << std::endl;

    // Push values to different levels
    wecAdapter.pushToLevel(0, 100);
    wecAdapter.pushToLevel(0, 101);
    wecAdapter.pushToLevel(1, 200);
    wecAdapter.pushToLevel(1, 201);
    wecAdapter.pushToLevel(1, 202);
    wecAdapter.pushToLevel(2, 300);
    wecAdapter.pushToLevel(3, 400);

    std::cout << "After adding values:" << std::endl;
    for (int i = 0; i < 4; ++i) {
        std::cout << "  Level " << i << " size: " << wecAdapter.sizeAtLevel(i) << std::endl;
    }

    // Access level directly
    auto* level0 = wecAdapter.level(0);
    if (level0) {
        std::cout << "Level 0 values: ";
        for (int i = 0; i < Vec_IntSize(level0); ++i) {
            std::cout << Vec_IntEntry(level0, i) << " ";
        }
        std::cout << std::endl;
    }

    // Example 4: Range-based access with const_iterator
    std::cout << "\n--- Range-based access ---" << std::endl;

    auto intAdapter2 = makeVecIntAdapter(4);
    intAdapter2.push_back(10);
    intAdapter2.push_back(20);
    intAdapter2.push_back(30);

    std::cout << "Using const iteration: ";
    for (auto it = intAdapter2.cbegin(); it != intAdapter2.cend(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    // Example 5: Clear and reset
    std::cout << "\n--- Clear and reset ---" << std::endl;
    std::cout << "Before clear: size = " << intAdapter2.size() << std::endl;
    intAdapter2.clear();
    std::cout << "After clear: size = " << intAdapter2.size() << std::endl;

    // Reset with new data
    intAdapter2.push_back(99);
    intAdapter2.push_back(88);
    std::cout << "After adding 2 elements: size = " << intAdapter2.size() << std::endl;

    // Example 6: Reverse
    std::cout << "\n--- Reverse ---" << std::endl;
    std::cout << "Before reverse: ";
    std::copy(intAdapter2.begin(), intAdapter2.end(),
               std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    intAdapter2.reverse();

    std::cout << "After reverse: ";
    std::copy(intAdapter2.begin(), intAdapter2.end(),
               std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    std::cout << "\n=== Example completed successfully ===" << std::endl;
    return 0;
}