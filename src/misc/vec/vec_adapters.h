/**CFile****************************************************************

  FileName    [vec_adapters.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [Vec STL adapters.]

  Synopsis    [STL-compatible adapters for ABC's Vec data structures.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__misc__vec__vec_adapters_h
#define ABC__misc__vec__vec_adapters_h

#include <vector>
#include <algorithm>
#include <iterator>
#include <stdexcept>
#include "vecPtr.h"
#include "vecInt.h"
#include "vecWec.h"
#include "misc/util/abc_smart_ptr.h"

#ifdef __cplusplus

namespace abc {
namespace vec {

//============================================================================
// STL-compatible wrapper for Vec_Ptr_t
//============================================================================

/**
 * @brief STL-compatible adapter for Vec_Ptr_t.
 *
 * Provides STL-like interface (begin/end, push_back, etc.) while maintaining
 * compatibility with ABC's Vec_Ptr_t data structure.
 *
 * Usage:
 *   VecPtrAdapter vec(Vec_PtrAlloc(16));
 *   vec.push_back(ptr);
 *   for (auto* p : vec) { ... }
 */
class VecPtrAdapter {
public:
    using value_type = void*;
    using size_type = int;
    using difference_type = int;
    using reference = void*&;
    using const_reference = void* const&;
    using pointer = void**;
    using const_pointer = void* const*;

    VecPtrAdapter() : vec_(nullptr), owns_(false) {}

    explicit VecPtrAdapter(Vec_Ptr_t* vec, bool owns = false)
        : vec_(vec), owns_(owns) {}

    ~VecPtrAdapter() {
        if (owns_ && vec_) Vec_PtrFree(vec_);
    }

    // Copy constructor
    VecPtrAdapter(const VecPtrAdapter& other) = delete;
    VecPtrAdapter& operator=(const VecPtrAdapter&) = delete;

    // Move constructor
    VecPtrAdapter(VecPtrAdapter&& other) noexcept
        : vec_(other.vec_), owns_(other.owns_) {
        other.vec_ = nullptr;
        other.owns_ = false;
    }

    // Move assignment
    VecPtrAdapter& operator=(VecPtrAdapter&& other) noexcept {
        if (this != &other) {
            if (owns_ && vec_) Vec_PtrFree(vec_);
            vec_ = other.vec_;
            owns_ = other.owns_;
            other.vec_ = nullptr;
            other.owns_ = false;
        }
        return *this;
    }

    // STL-compatible iteration
    class iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = void*;
        using difference_type = int;
        using pointer = void**;
        using reference = void*&;

        iterator(void** ptr, int index) : ptr_(ptr), index_(index) {}

        reference operator*() { return ptr_[index_]; }
        const_reference operator*() const { return ptr_[index_]; }

        iterator& operator++() { ++index_; return *this; }
        iterator operator++(int) { iterator tmp = *this; ++index_; return tmp; }

        iterator& operator--() { --index_; return *this; }
        iterator operator--(int) { iterator tmp = *this; --index_; return tmp; }

        iterator& operator+=(difference_type n) { index_ += n; return *this; }
        iterator& operator-=(difference_type n) { index_ -= n; return *this; }

        iterator operator+(difference_type n) const { return iterator(ptr_, index_ + n); }
        iterator operator-(difference_type n) const { return iterator(ptr_, index_ - n); }

        difference_type operator-(const iterator& other) const { return index_ - other.index_; }

        bool operator==(const iterator& other) const { return index_ == other.index_; }
        bool operator!=(const iterator& other) const { return index_ != other.index_; }
        bool operator<(const iterator& other) const { return index_ < other.index_; }
        bool operator>(const iterator& other) const { return index_ > other.index_; }
        bool operator<=(const iterator& other) const { return index_ <= other.index_; }
        bool operator>=(const iterator& other) const { return index_ >= other.index_; }

        reference operator[](difference_type n) { return ptr_[index_ + n]; }
        const_reference operator[](difference_type n) const { return ptr_[index_ + n]; }

