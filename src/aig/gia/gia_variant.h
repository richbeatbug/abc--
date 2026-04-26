/**CFile****************************************************************

  FileName    [gia_variant.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [GIA variant types.]

  Synopsis    [std::variant types for type-safe GIA object handling.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__aig__gia__gia_variant_h
#define ABC__aig__gia__gia_variant_h

#include <variant>
#include <utility>
#include <type_traits>
#include "gia.h"
#include "misc/util/abc_raii.h"

#ifdef __cplusplus

namespace abc {
namespace gia {

//============================================================================
// GIA Object Types (for variant use)
//============================================================================

/**
 * @brief Enumeration of GIA object types for discriminated unions.
 */
enum class ObjType : int {
    NONE = 0,
    PI   = 1,    // Primary input
    PO   = 2,    // Primary output
    AND  = 3,    // AND gate
    MUX  = 4,    // Multiplexer
    XOR  = 5,    // XOR gate
    BUF  = 6,    // Buffer
    CONST= 7     // Constant
};

//============================================================================
// GIA Object wrapper with type tag
//============================================================================

/**
 * @brief Wrapper for GIA object with explicit type information.
 *
 * This provides a type-safe alternative to using raw Gia_Obj_t* with
 * external type tags or void* casts.
 */
class ObjWrapper {
public:
    ObjWrapper() : pObj_(nullptr), type_(ObjType::NONE) {}

    ObjWrapper(Gia_Obj_t* pObj, ObjType type)
        : pObj_(pObj), type_(type) {
        assert(pObj != nullptr || type == ObjType::NONE);
    }

    // Factory methods for each type
    static ObjWrapper makePi(Gia_Obj_t* pObj) {
        return ObjWrapper(pObj, ObjType::PI);
    }

    static ObjWrapper makePo(Gia_Obj_t* pObj) {
        return ObjWrapper(pObj, ObjType::PO);
    }

    static ObjWrapper makeAnd(Gia_Obj_t* pObj) {
        return ObjWrapper(pObj, ObjType::AND);
    }

    static ObjWrapper makeMux(Gia_Obj_t* pObj) {
        return ObjWrapper(pObj, ObjType::MUX);
    }

    static ObjWrapper makeXor(Gia_Obj_t* pObj) {
        return ObjWrapper(pObj, ObjType::XOR);
    }

    static ObjWrapper makeBuf(Gia_Obj_t* pObj) {
        return ObjWrapper(pObj, ObjType::BUF);
    }

    static ObjWrapper makeConst(Gia_Obj_t* pObj) {
        return ObjWrapper(pObj, ObjType::CONST);
    }

    // Accessors
    Gia_Obj_t* get() { return pObj_; }
    const Gia_Obj_t* get() const { return pObj_; }

    ObjType type() const { return type_; }

    // Type checking
    bool isNone() const { return type_ == ObjType::NONE; }
    bool isPi() const { return type_ == ObjType::PI; }
    bool isPo() const { return type_ == ObjType::PO; }
    bool isAnd() const { return type_ == ObjType::AND; }
    bool isMux() const { return type_ == ObjType::MUX; }
    bool isXor() const { return type_ == ObjType::XOR; }
    bool isBuf() const { return type_ == ObjType::BUF; }
    bool isConst() const { return type_ == ObjType::CONST; }

    // Object properties
    bool isCi() const { return isPi() || (pObj_ && Gia_ObjIsCi(pObj_)); }
    bool isCo() const { return isPo() || (pObj_ && Gia_ObjIsCo(pObj_)); }
    bool isGate() const { return isAnd() || isMux() || isXor() || isBuf(); }

    // Fanin access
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

    explicit operator bool() const {
        return pObj_ != nullptr;
    }

private:
    Gia_Obj_t* pObj_;
    ObjType type_;
};

//============================================================================
// Variant type for different GIA object representations
//============================================================================

/**
 * @brief Discriminated union for representing different GIA object variants.
 *
 * This provides type-safe handling of different GIA object types using
 * std::variant instead of void* casts with external type tags.
 *
 * Usage:
 *   GiaObject obj = GiaObjConverter::toVariant(pObj);
 *
 *   std::visit([](auto&& arg) {
 *       using T = std::decay_t<decltype(arg)>;
 *       if constexpr (std::is_same_v<T, Gia_Obj_t*>) {
 *           // Handle raw pointer case
 *       }
 *   }, obj);
 */
