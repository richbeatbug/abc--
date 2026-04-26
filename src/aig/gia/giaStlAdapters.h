/**CFile****************************************************************

  FileName    [giaStlAdapters.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [GIA STL adapters.]

  Synopsis    [STL-compatible adapters for GIA data structures.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__aig__gia__giaStlAdapters_h
#define ABC__aig__gia__giaStlAdapters_h

#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <algorithm>
#include <iterator>
#include "gia.h"

#ifdef __cplusplus

namespace abc {
namespace gia {

//============================================================================
// STL-based fanout map (replaces manual linked lists)
//============================================================================

/**
 * @brief FanoutMap - STL-based fanout representation.
 *
 * This replaces the manual linked-list based fanout with an STL map/set.
 * It provides O(log n) fanout access instead of O(n).
 *
 * Usage:
 *   FanoutMap map(pGia);
 *   map.addFanout(0, 1);  // Add fanout from obj 0 to obj 1
 *   auto& fanouts = map.getFanouts(0);
 *   for (int obj : fanouts) { ... }
 */
class FanoutMap {
public:
    using ObjId = int;
    using FanoutSet = std::set<ObjId>;

    FanoutMap() : pMan_(nullptr) {}

    explicit FanoutMap(Gia_Man_t* pMan) : pMan_(pMan) {
        if (pMan) {
            int nObjs = Gia_ManObjNum(pMan);
            fanouts_.reserve(nObjs);
        }
    }

    void setManager(Gia_Man_t* pMan) {
        pMan_ = pMan;
        fanouts_.clear();
        if (pMan) {
            int nObjs = Gia_ManObjNum(pMan);
            fanouts_.reserve(nObjs);
        }
    }

    void addFanout(ObjId from, ObjId to) {
        fanouts_[from].insert(to);
    }

    void removeFanout(ObjId from, ObjId to) {
        auto it = fanouts_.find(from);
        if (it != fanouts_.end()) {
            it->second.erase(to);
            if (it->second.empty()) {
                fanouts_.erase(it);
            }
        }
    }

    void clearFanouts(ObjId obj) {
        fanouts_.erase(obj);
    }

    const FanoutSet& getFanouts(ObjId obj) const {
        static const FanoutSet empty;
        auto it = fanouts_.find(obj);
        return (it != fanouts_.end()) ? it->second : empty;
    }

    bool hasFanouts(ObjId obj) const {
        auto it = fanouts_.find(obj);
        return it != fanouts_.end() && !it->second.empty();
    }

    size_t fanoutCount(ObjId obj) const {
        auto it = fanouts_.find(obj);
        return (it != fanouts_.end()) ? it->second.size() : 0;
    }

    void clear() {
        fanouts_.clear();
    }

    size_t size() const { return fanouts_.size(); }
    bool empty() const { return fanouts_.empty(); }

    // Iteration support
    using const_iterator = std::unordered_map<ObjId, FanoutSet>::const_iterator;

    const_iterator begin() const { return fanouts_.begin(); }
    const_iterator end() const { return fanouts_.end(); }
    const_iterator find(ObjId obj) const { return fanouts_.find(obj); }

private:
    Gia_Man_t* pMan_;
    std::unordered_map<ObjId, FanoutSet> fanouts_;
};

//============================================================================
// Vector-backed timing information (replaces raw arrays)
//============================================================================

/**
 * @brief TimingInfo - Vector-backed timing information.
 *
 * This replaces raw arrays for timing data with a vector-based approach.
 * It provides automatic memory management and bounds checking.
 *
 * Usage:
 *   TimingInfo<float> arrival(pGia->nObjs);
 *   arrival.resize(n);
 *   arrival[i] = value;
 *   std::fill(arrival.begin(), arrival.end(), 0.0f);
 */
template <typename T>
class TimingInfo {
public:
    TimingInfo() : data_() {}

    explicit TimingInfo(size_t size) : data_(size) {}

    void resize(size_t n) {
        data_.resize(n);
    }

    size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    void fill(const T& value) {
        std::fill(data_.begin(), data_.end(), value);
    }

    T& at(size_t i) {
        return data_.at(i);
    }

    const T& at(size_t i) const {
        return data_.at(i);
    }

    T* data() { return data_.data(); }
    const T* data() const { return data_.data(); }

    // Range-based iteration for timing-critical loops
    T* begin() { return data_.data(); }
    T* end() { return data_.data() + data_.size(); }
    const T* begin() const { return data_.data(); }
    const T* end() const { return data_.data() + data_.size(); }

    T& operator[](size_t i) { return data_[i]; }
    const T& operator[](size_t i) const { return data_[i]; }

    void push_back(const T& value) {
        data_.push_back(value);
    }

    void clear() {
        data_.clear();
    }

    void swap(TimingInfo& other) {
        data_.swap(other.data_);
    }

private:
    std::vector<T> data_;
};

//============================================================================
// Levelized traversal with STL containers
//============================================================================

/**
 * @brief Levelized DFS traversal using STL vectors.
 *
 * This provides a levelized depth-first search that organizes nodes
 * by their level in the circuit.
 */
class LevelizedDfs {
public:
    LevelizedDfs() : pMan_(nullptr), levels_() {}