    private:
        void** ptr_;
        int index_;
    };

    class const_iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = void*;
        using difference_type = int;
        using pointer = void* const*;
        using reference = void* const&;

        const_iterator(void* const* ptr, int index) : ptr_(ptr), index_(index) {}

        reference operator*() const { return ptr_[index_]; }

        const_iterator& operator++() { ++index_; return *this; }
        const_iterator operator++(int) { const_iterator tmp = *this; ++index_; return tmp; }

        const_iterator& operator--() { --index_; return *this; }
        const_iterator operator--(int) { const_iterator tmp = *this; --index_; return tmp; }

        const_iterator& operator+=(difference_type n) { index_ += n; return *this; }
        const_iterator& operator-=(difference_type n) { index_ -= n; return *this; }

        const_iterator operator+(difference_type n) const { return const_iterator(ptr_, index_ + n); }
        const_iterator operator-(difference_type n) const { return const_iterator(ptr_, index_ - n); }

        difference_type operator-(const const_iterator& other) const { return index_ - other.index_; }

        bool operator==(const const_iterator& other) const { return index_ == other.index_; }
        bool operator!=(const const_iterator& other) const { return index_ != other.index_; }
        bool operator<(const const_iterator& other) const { return index_ < other.index_; }
        bool operator>(const const_iterator& other) const { return index_ > other.index_; }
        bool operator<=(const const_iterator& other) const { return index_ <= other.index_; }
        bool operator>=(const const_iterator& other) const { return index_ >= other.index_; }

    private:
        void* const* ptr_;
        int index_;
    };

    // Direct accessor to underlying Vec_Ptr_t
    Vec_Ptr_t* get() { return vec_; }
    const Vec_Ptr_t* get() const { return vec_; }

    // Release ownership (caller takes responsibility)
    Vec_Ptr_t* release() {
        owns_ = false;
        return vec_;
    }

    // Capacity
    int size() const { return vec_ ? Vec_PtrSize(vec_) : 0; }
    int capacity() const { return vec_ ? vec_->nCap : 0; }
    bool empty() const { return size() == 0; }

    void resize(int newSize) {
        if (!vec_) return;
        Vec_PtrGrow(vec_, newSize);
        vec_->nSize = newSize;
    }

    void clear() {
        if (vec_) Vec_PtrClear(vec_);
    }

    void reserve(int capacity) {
        if (!vec_) return;
        Vec_PtrGrow(vec_, capacity);
    }

    // Element access
    void*& operator[](int i) {
        return vec_->pArray[i];
    }

    const void* const& operator[](int i) const {
        return vec_->pArray[i];
    }

    void*& at(int i) {
        if (i < 0 || i >= size()) {
            throw std::out_of_range("VecPtrAdapter index out of range");
        }
        return vec_->pArray[i];
    }

    const void* const& at(int i) const {
        if (i < 0 || i >= size()) {
            throw std::out_of_range("VecPtrAdapter index out of range");
        }
        return vec_->pArray[i];
    }

    void* front() { return vec_->pArray[0]; }
    const void* front() const { return vec_->pArray[0]; }
    void* back() { return vec_->pArray[vec_->nSize - 1]; }
    const void* back() const { return vec_->pArray[vec_->nSize - 1]; }

    // Modification
    void push_back(void* elem) {
        Vec_PtrPush(vec_, elem);
    }

    void pop_back() {
        if (vec_ && vec_->nSize > 0) {
            --vec_->nSize;
        }
    }

    // Take ownership of external Vec_Ptr_t
    void reset(Vec_Ptr_t* newVec = nullptr, bool owns = false) {
        if (owns_ && vec_) Vec_PtrFree(vec_);
        vec_ = newVec;
        owns_ = owns;
    }

    // STL iteration
    iterator begin() { return iterator(vec_ ? vec_->pArray : nullptr, 0); }
    iterator end() { return iterator(vec_ ? vec_->pArray : nullptr, size()); }

    const_iterator begin() const { return const_iterator(vec_ ? vec_->pArray : nullptr, 0); }
    const_iterator end() const { return const_iterator(vec_ ? vec_->pArray : nullptr, size()); }

    const_iterator cbegin() const { return begin(); }
    const_iterator cend() const { return end(); }