using GiaObject = std::variant<
    Gia_Obj_t*,           // Regular object pointer
    ObjWrapper            // Object with type tag
>;

/**
 * @brief Variant for representing node content.
 *
 * Used when different nodes have different internal representations.
 */
using NodeContent = std::variant<
    std::monostate,       // Empty/default
    std::pair<int, int>,  // Binary operation (fanin0, fanin1)
    std::vector<int>      // Multi-input operation
>;

//============================================================================
// Conversion utilities
//============================================================================

/**
 * @brief Converts Gia_Obj_t* to ObjWrapper with automatic type detection.
 *
 * Usage:
 *   ObjWrapper wrapped = GiaObjConverter::toWrapper(pObj);
 *   if (wrapped.isAnd()) { ... }
 */
class GiaObjConverter {
public:
    /**
     * @brief Converts raw GIA object to typed wrapper.
     */
    static ObjWrapper toWrapper(Gia_Obj_t* pObj) {
        if (!pObj) return ObjWrapper();

        if (Gia_ObjIsPi(pObj)) return ObjWrapper::makePi(pObj);
        if (Gia_ObjIsPo(pObj)) return ObjWrapper::makePo(pObj);
        if (Gia_ObjIsAnd(pObj)) return ObjWrapper::makeAnd(pObj);
        if (Gia_ObjIsBuf(pObj)) return ObjWrapper::makeBuf(pObj);
        if (Gia_ObjIsConst0(pObj) || Gia_ObjIsConst1(pObj)) {
            return ObjWrapper::makeConst(pObj);
        }

        // Default to raw pointer for unknown types
        return ObjWrapper(pObj, ObjType::NONE);
    }

    /**
     * @brief Converts to variant type.
     */
    static GiaObject toVariant(Gia_Obj_t* pObj) {
        return GiaObject(pObj);
    }

    /**
     * @brief Converts to wrapped variant.
     */
    static GiaObject toWrappedVariant(Gia_Obj_t* pObj) {
        return GiaObject(toWrapper(pObj));
    }

    /**
     * @brief Gets the ObjType from a Gia_Obj_t*.
     */
    static ObjType getType(Gia_Obj_t* pObj) {
        if (!pObj) return ObjType::NONE;
        if (Gia_ObjIsPi(pObj)) return ObjType::PI;
        if (Gia_ObjIsPo(pObj)) return ObjType::PO;
        if (Gia_ObjIsAnd(pObj)) return ObjType::AND;
        if (Gia_ObjIsBuf(pObj)) return ObjType::BUF;
        if (Gia_ObjIsConst0(pObj) || Gia_ObjIsConst1(pObj)) return ObjType::CONST;
        return ObjType::NONE;
    }
};

//============================================================================
// Visitor helpers for GiaObject variant
//============================================================================

/**
 * @brief Checks if GiaObject contains a raw pointer.
 */
struct IsRawPtrVisitor {
    bool operator()(Gia_Obj_t*) const { return true; }
    bool operator()(const ObjWrapper&) const { return false; }
};

/**
 * @brief Checks if GiaObject contains a wrapped object.
 */
struct IsWrappedVisitor {
    bool operator()(Gia_Obj_t*) const { return false; }
    bool operator()(const ObjWrapper&) const { return true; }
};

/**
 * @brief Extracts raw pointer from variant.
 */
struct ExtractPtrVisitor {
    Gia_Obj_t* operator()(Gia_Obj_t* pObj) const { return pObj; }
    Gia_Obj_t* operator()(const ObjWrapper& w) const { return w.get(); }
};

/**
 * @brief Extracts type from variant.
 */
struct ExtractTypeVisitor {
    ObjType operator()(Gia_Obj_t*) const { return ObjType::NONE; }
    ObjType operator()(const ObjWrapper& w) const { return w.type(); }
};

//============================================================================
// Optional-like wrapper for nullable GIA objects
//============================================================================

/**
 * @brief Optional-like wrapper for GIA objects.
 *
 * Provides None/Some semantics similar to std::optional for GIA objects.
 *
 * Usage:
 *   GiaOptional obj = findObject(id);
 *   if (obj.has_value()) {
 *       Gia_Obj_t* pObj = obj.value();
 *   }
 */
