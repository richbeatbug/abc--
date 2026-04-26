#include "gtest/gtest.h"

#include "misc/vec/vec_adapters.h"
#include "misc/util/abc_smart_ptr.h"

using namespace abc;
using namespace abc::vec;

TEST(VecModernTest, VecPtrAdapterCreateAndUse) {
    auto adapter = makeVecPtrAdapter(16);
    EXPECT_EQ(adapter.size(), 0);
    EXPECT_EQ(adapter.capacity(), 16);
    EXPECT_TRUE(adapter.empty());
}

TEST(VecModernTest, VecPtrAdapterPushBack) {
    auto adapter = makeVecPtrAdapter();

    int a = 1, b = 2, c = 3;
    adapter.push_back(&a);
    adapter.push_back(&b);
    adapter.push_back(&c);

    EXPECT_EQ(adapter.size(), 3);
    EXPECT_FALSE(adapter.empty());
}

TEST(VecModernTest, VecPtrAdapterElementAccess) {
    auto adapter = makeVecPtrAdapter();

    int val = 42;
    adapter.push_back(&val);

    EXPECT_EQ(adapter.front(), &val);
    EXPECT_EQ(adapter.back(), &val);
    EXPECT_EQ(adapter.at(0), &val);
}

TEST(VecModernTest, VecPtrAdapterIndexOperator) {
    auto adapter = makeVecPtrAdapter();

    int vals[3] = {10, 20, 30};
    adapter.push_back(&vals[0]);
    adapter.push_back(&vals[1]);
    adapter.push_back(&vals[2]);

    EXPECT_EQ(adapter[0], &vals[0]);
    EXPECT_EQ(adapter[1], &vals[1]);
    EXPECT_EQ(adapter[2], &vals[2]);
}

TEST(VecModernTest, VecPtrAdapterIteration) {
    auto adapter = makeVecPtrAdapter();

    int vals[3] = {100, 200, 300};
    for (int i = 0; i < 3; i++) {
        adapter.push_back(&vals[i]);
    }

    int count = 0;
    int sum = 0;
    for (auto* p : adapter) {
        sum += *static_cast<int*>(p);
        count++;
    }
    EXPECT_EQ(count, 3);
    EXPECT_EQ(sum, 600);
}

TEST(VecModernTest, VecPtrAdapterPopBack) {
    auto adapter = makeVecPtrAdapter();

    int val = 99;
    adapter.push_back(&val);
    EXPECT_EQ(adapter.size(), 1);

    adapter.pop_back();
    EXPECT_EQ(adapter.size(), 0);
}

TEST(VecModernTest, VecPtrAdapterClear) {
    auto adapter = makeVecPtrAdapter();

    int val = 1;
    adapter.push_back(&val);
    adapter.push_back(&val);
    EXPECT_EQ(adapter.size(), 2);

    adapter.clear();
    EXPECT_EQ(adapter.size(), 0);
    EXPECT_TRUE(adapter.empty());
}

TEST(VecModernTest, VecIntAdapterCreateAndUse) {
    auto adapter = makeVecIntAdapter(8);
    EXPECT_EQ(adapter.size(), 0);
    EXPECT_EQ(adapter.capacity(), 8);
}

TEST(VecModernTest, VecIntAdapterPushBack) {
    auto adapter = makeVecIntAdapter();

    adapter.push_back(10);
    adapter.push_back(20);
    adapter.push_back(30);

    EXPECT_EQ(adapter.size(), 3);
    EXPECT_EQ(adapter[0], 10);
    EXPECT_EQ(adapter[1], 20);
    EXPECT_EQ(adapter[2], 30);
}

TEST(VecModernTest, VecIntAdapterElementAccess) {
    auto adapter = makeVecIntAdapter();
    adapter.push_back(5);

    EXPECT_EQ(adapter.front(), 5);
    EXPECT_EQ(adapter.back(), 5);
    EXPECT_EQ(adapter.at(0), 5);
}

TEST(VecModernTest, VecIntAdapterIteration) {
    auto adapter = makeVecIntAdapter();
    adapter.push_back(1);
    adapter.push_back(2);
    adapter.push_back(3);

    int sum = 0;
    for (int val : adapter) {
        sum += val;
    }
    EXPECT_EQ(sum, 6);
}

TEST(VecModernTest, VecIntAdapterFind) {
    auto adapter = makeVecIntAdapter();
    adapter.push_back(100);
    adapter.push_back(200);
    adapter.push_back(300);

    EXPECT_EQ(adapter.find(200), 1);
    EXPECT_EQ(adapter.find(999), -1);
}