private:
    Vec_Ptr_t* vec_;
    bool owns_;
};

//============================================================================
// STL-compatible wrapper for Vec_Int_t
//============================================================================

/**
 * @brief STL-compatible adapter for Vec_Int_t.
 *
 * Provides STL-like interface for integer vectors.
 */
class VecIntAdapter {
public:
    using value_type = int;
    using size_type = int;
    using difference_type = int;
    using reference = int&;
    using const_reference = int;
    using pointer = int*;
    using const_pointer = const int*;

    VecIntAdapter() : vec_(nullptr), owns_(false) {}

    explicit VecIntAdapter(Vec_Int_t* vec, bool owns = false)
        : vec_(vec), owns_(owns) {}

    ~VecIntAdapter() {
        if (owns_ && vec_) Vec_IntFree(vec_);
    }

    VecIntAdapter(const VecIntAdapter&) = delete;
    VecIntAdapter& operator=(const VecIntAdapter&) = delete;

    VecIntAdapter(VecIntAdapter&& other) noexcept
        : vec_(other.vec_), owns_(other.owns_) {
        other.vec_ = nullptr;
        other.owns_ = false;
    }

    VecIntAdapter& operator=(VecIntAdapter&& other) noexcept {
        if (this != &other) {
            if (owns_ && vec_) Vec_IntFree(vec_);
            vec_ = other.vec_;
            owns_ = other.owns_;
            other.vec_ = nullptr;
            other.owns_ = false;
        }
        return *this;
    }

    // Direct accessor
    Vec_Int_t* get() { return vec_; }
    const Vec_Int_t* get() const { return vec_; }

    Vec_Int_t* release() {
        owns_ = false;
        return vec_;
    }

    // Capacity
    int size() const { return vec_ ? Vec_IntSize(vec_) : 0; }
    int capacity() const { return vec_ ? vec_->nCap : 0; }
    bool empty() const { return size() == 0; }

    void clear() { if (vec_) Vec_IntClear(vec_); }
    void resize(int newSize) { if (vec_) Vec_IntGrow(vec_, newSize); }
    void reserve(int capacity) { if (vec_) Vec_IntGrow(vec_, capacity); }

    // Element access
    int& operator[](int i) { return vec_->pArray[i]; }
    int operator[](int i) const { return vec_->pArray[i]; }

    int& at(int i) {
        if (i < 0 || i >= size()) {
            throw std::out_of_range("VecIntAdapter index out of range");
        }
        return vec_->pArray[i];
    }

    int at(int i) const {
        if (i < 0 || i >= size()) {
            throw std::out_of_range("VecIntAdapter index out of range");
        }
        return vec_->pArray[i];
    }

    int front() const { return vec_->pArray[0]; }
    int back() const { return vec_->pArray[vec_->nSize - 1]; }

    // Modification
    void push_back(int elem) { Vec_IntPush(vec_, elem); }
    void pop_back() { if (vec_ && vec_->nSize > 0) --vec_->nSize; }

    void reset(Vec_Int_t* newVec = nullptr, bool owns = false) {
        if (owns_ && vec_) Vec_IntFree(vec_);
        vec_ = newVec;
        owns_ = owns;
    }

    // Find element - linear search
    int find(int elem) const {
        if (!vec_) return -1;
        for (int i = 0; i < vec_->nSize; ++i) {
            if (vec_->pArray[i] == elem) return i;
        }
        return -1;
    }

    bool contains(int elem) const {
        return find(elem) >= 0;
    }

    // Iteration support
    int* begin() { return vec_ ? vec_->pArray : nullptr; }
    int* end() { return vec_ ? vec_->pArray + size() : nullptr; }
    const int* begin() const { return vec_ ? vec_->pArray : nullptr; }
    const int* end() const { return vec_ ? vec_->pArray + size() : nullptr; }
    const int* cbegin() const { return begin(); }
    const int* cend() const { return end(); }

    // STL algorithms
    void sort() { if (vec_) std::sort(begin(), end()); }
    void reverse() { if (vec_) std::reverse(begin(), end()); }

    // Unique pointer wrapper
    using UniquePtr = std::unique_ptr<Vec_Int_t, VecIntDeleter>;