    explicit LevelizedDfs(Gia_Man_t* pMan) : pMan_(pMan), levels_() {
        if (pMan) {
            int nLevels = Gia_ManLevelNum(pMan);
            levels_.resize(nLevels + 1);
        }
    }

    void setManager(Gia_Man_t* pMan) {
        pMan_ = pMan;
        levels_.clear();
        if (pMan) {
            int nLevels = Gia_ManLevelNum(pMan);
            levels_.resize(nLevels + 1);
        }
    }

    const std::vector<int>& getLevel(int level) const {
        static const std::vector<int> empty;
        return (level >= 0 && level < (int)levels_.size()) ? levels_[level] : empty;
    }

    int levelCount() const { return levels_.size(); }

    void addNode(int level, int objId) {
        if (level >= 0 && level < (int)levels_.size()) {
            levels_[level].push_back(objId);
        }
    }

    void clear() {
        for (auto& level : levels_) {
            level.clear();
        }
    }

    // Get nodes at a specific level
    class LevelView {
    public:
        LevelView(const std::vector<int>& nodes) : nodes_(nodes), index_(0) {}

        int size() const { return nodes_.size(); }
        bool empty() const { return nodes_.empty(); }

        int operator*() const { return nodes_[index_]; }
        LevelView& operator++() { ++index_; return *this; }
        bool operator!=(const LevelView& other) const { return index_ != other.index_; }

    private:
        const std::vector<int>& nodes_;
        size_t index_;
    };

    LevelView levelBegin(int level) const {
        static const std::vector<int> empty;
        if (level >= 0 && level < (int)levels_.size()) {
            return LevelView(levels_[level]);
        }
        return LevelView(empty);
    }

    LevelView levelEnd(int level) const {
        static const std::vector<int> empty;
        if (level >= 0 && level < (int)levels_.size()) {
            return LevelView(empty);
        }
        return LevelView(empty);
    }

private:
    Gia_Man_t* pMan_;
    std::vector<std::vector<int>> levels_;
};

//============================================================================
// Hash map for structural hashing (STL alternative)
//============================================================================

/**
 * @brief Structural hash map using STL unordered_map.
 *
 * For new code that needs to maintain hash tables, this provides
 * an STL-compatible interface instead of manual linked lists.
 */
template <typename Key, typename Value>
class GiaHashMap {
public:
    GiaHashMap() : map_() {}

    void clear() {
        map_.clear();
    }

    size_t size() const { return map_.size(); }
    bool empty() const { return map_.empty(); }

    void insert(const Key& key, const Value& value) {
        map_[key] = value;
    }

    Value* find(const Key& key) {
        auto it = map_.find(key);
        return (it != map_.end()) ? &it->second : nullptr;
    }

    const Value* find(const Key& key) const {
        auto it = map_.find(key);
        return (it != map_.end()) ? &it->second : nullptr;
    }

    bool erase(const Key& key) {
        return map_.erase(key) > 0;
    }

    bool contains(const Key& key) const {
        return map_.find(key) != map_.end();
    }

    // Iteration support
    using iterator = typename std::unordered_map<Key, Value>::iterator;
    using const_iterator = typename std::unordered_map<Key, Value>::const_iterator;

    iterator begin() { return map_.begin(); }
    iterator end() { return map_.end(); }
    const_iterator begin() const { return map_.begin(); }
    const_iterator end() const { return map_.end(); }

private:
    std::unordered_map<Key, Value> map_;
};

//============================================================================
// Bit vector using STL vector<bool>
//============================================================================

/**
 * @brief Bit vector adapter using STL vector<bool>.
 *
 * Provides a convenient interface for bit manipulation without
 * manual bit operations.
 */
class BitVector {
public:
    BitVector() : bits_() {}

    explicit BitVector(size_t size) : bits_(size, false) {}

    void resize(size_t size) {
        bits_.resize(size, false);
    }

    size_t size() const { return bits_.size(); }
    bool empty() const { return bits_.empty(); }

    void set(size_t pos) {
        if (pos < bits_.size()) bits_[pos] = true;
    }

    void reset(size_t pos) {
        if (pos < bits_.size()) bits_[pos] = false;
    }

    bool test(size_t pos) const {
        return (pos < bits_.size()) && bits_[pos];
    }

    void clear() {
        std::fill(bits_.begin(), bits_.end(), false);
    }

    // Set all bits in a range
    void setRange(size_t start, size_t count) {
        for (size_t i = start; i < std::min(start + count, bits_.size()); ++i) {
            bits_[i] = true;
        }
    }

    // Count set bits
    size_t count() const {
        return std::count(bits_.begin(), bits_.end(), true);
    }

    // Find first set bit
    int findFirst() const {
        for (size_t i = 0; i < bits_.size(); ++i) {
            if (bits_[i]) return i;
        }
        return -1;
    }

    bool operator[](size_t pos) const { return test(pos); }
    std::vector<bool>::reference operator[](size_t pos) { return bits_[pos]; }

    bool* data() { return bits_.data(); }
    const bool* data() const { return bits_.data(); }

private:
    std::vector<bool> bits_;
};

} // namespace gia
} // namespace abc

#endif // __cplusplus

#endif // ABC__aig__gia__giaStlAdapters_h
