/**CFile****************************************************************

  FileName    [giaMan.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [GIA C++ wrapper.]

  Synopsis    [C++ wrapper for GIA manager with RAII semantics.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__aig__gia__giaMan_h
#define ABC__aig__gia__giaMan_h

#include "gia.h"
#include "misc/util/abc_raii.h"
#include "misc/util/abc_smart_ptr.h"

#ifdef __cplusplus

namespace abc {
namespace gia {

//============================================================================
// Forward declarations
//============================================================================
class GiaMan;

//============================================================================
// GiaMan - C++ wrapper for Gia_Man_t with RAII semantics
//============================================================================

/**
 * @brief C++ wrapper for Gia_Man_t with automatic memory management.
 *
 * This class provides RAII semantics for the GIA manager. When a GiaMan
 * object goes out of scope, Gia_ManStop() is automatically called.
 *
 * Usage:
 *   {
 *     auto pGia = GiaMan::create(1000);
 *     // Use pGia...
 *   } // Automatically cleaned up
 *
 * For backward compatibility, you can get the raw pointer with get().
 */
class GiaMan {
public:
    //--------------------------------------------------------------------------
    // Factory methods
    //--------------------------------------------------------------------------

    /**
     * @brief Creates a new GIA manager.
     * @param nObjsMax Maximum number of objects to allocate.
     * @return Unique pointer to GiaMan wrapper.
     */
    static std::unique_ptr<GiaMan> create(int nObjsMax = 0) {
        Gia_Man_t* raw = Gia_ManStart(nObjsMax);
        if (!raw) return nullptr;
        return std::unique_ptr<GiaMan>(new GiaMan(raw));
    }

    /**
     * @brief Creates a GIA manager from an AIGER file.
     * @param pFileName Input file name.
     * @param fGiaSimple Simple mode flag.
     * @param fSkipStrash Skip strashing flag.
     * @param fCheck Check flag.
     * @return Unique pointer to GiaMan wrapper or nullptr on failure.
     */
    static std::unique_ptr<GiaMan> createFromAiger(
        const char* pFileName,
        int fGiaSimple = 0,
        int fSkipStrash = 0,
        int fCheck = 1
    ) {
        Gia_Man_t* raw = Gia_AigerRead(pFileName, fGiaSimple, fSkipStrash, fCheck);
        if (!raw) return nullptr;
        return std::unique_ptr<GiaMan>(new GiaMan(raw));
    }

    //--------------------------------------------------------------------------
    // Destructor - automatically calls Gia_ManStop()
    //--------------------------------------------------------------------------
    ~GiaMan() {
        if (raw_) {
            Gia_ManStop(raw_);
            raw_ = nullptr;
        }
    }

    //--------------------------------------------------------------------------
    // No copying - transfer ownership only
    //--------------------------------------------------------------------------
    GiaMan(const GiaMan&) = delete;
    GiaMan& operator=(const GiaMan&) = delete;

    //--------------------------------------------------------------------------
    // Move semantics
    //--------------------------------------------------------------------------
    GiaMan(GiaMan&& other) noexcept : raw_(other.raw_) {
        other.raw_ = nullptr;
    }

    GiaMan& operator=(GiaMan&& other) noexcept {
        if (this != &other) {
            if (raw_) Gia_ManStop(raw_);
            raw_ = other.raw_;
            other.raw_ = nullptr;
        }
        return *this;
    }

    //--------------------------------------------------------------------------
    // Accessors
    //--------------------------------------------------------------------------
    Gia_Man_t* get() { return raw_; }
    const Gia_Man_t* get() const { return raw_; }

    Gia_Man_t& operator*() { return *raw_; }
    const Gia_Man_t& operator*() const { return *raw_; }

    Gia_Man_t* operator->() { return raw_; }
    const Gia_Man_t* operator->() const { return raw_; }

    //--------------------------------------------------------------------------
    // Convenience accessors (bounds-checked in debug)
    //--------------------------------------------------------------------------
    Gia_Obj_t* obj(int id) {
        assert(id >= 0 && id < Gia_ManObjNum(raw_));
        return Gia_ManObj(raw_, id);
    }

    const Gia_Obj_t* obj(int id) const {
        assert(id >= 0 && id < Gia_ManObjNum(raw_));
        return Gia_ManObj(raw_, id);
    }

    int objNum() const { return Gia_ManObjNum(raw_); }
    int piNum() const { return Gia_ManPiNum(raw_); }
    int poNum() const { return Gia_ManPoNum(raw_); }
    int andNum() const { return Gia_ManAndNum(raw_); }
    int regNum() const { return Gia_ManRegNum(raw_); }
    int levelNum() const { return Gia_ManLevelNum(raw_); }

