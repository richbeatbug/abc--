/**CFile****************************************************************

  FileName    [giaMemory.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [GIA Memory management.]

  Synopsis    [Modern C++ memory allocation wrappers for GIA.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__aig__gia__giaMemory_h
#define ABC__aig__gia__giaMemory_h

#include "gia.h"
#include "misc/util/abc_raii.h"
#include "misc/util/abc_smart_ptr.h"

#ifdef __cplusplus

namespace abc {
namespace gia {

//============================================================================
// Memory allocation wrappers for GIA objects
//============================================================================

/**
 * @brief Allocates GIA object array with automatic cleanup.
 *
 * Usage:
 *   auto objs = GiaObjArray::create(pMan, 1000);
 *   objs[0] = ...;
 */
class GiaObjArray {
public:
    static std::unique_ptr<GiaObjArray> create(Gia_Man_t* pMan, int capacity) {
        Gia_Obj_t* raw = static_cast<Gia_Obj_t*>(
            ABC_CALLOC(Gia_Obj_t, capacity));
        if (!raw) return nullptr;
        return std::unique_ptr<GiaObjArray>(
            new GiaObjArray(pMan, raw, capacity));
    }

    ~GiaObjArray() {
        if (ptr_) ABC_FREE(ptr_);
    }

    GiaObjArray(const GiaObjArray&) = delete;
    GiaObjArray& operator=(const GiaObjArray&) = delete;

    Gia_Obj_t* get() { return ptr_; }
    const Gia_Obj_t* get() const { return ptr_; }
    int size() const { return capacity_; }
    bool empty() const { return capacity_ == 0; }

    Gia_Obj_t& operator[](int i) { return ptr_[i]; }
    const Gia_Obj_t& operator[](int i) const { return ptr_[i]; }

    void clear() {
        memset(ptr_, 0, sizeof(Gia_Obj_t) * capacity_);
    }

private:
    GiaObjArray(Gia_Man_t* pMan, Gia_Obj_t* ptr, int capacity)
        : pMan_(pMan), ptr_(ptr), capacity_(capacity) {}

    Gia_Man_t* pMan_;
    Gia_Obj_t* ptr_;
    int capacity_;
};

//============================================================================
// Unique pointer type for GIA manager
//============================================================================
using GiaManUniquePtr = std::unique_ptr<GiaMan, GiaManDeleter>;

struct GiaManDeleter {
    void operator()(GiaMan* p) { delete p; }
    void operator()(Gia_Man_t* p) { Gia_ManStop(p); }
};

//============================================================================
// Factory functions for modern C++ allocation
//============================================================================

/**
 * @brief Creates a GIA manager with unique pointer.
 *
 * Usage:
 *   auto pGia = createGiaMan(1000);
 *   // Automatically cleaned up when pGia goes out of scope
 */
inline GiaManUniquePtr createGiaMan(int nObjsMax = 0) {
    return GiaManUniquePtr(Gia_ManStart(nObjsMax), GiaManDeleter{});
}

/**
 * @brief Duplicates a GIA manager.
 */
inline GiaManUniquePtr duplicateGiaMan(const Gia_Man_t* p) {
    return GiaManUniquePtr(Gia_ManDup(p), GiaManDeleter{});
}

/**
 * @brief Creates a GIA object with unique pointer.
 *
 * Note: The object is allocated within the manager's memory,
 * so the unique pointer is just for reference counting.
 */
class GiaObjUniquePtr {
public:
    GiaObjUniquePtr() : pMan_(nullptr), id_(-1) {}

    GiaObjUniquePtr(Gia_Man_t* pMan, int id)
        : pMan_(pMan), id_(id) {}

    Gia_Obj_t* get() const {
        return pMan_ ? Gia_ManObj(pMan_, id_) : nullptr;
    }

    int id() const { return id_; }

    explicit operator bool() const {
        return pMan_ && id_ >= 0 && id_ < Gia_ManObjNum(pMan_);
    }

    // Accessors
    bool isAnd() const { return get() && Gia_ObjIsAnd(get()); }
    bool isPi() const { return get() && Gia_ObjIsPi(get()); }
    bool isPo() const { return get() && Gia_ObjIsPo(get()); }

private:
    Gia_Man_t* pMan_;
    int id_;
};

//============================================================================
// Deleter functor for ABC-style memory (for use with std::unique_ptr)
//============================================================================

/**
 * @brief Deleter for GIA objects allocated with ABC_ALLOC/ABC_CALLOC.
 *
 * Usage:
 *   auto ptr = std::unique_ptr<Gia_Obj_t, ABCAllocDeleter>(ABC_ALLOC(Gia_Obj_t, 100));
 */
struct ABCAllocDeleter {
    template <typename T>
    void operator()(T* ptr) const {
        ABC_FREE(ptr);
    }
};