    static UniquePtr make(int capacity = 0) {
        return UniquePtr(Vec_IntAlloc(capacity), VecIntDeleter{});
    }

private:
    struct VecIntDeleter {
        void operator()(Vec_Int_t* p) const { if (p) Vec_IntFree(p); }
    };

    Vec_Int_t* vec_;
    bool owns_;
};

//============================================================================
// Factory functions for creating Vec adapters
//============================================================================

/**
 * @brief Creates a VecPtrAdapter from a new Vec_Ptr_t.
 *
 * The adapter takes ownership of the allocated vector.
 */
inline VecPtrAdapter makeVecPtrAdapter(int capacity = 0) {
    return VecPtrAdapter(Vec_PtrAlloc(capacity), true);
}

/**
 * @brief Creates a VecIntAdapter from a new Vec_Int_t.
 */
inline VecIntAdapter makeVecIntAdapter(int capacity = 0) {
    return VecIntAdapter(Vec_IntAlloc(capacity), true);
}

//============================================================================
// Vec_Wec adapter (Vec of Vec)
//============================================================================

/**
 * @brief Adapter for Vec_Wec_t (vector of vectors).
 *
 * Usage:
 *   VecWecAdapter wec(Vec_WecAlloc(10));
 *   wec.addLevel(5);  // adds level with initial capacity
 *   wec.push(3, value);
 *   auto& level = wec[3];
 */
class VecWecAdapter {
public:
    VecWecAdapter() : wec_(nullptr), owns_(false) {}

    explicit VecWecAdapter(Vec_Wec_t* wec, bool owns = false)
        : wec_(wec), owns_(owns) {}

    ~VecWecAdapter() {
        if (owns_ && wec_) Vec_WecFree(wec_);
    }

    VecWecAdapter(const VecWecAdapter&) = delete;
    VecWecAdapter& operator=(const VecWecAdapter&) = delete;

    VecWecAdapter(VecWecAdapter&& other) noexcept
        : wec_(other.wec_), owns_(other.owns_) {
        other.wec_ = nullptr;
        other.owns_ = false;
    }

    VecWecAdapter& operator=(VecWecAdapter&& other) noexcept {
        if (this != &other) {
            if (owns_ && wec_) Vec_WecFree(wec_);
            wec_ = other.wec_;
            owns_ = other.owns_;
            other.wec_ = nullptr;
            other.owns_ = false;
        }
        return *this;
    }

    Vec_Wec_t* get() { return wec_; }
    const Vec_Wec_t* get() const { return wec_; }

    int levelCount() const { return wec_ ? Vec_WecMemory(wec_) : 0; }

    Vec_Int_t* level(int i) { return wec_ ? Vec_WecEntry(wec_, i) : nullptr; }
    const Vec_Int_t* level(int i) const { return wec_ ? Vec_WecEntry(wec_, i) : nullptr; }

    int sizeAtLevel(int i) const {
        auto* lv = level(i);
        return lv ? Vec_IntSize(const_cast<Vec_Int_t*>(lv)) : 0;
    }

    void clearLevel(int i) {
        auto* lv = level(i);
        if (lv) Vec_IntClear(lv);
    }

    void pushToLevel(int i, int value) {
        auto* lv = level(i);
        if (lv) Vec_IntPush(lv, value);
    }

    void reset(Vec_Wec_t* newWec = nullptr, bool owns = false) {
        if (owns_ && wec_) Vec_WecFree(wec_);
        wec_ = newWec;
        owns_ = owns;
    }

private:
    struct VecWecDeleter {
        void operator()(Vec_Wec_t* p) const { if (p) Vec_WecFree(p); }
    };

public:
    // Unique pointer wrapper
    using UniquePtr = std::unique_ptr<Vec_Wec_t, VecWecDeleter>;

    static UniquePtr make(int nLevels = 0) {
        return UniquePtr(Vec_WecAlloc(nLevels), VecWecDeleter{});
    }

    Vec_Wec_t* wec_;
    bool owns_;
};

} // namespace vec
} // namespace abc

#endif // __cplusplus

#endif // ABC__misc__vec__vec_adapters_h