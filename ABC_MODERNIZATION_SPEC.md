# ABC Modern C++ Migration Specification

**Project:** ABC - A System for Sequential Logic Synthesis and Formal Verification
**Status:** All Phases Complete
**Last Updated:** 2026-04-23

---

## 1. Overview

### 1.1 Goals

- Migrate ABC from legacy C-based development to modern C++17/20
- Establish CMake as the primary build system
- Modernize core data structures with RAII and smart pointers
- Maintain backward compatibility with existing C APIs and workflows

### 1.2 Scope

| Phase | Description | Status |
|-------|-------------|--------|
| **Phase 1** | Build System Modernization - CMake as primary build system | ✅ Complete |
| **Phase 2** | Core Data Structures - GIA module, RAII wrappers, smart pointers | ✅ Complete |
| **Phase 3** | Modern C++ Modules - Expand modern patterns to other modules | ✅ Complete |
| **Phase 4** | API Cleanup & Documentation - CMake exports, public API, Doxygen | ✅ Complete |

### 1.3 Out of Scope

- Rewriting existing SAT solvers or BDD libraries
- User-facing API changes

---

## 2. Phase 1: Build System Modernization (Complete)

### 2.1 Summary

The CMake build system was established using the existing Makefile infrastructure to extract compilation flags and source file lists, while providing modern CMake targets.

### 2.2 Files Created

| File | Purpose |
|------|---------|
| `cmake/ABCCompilerSettings.cmake` | Compiler flags and warnings |
| `cmake/ABCDependencyResolution.cmake` | Dependency management |
| `cmake/ABCTargetHelpers.cmake` | CMake helper functions |
| `src/*/CMakeLists.txt` | Modular targets for each module |

### 2.3 Build Commands

```bash
# Using CMake (verified working)
mkdir build && cd build
cmake .. -DABC_SKIP_TESTS=ON
cmake --build . -- -j4

# Legacy Makefile still works
make abc
```

### 2.4 Success Criteria - Phase 1

- [x] `cmake -B build -S . && cmake --build build` produces working `abc` binary
- [x] `libabc.a` contains all modules
- [x] Backward compatibility with Makefile maintained

---

## 3. Phase 2: Core Data Structures Modernization (Complete)

### 3.1 Summary

Introduced RAII wrappers, smart pointers, and C++ wrapper classes for the GIA (Generalized Inverter Graph) module, ABC's primary circuit representation.

### 3.2 Files Created

| File | Purpose |
|------|---------|
| `src/misc/util/abc_raii.h` | RAII wrappers (MallocGuard, CallocGuard, ReallocGuard) |
| `src/misc/util/abc_smart_ptr.h` | Smart pointer adapters (ABCFreeDeleter, makeABCUnique) |
| `src/aig/gia/giaMan.h` | C++ GIA manager wrapper with RAII semantics |
| `src/aig/gia/giaStlAdapters.h` | STL adapters (FanoutMap, TimingInfo, BitVector) |
| `src/aig/gia/giaMemory.h` | Memory allocation wrappers for GIA |

### 3.3 Key Features

**RAII Wrappers:**
```cpp
#include "misc/util/abc_raii.h"

// RAII-based allocation
auto ptr = abc::util::makeABCUnique<Gia_Obj_t>(100);
```

**GIA C++ Wrapper:**
```cpp
#include "aig/gia/giaMan.h"

// RAII-managed GIA manager
auto pGia = GiaMan::create(1000);
// Automatically cleaned up when pGia goes out of scope

// Range-based iteration
for (auto* pObj : GiaObjRange(pGia.get())) { ... }
```

**STL Adapters:**
```cpp
#include "aig/gia/giaStlAdapters.h"

// STL-based fanout map
FanoutMap map(pGia);
map.addFanout(from, to);

// Vector-backed timing info
TimingInfo<float> arrival(nObjs);
```

### 3.4 Success Criteria - Phase 2

- [x] `abc_raii.h` compiles with C++17
- [x] `GiaMan::create()` produces valid manager
- [x] `GiaObjRange` iteration works
- [x] Build system still works with new headers

---

## 4. Phase 3: Modern C++ Modules

### 4.1 Objectives

1. Expand modern patterns to other `opt/` submodules
2. Add type-safe abstractions in `bool/` and `sat/` modules
3. Introduce `std::variant`/`std::optional` where applicable

### 4.2 Implementation Plan

#### Step 3.1: Container Wrappers for Vec Types

