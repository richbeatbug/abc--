/**
 * @file example_gia_basic.cpp
 * @brief Basic example demonstrating GIA modern C++ usage.
 *
 * This example shows how to use the modern C++ wrappers for GIA
 * (Generalized Inverter Graph) data structures with RAII semantics.
 */

#include <iostream>
#include <cassert>
#include "aig/gia/giaMan.h"
#include "aig/gia/giaStlAdapters.h"
#include "aig/gia/giaMemory.h"

using namespace abc;
using namespace abc::gia;

int main() {
    std::cout << "=== GIA Basic Example ===" << std::endl;

    // Create a GIA manager with RAII semantics
    std::cout << "Creating GIA manager..." << std::endl;
    auto pGia = GiaMan::create(1000);
    if (!pGia) {
        std::cerr << "Failed to create GIA manager" << std::endl;
        return 1;
    }

    std::cout << "GIA manager created with max objects: " << 1000 << std::endl;
    std::cout << "Initial object count: " << pGia->objNum() << std::endl;

    // Access the raw pointer for C API operations
    Gia_Man_t* raw = pGia->get();

    // Create some objects using the C API (for demonstration)
    // In practice, you'd use the GIA API functions
    int nAnd0 = Gia_ManAppendAnd(raw, 0, 0);  // const0 AND const0
    int nAnd1 = Gia_ManAppendAnd(raw, 1, 2);    // pi[0] AND pi[1]

    std::cout << "After adding ANDs: " << pGia->objNum() << " objects" << std::endl;
    std::cout << "AND count: " << pGia->andNum() << std::endl;

    // Use range-based iteration
    std::cout << "\nIterating over all objects:" << std::endl;
    for (auto* pObj : GiaObjRange(raw)) {
        // Just iterate - in real code you'd process each object
    }
    std::cout << "Total objects iterated: " << GiaObjRange(raw).size() << std::endl;

    // Create an object wrapper
    std::cout << "\nUsing GiaObj wrapper:" << std::endl;
    if (nAnd1 > 0) {
        GiaObj obj(raw, Gia_ManObj(raw, nAnd1));
        std::cout << "Object ID: " << obj.id() << std::endl;
        std::cout << "Is AND: " << obj.isAnd() << std::endl;
        std::cout << "Is PI: " << obj.isPi() << std::endl;
        std::cout << "Is PO: " << obj.isPo() << std::endl;
    }

    // Use STL-based FanoutMap
    std::cout << "\nUsing FanoutMap:" << std::endl;
    FanoutMap fanoutMap(raw);
    fanoutMap.addFanout(0, 1);
    fanoutMap.addFanout(0, 2);
    fanoutMap.addFanout(1, 3);

    std::cout << "Fanouts from 0: ";
    for (int obj : fanoutMap.getFanouts(0)) {
        std::cout << obj << " ";
    }
    std::cout << std::endl;

    std::cout << "Fanout count for 0: " << fanoutMap.fanoutCount(0) << std::endl;

    // Use TimingInfo
    std::cout << "\nUsing TimingInfo:" << std::endl;
    TimingInfo<float> arrival(pGia->objNum());
    arrival[0] = 0.0f;
    arrival[1] = 1.5f;
    arrival[2] = 2.3f;

    std::cout << "Arrival time for node 2: " << arrival[2] << std::endl;
    std::cout << "Timing info size: " << arrival.size() << std::endl;

    // Use GiaHashMap
    std::cout << "\nUsing GiaHashMap:" << std::endl;
    GiaHashMap<int, int> hashMap;
    hashMap.insert(1, 100);
    hashMap.insert(2, 200);

    int* val = hashMap.find(1);
    if (val) {
        std::cout << "Found value for key 1: " << *val << std::endl;
    }

    // Use BitVector
    std::cout << "\nUsing BitVector:" << std::endl;
    BitVector bits(100);
    bits.set(5);
    bits.set(10);
    bits.set(15);

    std::cout << "Bit 5 set: " << bits.test(5) << std::endl;
    std::cout << "Bit 6 set: " << bits.test(6) << std::endl;
    std::cout << "Set bit count: " << bits.count() << std::endl;

    // Test memory management with unique_ptr
    std::cout << "\nUsing smart pointer memory management:" << std::endl;
    auto giaUnique = createGiaMan(500);
    std::cout << "Created GIA with unique_ptr: " << giaUnique->objNum() << " objects" << std::endl;

    // Test TempBuffer
    std::cout << "\nUsing TempBuffer:" << std::endl;
    TempBuffer<int> buffer(1024);
    if (buffer.valid()) {
        buffer[0] = 42;
        buffer[100] = 100;
        std::cout << "Buffer[0] = " << buffer[0] << std::endl;
        std::cout << "Buffer size = " << buffer.size() << std::endl;
    }

    std::cout << "\n=== Example completed successfully ===" << std::endl;
    return 0;
}