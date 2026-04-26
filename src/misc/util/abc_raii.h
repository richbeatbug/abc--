/**CFile****************************************************************

  FileName    [abc_raii.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [RAII utility wrappers.]

  Synopsis    [RAII wrappers for ABC memory management.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__misc__util__abc_raii_h
#define ABC__misc__util__abc_raii_h

#include <memory>
#include <cstdlib>
#include <cstring>
#include <type_traits>

// Forward declarations
struct ABCFreeDeleter;
template <typename T> using ABCUniquePtr = std::unique_ptr<T, ABCFreeDeleter>;

namespace abc {
namespace util {

//============================================================================
// ABC Memory Macros (for reference)
//============================================================================
// #define ABC_ALLOC(type, size)       ((type *) malloc(sizeof(type) * (size)))
// #define ABC_CALLOC(type, size)      ((type *) calloc(size, sizeof(type)))
// #define ABC_FREE(ptr)               (free((char *) (ptr)))

//============================================================================
// RAII wrapper for malloc/free
//============================================================================
template <typename T>
class MallocGuard {
public:
    explicit MallocGuard(size_t size = 0) : ptr_(static_cast<T*>(malloc(size))) {}

    ~MallocGuard() {
        if (ptr_) free(ptr_);
    }

    // Prevent copying
    MallocGuard(const MallocGuard&) = delete;
    MallocGuard& operator=(const MallocGuard&) = delete;

    // Allow moving
    MallocGuard(MallocGuard&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    MallocGuard& operator=(MallocGuard&& other) noexcept {
        if (this != &other) {
            free(ptr_);
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    T* get() const { return ptr_; }
    T* release() { auto p = ptr_; ptr_ = nullptr; return p; }
    explicit operator bool() const { return ptr_ != nullptr; }
    bool empty() const { return ptr_ == nullptr; }

    T& operator[](size_t i) { return ptr_[i]; }
    const T& operator[](size_t i) const { return ptr_[i]; }

    void reset(size_t newSize = 0) {
        free(ptr_);
        ptr_ = static_cast<T*>(malloc(newSize));
    }

    void reset(T* newPtr) {
        free(ptr_);
        ptr_ = newPtr;
    }

private:
    T* ptr_;
};

//============================================================================
// RAII wrapper for calloc
//============================================================================
template <typename T>
class CallocGuard {
public:
    CallocGuard(size_t count, size_t elemSize) : ptr_(static_cast<T*>(calloc(count, elemSize))) {}

    ~CallocGuard() {
        if (ptr_) free(ptr_);
    }

    CallocGuard(const CallocGuard&) = delete;
    CallocGuard& operator=(const CallocGuard&) = delete;

    T* get() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }

    void reset(size_t count, size_t elemSize) {
        free(ptr_);
        ptr_ = static_cast<T*>(calloc(count, elemSize));
    }

private:
    T* ptr_;
};

//============================================================================
// RAII wrapper for realloc
//============================================================================
template <typename T>
class ReallocGuard {
public:
    ReallocGuard(size_t size) : ptr_(static_cast<T*>(malloc(size))) {}

    ~ReallocGuard() {
        if (ptr_) free(ptr_);
    }

    ReallocGuard(const ReallocGuard&) = delete;
    ReallocGuard& operator=(const ReallocGuard&) = delete;

    T* get() const { return ptr_; }
    T* release() { auto p = ptr_; ptr_ = nullptr; return p; }
    explicit operator bool() const { return ptr_ != nullptr; }

    bool resize(size_t newSize) {
        T* newPtr = static_cast<T*>(realloc(ptr_, newSize));
        if (!newPtr) return false;
        ptr_ = newPtr;
        return true;
    }

private:
    T* ptr_;
};

//============================================================================
// Custom deleter for ABC-style memory
//============================================================================
struct ABCFreeDeleter {
    template <typename T>
    void operator()(T* ptr) const {
        if (ptr) free((char*)ptr);
    }
};

//============================================================================
// Make unique pointer for ABC memory
//============================================================================
template <typename T>
ABCUniquePtr<T> makeABCUnique(size_t count = 1) {
    return ABCUniquePtr<T>(static_cast<T*>(malloc(sizeof(T) * count)));
}

//============================================================================
// Make unique pointer with zero initialization
//============================================================================
template <typename T>
std::unique_ptr<T[]> makeABCUniqueZero(size_t count) {
    return std::unique_ptr<T[]>(static_cast<T*>(calloc(count, sizeof(T))));
}

} // namespace util
} // namespace abc

//============================================================================
// Compatibility layer for existing code
//============================================================================
#ifdef __cplusplus

// RAII-based allocation that can be used alongside existing ABC_ALLOC
#define ABC_ALLOC_RAII(type, size) \
    std::unique_ptr<type>(static_cast<type*>(malloc(sizeof(type) * (size))))

#define ABC_CALLOC_RAII(type, size) \
    std::unique_ptr<type>(static_cast<type*>(calloc(size, sizeof(type))))

// Use this in RAII-enabled code instead of ABC_FREE
#define ABC_FREE_RAII(ptr) \
    do { if (ptr) { free((char*)(ptr)); (ptr) = nullptr; } } while(0)

#endif // __cplusplus

#endif // ABC__misc__util__abc_raii_h
