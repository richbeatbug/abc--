#include "gtest/gtest.h"

#include "aig/gia/giaMan.h"
#include "aig/gia/giaStlAdapters.h"
#include "aig/gia/giaMemory.h"
#include "misc/util/abc_raii.h"
#include "misc/util/abc_smart_ptr.h"

using namespace abc;
using namespace abc::gia;

TEST(GiaModernTest, GiaManCreateAndDestroy) {
    auto pGia = GiaMan::create(100);
    EXPECT_TRUE(pGia != nullptr);
    EXPECT_EQ(pGia->objNum(), 0);
}

TEST(GiaModernTest, GiaManBasicOperations) {
    auto pGia = GiaMan::create(100);
    ASSERT_TRUE(pGia != nullptr);

    Gia_Man_t* raw = pGia->get();
    EXPECT_EQ(raw, pGia.operator->());

    // Add some CIs
    Gia_ManAppendCi(raw);
    Gia_ManAppendCi(raw);
    Gia_ManAppendCi(raw);

    EXPECT_EQ(pGia->objNum(), 3);
    EXPECT_EQ(pGia->piNum(), 3);
    EXPECT_EQ(pGia->andNum(), 0);
}

TEST(GiaModernTest, GiaObjRangeIteration) {
    auto pGia = GiaMan::create(100);
    ASSERT_TRUE(pGia != nullptr);

    Gia_Man_t* raw = pGia->get();
    Gia_ManAppendCi(raw);
    Gia_ManAppendCi(raw);

    int count = 0;
    for (auto* obj : GiaObjRange(raw)) {
        EXPECT_NE(obj, nullptr);
        count++;
    }
    EXPECT_EQ(count, pGia->objNum());
}

TEST(GiaModernTest, GiaObjWrapper) {
    auto pGia = GiaMan::create(100);
    ASSERT_TRUE(pGia != nullptr);

    Gia_Man_t* raw = pGia->get();
    int piId = Gia_ManAppendCi(raw);

    GiaObj obj(raw, Gia_ManObj(raw, piId));
    EXPECT_TRUE(obj.isPi());
    EXPECT_FALSE(obj.isAnd());
    EXPECT_EQ(obj.id(), piId);
}

TEST(GiaModernTest, FanoutMapOperations) {
    auto pGia = GiaMan::create(100);
    ASSERT_TRUE(pGia != nullptr);

    FanoutMap map(pGia.get());
    map.addFanout(0, 1);
    map.addFanout(0, 2);
    map.addFanout(1, 3);

    EXPECT_TRUE(map.hasFanouts(0));
    EXPECT_FALSE(map.hasFanouts(5));
    EXPECT_EQ(map.fanoutCount(0), 2);

    auto& fanouts = map.getFanouts(0);
    EXPECT_EQ(fanouts.size(), 2);
    EXPECT_TRUE(fanouts.contains(1));
    EXPECT_TRUE(fanouts.contains(2));

    map.removeFanout(0, 2);
    EXPECT_EQ(map.fanoutCount(0), 1);

    map.clearFanouts(0);
    EXPECT_FALSE(map.hasFanouts(0));
}

TEST(GiaModernTest, TimingInfoOperations) {
    TimingInfo<float> timing(10);
    EXPECT_EQ(timing.size(), 10);

    timing[0] = 1.5f;
    timing[5] = 3.7f;
    EXPECT_FLOAT_EQ(timing[0], 1.5f);
    EXPECT_FLOAT_EQ(timing[5], 3.7f);

    timing.fill(0.0f);
    EXPECT_FLOAT_EQ(timing[0], 0.0f);
    EXPECT_FLOAT_EQ(timing[5], 0.0f);

    timing.push_back(5.0f);
    EXPECT_EQ(timing.size(), 11);
}

TEST(GiaModernTest, GiaHashMapOperations) {
    GiaHashMap<int, std::string> map;
    EXPECT_TRUE(map.empty());

    map.insert(1, "one");
    map.insert(2, "two");
    map.insert(3, "three");

    EXPECT_EQ(map.size(), 3);
    EXPECT_TRUE(map.contains(1));
    EXPECT_FALSE(map.contains(99));

    auto* val = map.find(2);
    ASSERT_NE(val, nullptr);
    EXPECT_EQ(*val, "two");

    EXPECT_TRUE(map.erase(2));
    EXPECT_FALSE(map.contains(2));
    EXPECT_EQ(map.size(), 2);

    map.clear();
    EXPECT_TRUE(map.empty());
}

TEST(GiaModernTest, BitVectorOperations) {
    BitVector bits(100);

    bits.set(5);
    bits.set(10);
    bits.set(15);

    EXPECT_TRUE(bits.test(5));
    EXPECT_TRUE(bits.test(10));
    EXPECT_FALSE(bits.test(6));

    EXPECT_EQ(bits.count(), 3);
    EXPECT_EQ(bits.findFirst(), 5);

    bits.reset(10);
    EXPECT_FALSE(bits.test(10));
    EXPECT_EQ(bits.count(), 2);

    bits.clear();
    EXPECT_EQ(bits.count(), 0);
}

TEST(GiaModernTest, UniquePtrFactory) {
    auto pGia = createGiaMan(50);
    ASSERT_TRUE(pGia != nullptr);
    EXPECT_EQ(pGia->objNum(), 0);

    // Test duplicate
    auto pDup = duplicateGiaMan(pGia.get());
    EXPECT_NE(pDup, nullptr);
}

TEST(GiaModernTest, TempBufferRAII) {
    TempBuffer<int> buffer(100);
    ASSERT_TRUE(buffer.valid());

    buffer[0] = 42;
    buffer[50] = 99;

    EXPECT_EQ(buffer[0], 42);
    EXPECT_EQ(buffer[50], 99);
    EXPECT_EQ(buffer.size(), 100);

    // Move semantics
    TempBuffer<int> buffer2 = std::move(buffer);
    EXPECT_FALSE(buffer.valid());
    EXPECT_TRUE(buffer2.valid());
    EXPECT_EQ(buffer2[0], 42);
}

TEST(GiaModernTest, SmartPtrFactory) {
    auto ptr = abc::util::makeABCUnique<int>(10);
    ASSERT_TRUE(ptr != nullptr);

    auto arr = abc::util::makeABCUniqueArray<int>(5);
    ASSERT_TRUE(arr != nullptr);

    // Test ABCUniqueArray
    abc::util::ABCUniqueArray<double> dblArr(3);
    dblArr[0] = 1.5;
    dblArr[1] = 2.5;
    dblArr[2] = 3.5;
    EXPECT_EQ(dblArr[1], 2.5);
}

TEST(GiaModernTest, MallocGuardRAII) {
    using namespace abc::util;

    MallocGuard<int> guard(10);
    ASSERT_TRUE(guard.valid());
    EXPECT_EQ(guard.size(), 10);

    guard[0] = 100;
    guard[9] = 200;
    EXPECT_EQ(guard[0], 100);
    EXPECT_EQ(guard[9], 200);
}