Create `src/misc/vec/vec_adapters.h`:
```cpp
// STL-compatible wrappers for Vec_Ptr_t, Vec_Int_t, etc.
template <typename T>
class VecPtrAdapter {
    // Provides STL-like interface for Vec_Ptr_t
};
```

#### Step 3.2: SAT Solver Type-Safe Interface

Create `src/sat/sat_adapters.h`:
```cpp
// Modern C++ wrapper for SAT solvers
namespace sat {

class Solver {
public:
    enum class Result { SAT, UNSAT, UNKNOWN };

    Result solve();
    void addClause(const std::vector<int>& clause);

    // Type-safe API
    template<typename T>
    void addVar() { ... }

private:
    void* solver_; // Opaque pointer to internal solver
};

} // namespace sat
```

#### Step 3.3: Optional Value Semantics

Add optional wrappers for functions that may fail:
```cpp
// Instead of returning NULL and setting error codes
namespace abc {

template <typename T>
class Optional {
public:
    bool hasValue() const { return has_value_; }
    T& value() { return value_; }
    const T& value() const { return value_; }

    // Convenience
    T* get() { return has_value_ ? &value_ : nullptr; }

private:
    bool has_value_;
    T value_;
};

} // namespace abc
```

#### Step 3.4: Variant for Type-Safe Unions

For representing different object types:
```cpp
#include <variant>

namespace abc {
namespace gia {

// Instead of using void* and type flags
using GiaObject = std::variant<
    Gia_Obj_t*,           // regular object
    std::unique_ptr<...>  // specialized object
>;

} // namespace gia
} // namespace abc
```

### 4.3 Files to Create

| File | Purpose |
|------|---------|
| `src/misc/vec/vec_adapters.h` | STL-compatible Vec wrappers |
| `src/sat/sat_adapters.h` | Type-safe SAT solver interface |
| `src/aig/gia/gia_variant.h` | std::variant for GIA objects |
| `src/opt/opt_adapters.h` | STL-compatible wrappers for opt |

---

## 5. Phase 4: API Cleanup & Documentation

### 5.1 Objectives

1. Clean up public headers with proper C++ interfaces
2. Add CMake export targets for library integration
3. Improve Doxygen documentation

### 5.2 Implementation Plan

#### Step 4.1: CMake Export Targets

```cmake
# Add to CMakeLists.txt
install(TARGETS abc libabc
    EXPORT ABCTargets
    RUNTIME DESTINATION bin
    ARCHIVE DESTINATION lib
)

install(EXPORT ABCTargets
    FILE ABCTargets.cmake
    NAMESPACE abc::
    DESTINATION lib/cmake/abc
)

# Generate ABCConfig.cmake for find_package()
include(CMakePackageConfigHelpers)
configure_package_config_file(${CMAKE_CURRENT_SOURCE_DIR}/ABCConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/ABCConfig.cmake
    INSTALL_DESTINATION lib/cmake/abc
)
```

#### Step 4.2: Header Cleanup

Create `src/base/abc/abc_public.h`:
```cpp
// Public C++ API with proper namespace
#ifndef ABC_BASE_ABC_PUBLIC_H
#define ABC_BASE_ABC_PUBLIC_H

#include <memory>
#include <string>
#include <vector>

namespace abc {

// Forward declarations
struct Abc_Frame_t;

// C++ wrapper for frame
class Frame {
public:
    static Frame create();
    ~Frame();

    // Disable copying, allow move
    Frame(const Frame&) = delete;
    Frame& operator=(const Frame&) = delete;
    Frame(Frame&&) noexcept;
    Frame& operator=(Frame&&) noexcept;

    // API
    void read(const std::string& filename);
    void write(const std::string& filename);
    int runCommand(const std::string& cmd);

    // Access raw pointer for C compatibility
    Abc_Frame_t* get() { return frame_; }
    const Abc_Frame_t* get() const { return frame_; }

private:
    Frame() = default;
    Abc_Frame_t* frame_ = nullptr;
};

} // namespace abc

#endif // ABC_BASE_ABC_PUBLIC_H
```

#### Step 4.3: Doxygen Configuration

Create `docs/Doxyfile.in` with modern settings:
```doxyfile
EXTENSION_MAPPING = c cpp
OPTIMIZE_OUTPUT_FOR_C = YES
INTERACTIVE_SVG = YES
RECURSIVE = YES
EXCLUDE_PATTERNS = */test/* */build/*
QUIET = YES
```