class GiaOptional {
public:
    GiaOptional() : pObj_(nullptr), id_(-1) {}

    GiaOptional(Gia_Obj_t* pObj, int id)
        : pObj_(pObj), id_(id) {}

    static GiaOptional none() { return GiaOptional(); }

    static GiaOptional some(Gia_Obj_t* pObj, int id = -1) {
        return GiaOptional(pObj, id >= 0 ? id : Gia_ObjId(nullptr, pObj));
    }

    bool has_value() const { return pObj_ != nullptr; }
    explicit operator bool() const { return has_value(); }

    Gia_Obj_t* value() { return pObj_; }
    const Gia_Obj_t* value() const { return pObj_; }

    Gia_Obj_t* operator->() { return pObj_; }
    const Gia_Obj_t* operator->() const { return pObj_; }

    int id() const { return id_; }

    Gia_Obj_t* get() { return pObj_; }
    const Gia_Obj_t* get() const { return pObj_; }

private:
    Gia_Obj_t* pObj_;
    int id_;
};

//============================================================================
// Result type for operations that can fail
//============================================================================

/**
 * @brief Result type for operations that can return errors.
 *
 * Usage:
 *   GiaResult result = tryProcessObject(pObj);
 *   if (result.is_ok()) {
 *       auto value = result.value();
 *   } else {
 *       GiaError error = result.error();
 *   }
 */
template <typename T>
class GiaResult {
public:
    using ValueType = T;
    using ErrorType = int;  // Could be extended to more complex error types

    static GiaResult ok(const T& value) {
        GiaResult r;
        r.value_ = value;
        r.has_value_ = true;
        r.has_error_ = false;
        return r;
    }

    static GiaResult error(int err) {
        GiaResult r;
        r.error_ = err;
        r.has_value_ = false;
        r.has_error_ = true;
        return r;
    }

    bool is_ok() const { return has_value_; }
    bool is_error() const { return has_error_; }
    bool has_value() const { return has_value_; }

    const T& value() const { return value_; }
    const T& operator*() const { return value_; }

    int error() const { return error_; }

    T* get() { return has_value_ ? &value_ : nullptr; }
    const T* get() const { return has_value_ ? &value_ : nullptr; }

private:
    GiaResult() : has_value_(false), has_error_(false) {}

    T value_;
    int error_;
    bool has_value_;
    bool has_error_;
};

//============================================================================
// Tagged pointer for GIA objects with metadata
//============================================================================

/**
 * @brief Tagged pointer combining object with metadata.
 *
 * Useful for passing additional information (mark, level, etc.)
 * along with the object pointer.
 */
struct TaggedPtr {
    Gia_Obj_t* pObj;
    int tag;
    int id;

    TaggedPtr() : pObj(nullptr), tag(0), id(-1) {}

    TaggedPtr(Gia_Obj_t* p, int t = 0, int i = -1)
        : pObj(p), tag(t), id(i) {}

    bool isNull() const { return pObj == nullptr; }
    explicit operator bool() const { return !isNull(); }

    Gia_Obj_t* operator->() { return pObj; }
    const Gia_Obj_t* operator->() const { return pObj; }
};

//============================================================================
// Visitor for GIA object processing
//============================================================================

/**
 * @brief Visitor pattern implementation for GIA objects.
 *
 * Usage:
 *   GiaObjVisitor visitor;
 *   visitor.addHandler<ObjType::AND>([](Gia_Obj_t* p) { ... });
 *   visitor.visit(pObj);
 */
template <typename... Handlers>
class GiaObjVisitor {
public:
    template <ObjType Type, typename Handler>
    void addHandler(Handler&& h) {
        // Handler registration would go here
        (void)h;  // Placeholder for handler storage
    }

    template <typename VisitorFunc>
    void visit(Gia_Obj_t* pObj, VisitorFunc&& func) {
        if (!pObj) return;
        func(pObj);
    }

    template <typename VisitorFunc>
    void visit(const ObjWrapper& obj, VisitorFunc&& func) {
        func(obj);
    }
};

} // namespace gia
} // namespace abc

#endif // __cplusplus

#endif // ABC__aig__gia__gia_variant_h