TEST(VecModernTest, VecIntAdapterContains) {
    auto adapter = makeVecIntAdapter();
    adapter.push_back(7);
    adapter.push_back(8);
    adapter.push_back(9);

    EXPECT_TRUE(adapter.contains(8));
    EXPECT_FALSE(adapter.contains(99));
}

TEST(VecModernTest, VecIntAdapterSort) {
    auto adapter = makeVecIntAdapter();
    adapter.push_back(30);
    adapter.push_back(10);
    adapter.push_back(20);

    adapter.sort();

    EXPECT_EQ(adapter[0], 10);
    EXPECT_EQ(adapter[1], 20);
    EXPECT_EQ(adapter[2], 30);
}

TEST(VecModernTest, VecIntAdapterReverse) {
    auto adapter = makeVecIntAdapter();
    adapter.push_back(1);
    adapter.push_back(2);
    adapter.push_back(3);

    adapter.reverse();

    EXPECT_EQ(adapter[0], 3);
    EXPECT_EQ(adapter[1], 2);
    EXPECT_EQ(adapter[2], 1);
}

TEST(VecModernTest, VecIntAdapterClear) {
    auto adapter = makeVecIntAdapter();
    adapter.push_back(1);
    adapter.push_back(2);

    adapter.clear();
    EXPECT_EQ(adapter.size(), 0);
    EXPECT_TRUE(adapter.empty());
}

TEST(VecModernTest, VecWecAdapterCreate) {
    auto adapter = VecWecAdapter::make(4);
    EXPECT_EQ(adapter.levelCount(), 4);
}

TEST(VecModernTest, VecWecAdapterPushToLevel) {
    auto adapter = VecWecAdapter::make(3);

    adapter.pushToLevel(0, 100);
    adapter.pushToLevel(0, 101);
    adapter.pushToLevel(1, 200);
    adapter.pushToLevel(2, 300);

    EXPECT_EQ(adapter.sizeAtLevel(0), 2);
    EXPECT_EQ(adapter.sizeAtLevel(1), 1);
    EXPECT_EQ(adapter.sizeAtLevel(2), 1);
}

TEST(VecModernTest, VecWecAdapterClearLevel) {
    auto adapter = VecWecAdapter::make(2);

    adapter.pushToLevel(0, 100);
    adapter.pushToLevel(0, 101);
    EXPECT_EQ(adapter.sizeAtLevel(0), 2);

    adapter.clearLevel(0);
    EXPECT_EQ(adapter.sizeAtLevel(0), 0);
}

TEST(VecModernTest, VecWecAdapterLevelAccess) {
    auto adapter = VecWecAdapter::make(2);

    adapter.pushToLevel(0, 999);

    auto* level = adapter.level(0);
    ASSERT_NE(level, nullptr);
    EXPECT_EQ(Vec_IntSize(level), 1);
}

TEST(VecModernTest, VecPtrAdapterMoveSemantics) {
    auto adapter1 = makeVecPtrAdapter(16);
    int val = 42;
    adapter1.push_back(&val);

    auto adapter2 = std::move(adapter1);

    EXPECT_EQ(adapter2.size(), 1);
    EXPECT_TRUE(adapter1.empty());
}

TEST(VecModernTest, VecIntAdapterMoveSemantics) {
    auto adapter1 = makeVecIntAdapter();
    adapter1.push_back(1);
    adapter1.push_back(2);

    auto adapter2 = std::move(adapter1);

    EXPECT_EQ(adapter2.size(), 2);
    EXPECT_TRUE(adapter1.empty());
}

TEST(VecModernTest, VecIntAdapterBoundsCheck) {
    auto adapter = makeVecIntAdapter();
    adapter.push_back(1);

    // at() should throw on out-of-bounds
    EXPECT_THROW(adapter.at(99), std::out_of_range);
}

TEST(VecModernTest, VecPtrAdapterBoundsCheck) {
    auto adapter = makeVecPtrAdapter();
    adapter.push_back(nullptr);

    // at() should throw on out-of-bounds
    EXPECT_THROW(adapter.at(99), std::out_of_range);
}

TEST(VecModernTest, VecPtrAdapterConstIteration) {
    auto adapter = makeVecPtrAdapter();
    int vals[2] = {1, 2};
    adapter.push_back(&vals[0]);
    adapter.push_back(&vals[1]);

    auto it = adapter.cbegin();
    EXPECT_EQ(*static_cast<int*>(*it), 1);

    ++it;
    EXPECT_EQ(*static_cast<int*>(*it), 2);
}