    //--------------------------------------------------------------------------
    // Check if valid
    //--------------------------------------------------------------------------
    explicit operator bool() const { return raw_ != nullptr; }
    bool empty() const { return raw_ == nullptr; }

    //--------------------------------------------------------------------------
    // Release ownership (caller takes responsibility for cleanup)
    //--------------------------------------------------------------------------
    Gia_Man_t* release() {
        Gia_Man_t* tmp = raw_;
        raw_ = nullptr;
        return tmp;
    }

private:
    // Private constructor - use factory method
    explicit GiaMan(Gia_Man_t* raw) : raw_(raw) {}

    Gia_Man_t* raw_;
};

//============================================================================
// GiaObj - C++ wrapper for Gia_Obj_t
//============================================================================

/**
 * @brief C++ wrapper for Gia_Obj_t with optional GIA manager reference.
 *
 * Provides type-safe accessors for GIA objects.
 */
class GiaObj {
public:
    GiaObj() : pMan_(nullptr), pObj_(nullptr) {}
    GiaObj(Gia_Man_t* pMan, Gia_Obj_t* pObj) : pMan_(pMan), pObj_(pObj) {}

    // Factory method
    static GiaObj create(Gia_Man_t* pMan, int id) {
        return GiaObj(pMan, Gia_ManObj(pMan, id));
    }

    // Accessors
    Gia_Obj_t* get() { return pObj_; }
    const Gia_Obj_t* get() const { return pObj_; }

    int id() const { return pObj_ ? Gia_ObjId(pMan_, pObj_) : -1; }

    bool isAnd() const { return pObj_ && Gia_ObjIsAnd(pObj_); }
    bool isPi() const { return pObj_ && Gia_ObjIsPi(pObj_); }
    bool isPo() const { return pObj_ && Gia_ObjIsPo(pObj_); }
    bool isCi() const { return pObj_ && Gia_ObjIsCi(pObj_); }
    bool isCo() const { return pObj_ && Gia_ObjIsCo(pObj_); }
    bool isConst0() const { return pObj_ && Gia_ObjIsConst0(pObj_); }
    bool isConst1() const { return pObj_ && Gia_ObjIsConst1(pObj_); }

    Gia_Obj_t* fanin0() const {
        return pObj_ ? Gia_ObjFanin0(pObj_) : nullptr;
    }

    Gia_Obj_t* fanin1() const {
        return pObj_ ? Gia_ObjFanin1(pObj_) : nullptr;
    }

    bool isCompl0() const {
        return pObj_ && Gia_ObjFaninC0(pObj_);
    }

    bool isCompl1() const {
        return pObj_ && Gia_ObjFaninC1(pObj_);
    }

    explicit operator bool() const { return pObj_ != nullptr; }

private:
    Gia_Man_t* pMan_;
    Gia_Obj_t* pObj_;
};

//============================================================================
// C++ iteration utilities
//============================================================================

/**
 * @brief Range-based iteration over GIA objects.
 *
 * Usage:
 *   for (auto* pObj : GiaObjRange(pGia)) {
 *       // process pObj
 *   }
 */
class GiaObjRange {
public:
    explicit GiaObjRange(Gia_Man_t* pMan) : pMan_(pMan) {
        nObjs_ = pMan ? Gia_ManObjNum(pMan) : 0;
    }

    class iterator {
    public:
        iterator(Gia_Man_t* pMan, int id) : pMan_(pMan), id_(id) {}

        Gia_Obj_t* operator*() const {
            return Gia_ManObj(pMan_, id_);
        }

        iterator& operator++() {
            ++id_;
            return *this;
        }

        bool operator!=(const iterator& other) const {
            return id_ != other.id_;
        }

        bool operator==(const iterator& other) const {
            return id_ == other.id_;
        }

    private:
        Gia_Man_t* pMan_;
        int id_;
    };

    iterator begin() const {
        return iterator(pMan_, 0);
    }

    iterator end() const {
        return iterator(pMan_, nObjs_);
    }

    size_t size() const { return nObjs_; }
    bool empty() const { return nObjs_ == 0; }

private:
    Gia_Man_t* pMan_;
    int nObjs_;
};

/**
 * @brief Range-based iteration over AND objects only.
 */
class GiaAndRange {
public:
    explicit GiaAndRange(Gia_Man_t* pMan) : pMan_(pMan) {}

    class iterator {
    public:
        iterator(Gia_Man_t* pMan, int id) : pMan_(pMan), id_(id) {
            // Find first AND
            while (id_ < Gia_ManObjNum(pMan_) && !Gia_ObjIsAnd(Gia_ManObj(pMan_, id_))) {
                ++id_;
            }
        }