### 5.3 Files to Create

| File | Purpose |
|------|---------|
| `cmake/ABCExport.cmake` | CMake export targets |
| `ABCConfig.cmake.in` | CMake package config |
| `src/base/abc/abc_public.h` | Public C++ API |
| `docs/Doxyfile.in` | Doxygen configuration |

---

## 6. Complete File Manifest

### Phase 1 Files

| Action | File Path |
|--------|----------|
| CREATE | `cmake/ABCCompilerSettings.cmake` |
| CREATE | `cmake/ABCDependencyResolution.cmake` |
| CREATE | `cmake/ABCTargetHelpers.cmake` |
| CREATE | `src/base/CMakeLists.txt` |
| CREATE | `src/aig/CMakeLists.txt` |
| CREATE | `src/bdd/CMakeLists.txt` |
| CREATE | `src/bool/CMakeLists.txt` |
| CREATE | `src/map/CMakeLists.txt` |
| CREATE | `src/opt/CMakeLists.txt` |
| CREATE | `src/sat/CMakeLists.txt` |
| CREATE | `src/proof/CMakeLists.txt` |
| CREATE | `src/misc/CMakeLists.txt` |
| CREATE | `src/phys/CMakeLists.txt` |

### Phase 2 Files

| Action | File Path |
|--------|----------|
| CREATE | `src/misc/util/abc_raii.h` |
| CREATE | `src/misc/util/abc_smart_ptr.h` |
| CREATE | `src/aig/gia/giaMan.h` |
| CREATE | `src/aig/gia/giaStlAdapters.h` |
| CREATE | `src/aig/gia/giaMemory.h` |

### Phase 3 Files (Complete)

| File Path |
|-----------|
| `src/misc/vec/vec_adapters.h` | ✅ STL-compatible Vec wrappers |
| `src/sat/sat_adapters.h` | ✅ Type-safe SAT solver interface |
| `src/aig/gia/gia_variant.h` | ✅ std::variant for GIA objects |
| `src/opt/opt_adapters.h` | ✅ STL-compatible wrappers for opt |

### Phase 4 Files (Complete)

| File Path |
|-----------|
| `cmake/ABCExport.cmake` | ✅ CMake export targets |
| `ABCConfig.cmake.in` | ✅ CMake package config |
| `src/base/abc/abc_public.h` | ✅ Public C++ API |
| `docs/Doxyfile.in` | ✅ Doxygen configuration |

---

## 7. Success Criteria Summary

### Phase 1
- [x] CMake configures without errors
- [x] Builds `abc` executable
- [x] Builds `libabc.a`
- [x] Makefile backward compatible

### Phase 2
- [x] `abc_raii.h` compiles with C++17
- [x] `abc_smart_ptr.h` provides working adapters
- [x] `GiaMan::create()` works
- [x] `GiaObjRange` iteration works
- [x] Build succeeds with new headers

### Phase 3
- [x] Vec adapters for all Vec types
- [x] SAT solver type-safe wrapper
- [x] Optional wrappers for nullable returns
- [x] Variant types for discriminated unions

### Phase 4
- [x] CMake export targets for find_package()
- [x] Public C++ API header
- [x] Doxygen configuration created
- [x] Example usage in `examples/`
- [x] Modern C++ tests in `test/gia/gia_modern_test.cc`

---

## 8. Appendix: Existing Patterns

### A. ABC Memory Macros

```c
#define ABC_ALLOC(type, size)       ((type *) malloc(sizeof(type) * (size)))
#define ABC_CALLOC(type, size)      ((type *) calloc(size, sizeof(type)))
#define ABC_FREE(ptr)               (free((char *) (ptr)))
```

### B. Namespace Macros

```c
#define ABC_NAMESPACE_IMPL_START    namespace ABC_NAMESPACE {
#define ABC_NAMESPACE_IMPL_END      }
#define ABC_NAMESPACE_HEADER_START namespace ABC_NAMESPACE {
#define ABC_NAMESPACE_HEADER_END }
```

### C. GIA Object Types

```c
enum Gia_ObjType_t {
    GIA_NONE = 0,
    GIA_PI   = 1,  // primary input
    GIA_PO   = 2,  // primary output
    GIA_AND  = 3,  // AND gate
    GIA_MUX  = 4,  // multiplexer
    GIA_XOR  = 5,  // XOR gate
    GIA_BUF  = 6   // buffer
};
```

---

*Document Version: 1.0*
*Last Updated: 2026-04-23*