/**
 * @brief Deleter for Vec_Ptr_t and similar structures.
 */
struct VecPtrDeleter {
    void operator()(Vec_Ptr_t* ptr) const {
        if (ptr) Vec_PtrFree(ptr);
    }
};

/**
 * @brief Deleter for Vec_Int_t.
 */
struct VecIntDeleter {
    void operator()(Vec_Int_t* ptr) const {
        if (ptr) Vec_IntFree(ptr);
    }
};

/**
 * @brief Deleter for Vec_Wec_t.
 */
struct VecWecDeleter {
    void operator()(Vec_Wec_t* ptr) const {
        if (ptr) Vec_WecFree(ptr);
    }
};

//============================================================================
// Typedef aliases for smart pointers to ABC containers
//============================================================================

using VecPtrUnique = std::unique_ptr<Vec_Ptr_t, VecPtrDeleter>;
using VecIntUnique = std::unique_ptr<Vec_Int_t, VecIntDeleter>;
using VecWecUnique = std::unique_ptr<Vec_Wec_t, VecWecDeleter>;

//============================================================================
// Factory functions for ABC containers with smart pointers
//============================================================================

/**
 * @brief Creates a Vec_Ptr_t with automatic cleanup.
 */
inline VecPtrUnique makeVecPtr(int capacity = 0) {
    return VecPtrUnique(Vec_PtrAlloc(capacity), VecPtrDeleter{});
}

/**
 * @brief Creates a Vec_Int_t with automatic cleanup.
 */
inline VecIntUnique makeVecInt(int capacity = 0) {
    return VecIntUnique(Vec_IntAlloc(capacity), VecIntDeleter{});
}

/**
 * @brief Creates a Vec_Wec_t with automatic cleanup.
 */
inline VecWecUnique makeVecWec(int nLevels) {
    return VecWecUnique(Vec_WecAlloc(nLevels), VecWecDeleter{});
}

//============================================================================
// Allocation guard for temporary buffers
//============================================================================

/**
 * @brief Stack-allocated buffer that automatically frees.
 *
 * Usage:
 *   void process() {
 *       TempBuffer<char> buffer(1024);
 *       // use buffer.data()
 *   } // automatically freed
 */
template <typename T>
class TempBuffer {
public:
    explicit TempBuffer(size_t size)
        : data_(static_cast<T*>(malloc(sizeof(T) * size))), size_(size) {
        if (data_) memset(data_, 0, sizeof(T) * size);
    }

    ~TempBuffer() {
        if (data_) free(data_);
    }

    TempBuffer(const TempBuffer&) = delete;
    TempBuffer& operator=(const TempBuffer&) = delete;

    T* data() { return data_; }
    const T* data() const { return data_; }
    size_t size() const { return size_; }
    bool valid() const { return data_ != nullptr; }

    explicit operator bool() const { return data_ != nullptr; }

    T& operator[](size_t i) { return data_[i]; }
    const T& operator[](size_t i) const { return data_[i]; }

private:
    T* data_;
    size_t size_;
};

//============================================================================
// Hash table wrapper with automatic cleanup
//============================================================================

/**
 * @brief Wrapper for ABC's hash table with automatic cleanup.
 */
class GiaHashTable {
public:
    GiaHashTable() : table_(nullptr), size_(0) {}

    ~GiaHashTable() {
        if (table_) {
            for (int i = 0; i < size_; ++i) {
                if (table_[i]) ABC_FREE(table_[i]);
            }
            ABC_FREE(table_);
        }
    }

    void init(int size) {
        size_ = size;
        table_ = static_cast<int**>(ABC_CALLOC(char, sizeof(int*) * size_));
    }

    int* find(int key) const {
        int bucket = abs(key) % size_;
        for (int* p = table_[bucket]; p; p = reinterpret_cast<int*>(p[1])) {
            if (p[0] == key) return p;
        }
        return nullptr;
    }

    void insert(int key, int value) {
        int bucket = abs(key) % size_;
        int* entry = static_cast<int*>(ABC_ALLOC(char, sizeof(int) * 2));
        entry[0] = key;
        entry[1] = value;
        entry[2] = reinterpret_cast<int>(table_[bucket]);
        table_[bucket] = entry;
    }

    void clear() {
        for (int i = 0; i < size_; ++i) {
            int* next;
            for (int* p = table_[i]; p; p = next) {
                next = reinterpret_cast<int*>(p[2]);
                ABC_FREE(p);
            }
            table_[i] = nullptr;
        }
    }

private:
    int** table_;
    int size_;
};

//============================================================================
// Conditional compilation flag
//============================================================================

// Define ABC_USE_CPP_MEMORY to enable modern C++ memory management
// #define ABC_USE_CPP_MEMORY 1

} // namespace gia
} // namespace abc

#endif // __cplusplus

#endif // ABC__aig__gia__giaMemory_h
