/**CFile****************************************************************

  FileName    [abc_smart_ptr.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [Smart pointer utilities.]

  Synopsis    [Smart pointer adapters for ABC data structures.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__misc__util__abc_smart_ptr_h
#define ABC__misc__util__abc_smart_ptr_h

#include <memory>
#include <vector>
#include <functional>

//============================================================================
// Smart Pointer Adapters for ABC
//============================================================================
//
// ABC uses manual memory management via ABC_ALLOC/ABC_FREE macros.
// These adapters provide RAII semantics while maintaining compatibility
// with existing code.
//
// Usage:
//   auto giaMan = abc::makeGiaMan<Gia_Man_t>(1000);
//   // Automatically freed when giaMan goes out of scope
//
// Or with custom deleters:
//   auto ptr = abc::util::makeABCUnique<Gia_Obj_t>(100);
//
//============================================================================

namespace abc {
namespace util {

//============================================================================
// Deleter for ABC-style ABC_FREE
//============================================================================
struct ABCFreeDeleter {
    template <typename T>
    void operator()(T* ptr) const {
        if (ptr) {
            free((char*)ptr);
        }
    }
};

//============================================================================
// Factory function for ABC-style allocation
//============================================================================
template <typename T>
std::unique_ptr<T, ABCFreeDeleter> makeABCUnique(size_t count = 1) {
    return std::unique_ptr<T, ABCFreeDeleter>(
        static_cast<T*>(malloc(sizeof(T) * count)));
}

//============================================================================
// Factory function for ABC-style zero-initialized allocation
//============================================================================
template <typename T>
std::unique_ptr<T[], ABCFreeDeleter> makeABCUniqueArray(size_t count) {
    return std::unique_ptr<T[], ABCFreeDeleter>(
        static_cast<T*>(calloc(count, sizeof(T))));
}

//============================================================================
// Make shared pointer for ABC-style allocation
//============================================================================
template <typename T>
std::shared_ptr<T> makeABCShared(size_t count = 1) {
    return std::shared_ptr<T>(
        static_cast<T*>(malloc(sizeof(T) * count)),
        ABCFreeDeleter{});
}

//============================================================================
// Scope guard for RAII cleanup
//============================================================================
template <typename T, typename Deleter = std::function<void(T*)>>
class ScopeGuard {
public:
    ScopeGuard(T* ptr, Deleter deleter) : ptr_(ptr), deleter_(deleter) {}
    ~ScopeGuard() { if (ptr_ && deleter_) deleter_(ptr_); }

    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;

    T* get() const { return ptr_; }
    T* release() { auto p = ptr_; ptr_ = nullptr; return p; }

private:
    T* ptr_;
    Deleter deleter_;
};

//============================================================================
// Make scope guard with custom cleanup
//============================================================================
template <typename T, typename Deleter>
ScopeGuard<T, Deleter> makeScopeGuard(T* ptr, Deleter deleter) {
    return ScopeGuard<T, Deleter>(ptr, deleter);
}

//============================================================================
// Unique pointer with size tracking (for arrays)
//============================================================================
template <typename T>
class ABCUniqueArray {
public:
    ABCUniqueArray() : ptr_(nullptr), size_(0) {}
    ABCUniqueArray(size_t count) : ptr_(static_cast<T*>(malloc(sizeof(T) * count)), count) {}

    ~ABCUniqueArray() { reset(); }

    ABCUniqueArray(const ABCUniqueArray&) = delete;
    ABCUniqueArray& operator=(const ABCUniqueArray&) = delete;

    ABCUniqueArray(ABCUniqueArray&& other) noexcept
        : ptr_(other.ptr_), size_(other.size_) {
        other.ptr_ = nullptr;
        other.size_ = 0;
    }

    ABCUniqueArray& operator=(ABCUniqueArray&& other) noexcept {
        if (this != &other) {
            reset();
            ptr_ = other.ptr_;
            size_ = other.size_;
            other.ptr_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    T* get() const { return ptr_; }
    size_t size() const { return size_; }
    explicit operator bool() const { return ptr_ != nullptr; }

    void reset() {
        if (ptr_) {
            free(ptr_);
            ptr_ = nullptr;
            size_ = 0;
        }
    }

    void reset(size_t count) {
        reset();
        ptr_ = static_cast<T*>(malloc(sizeof(T) * count));
        size_ = count;
    }

    T& operator[](size_t i) { return ptr_[i]; }
    const T& operator[](size_t i) const { return ptr_[i]; }

    T* release() {
        auto p = ptr_;
        ptr_ = nullptr;
        size_ = 0;
        return p;
    }

private:
    T* ptr_;
    size_t size_;
};

} // namespace util
} // namespace abc

//============================================================================
// Convenience macros for smart pointer usage
//============================================================================

// Create a unique_ptr with ABC_free semantics
#define ABC_MAKE_UNIQUE(type, count) \
    abc::util::makeABCUnique<type>(count)

// Create a shared_ptr with ABC_free semantics
#define ABC_MAKE_SHARED(type, count) \
    abc::util::makeABCShared<type>(count)

// Create an array with ABC_free semantics
#define ABC_MAKE_UNIQUE_ARRAY(type, count) \
    abc::util::makeABCUniqueArray<type>(count)

// Create a scope guard
#define ABC_SCOPE_GUARD(ptr, deleter) \
    abc::util::makeScopeGuard(ptr, deleter)

#endif // ABC__misc__util__abc_smart_ptr_h