        Gia_Obj_t* operator*() const {
            return Gia_ManObj(pMan_, id_);
        }

        iterator& operator++() {
            // Find next AND
            while (++id_ < Gia_ManObjNum(pMan_)) {
                if (Gia_ObjIsAnd(Gia_ManObj(pMan_, id_))) break;
            }
            return *this;
        }

        bool operator!=(const iterator& other) const {
            return id_ != other.id_;
        }

    private:
        Gia_Man_t* pMan_;
        int id_;
    };

    iterator begin() const {
        return iterator(pMan_, 0);
    }

    iterator end() const {
        return iterator(pMan_, pMan_ ? Gia_ManObjNum(pMan_) : 0);
    }
};

/**
 * @brief Range-based iteration over PIs.
 */
class GiaPiRange {
public:
    explicit GiaPiRange(Gia_Man_t* pMan) : pMan_(pMan) {}

    class iterator {
    public:
        iterator(Gia_Man_t* pMan, int id) : pMan_(pMan), id_(id) {}

        Gia_Obj_t* operator*() const {
            return Gia_ManPi(pMan_, id_);
        }

        iterator& operator++() {
            ++id_;
            return *this;
        }

        bool operator!=(const iterator& other) const {
            return id_ != other.id_;
        }

    private:
        Gia_Man_t* pMan_;
        int id_;
    };

    int size() const {
        return pMan_ ? Gia_ManPiNum(pMan_) : 0;
    }

    iterator begin() const {
        return iterator(pMan_, 0);
    }

    iterator end() const {
        return iterator(pMan_, size());
    }

private:
    Gia_Man_t* pMan_;
};

/**
 * @brief Range-based iteration over POs.
 */
class GiaPoRange {
public:
    explicit GiaPoRange(Gia_Man_t* pMan) : pMan_(pMan) {}

    class iterator {
    public:
        iterator(Gia_Man_t* pMan, int id) : pMan_(pMan), id_(id) {}

        Gia_Obj_t* operator*() const {
            return Gia_ManPo(pMan_, id_);
        }

        iterator& operator++() {
            ++id_;
            return *this;
        }

        bool operator!=(const iterator& other) const {
            return id_ != other.id_;
        }

    private:
        Gia_Man_t* pMan_;
        int id_;
    };

    int size() const {
        return pMan_ ? Gia_ManPoNum(pMan_) : 0;
    }

    iterator begin() const {
        return iterator(pMan_, 0);
    }

    iterator end() const {
        return iterator(pMan_, size());
    }

private:
    Gia_Man_t* pMan_;
};

//============================================================================
// STL-compatible container adapters
//============================================================================

/**
 * @brief Vector-backed object array (modern alternative to raw arrays).
 *
 * This provides a STL-compatible container backed by ABC's object array.
 * For new code, prefer using this over raw pointers.
 */
template <typename T>
class GiaVector {
public:
    using value_type = T;
    using size_type = int;
    using difference_type = int;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;

    GiaVector() : pMan_(nullptr), base_(0), size_(0) {}
    GiaVector(Gia_Man_t* pMan, int base, int size)
        : pMan_(pMan), base_(base), size_(size) {}

    T* data() { return base_ ? nullptr : nullptr; } // Placeholder
    const T* data() const { return nullptr; }
    size_type size() const { return size_; }
    bool empty() const { return size_ == 0; }

    T& operator[](size_type i) { return reinterpret_cast<T*>(pMan_->pObjs)[base_ + i]; }
    const T& operator[](size_type i) const { return reinterpret_cast<T*>(pMan_->pObjs)[base_ + i]; }

private:
    Gia_Man_t* pMan_;
    int base_;
    int size_;
};

//============================================================================
// Unique pointer type alias for GIA manager
//============================================================================
using GiaManUniquePtr = std::unique_ptr<GiaMan>;

//============================================================================
// Backward compatibility macros
//============================================================================

/**
 * @brief Use GiaMan::create() instead of Gia_ManStart() for RAII memory management.
 *
 * Example:
 *   auto pGiaMan = GiaMan::create(1000);
 *   if (!pGiaMan) return nullptr;
 *   Gia_Obj_t* pObj = pGiaMan->obj(0);
 *
 * Instead of:
 *   Gia_Man_t* p = Gia_ManStart(1000);
 *   if (!p) return nullptr;
 *   Gia_Obj_t* pObj = Gia_ManObj(p, 0);
 *   // Don't forget to call Gia_ManStop(p)
 */

} // namespace gia
} // namespace abc

#endif // __cplusplus

#endif // ABC__aig__gia__giaMan_h
