/**CFile****************************************************************

  FileName    [abc_public.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [Public C++ API.]

  Synopsis    [Public C++ API for ABC with RAII semantics.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__base__abc__abc_public_h
#define ABC__base__abc__abc_public_h

#include <memory>
#include <string>
#include <vector>
#include <functional>

// Forward declarations
struct Abc_Frame_t_;
struct Gia_Man_t_;
struct Abc_Ntk_t_;

#ifdef __cplusplus

namespace abc {

//============================================================================
// AbcFrame - C++ wrapper for Abc_Frame_t with RAII semantics
//============================================================================

/**
 * @brief C++ wrapper for Abc_Frame_t with automatic memory management.
 *
 * This class provides RAII semantics for ABC's frame structure. When a Frame
 * object goes out of scope, cleanup is automatically performed.
 *
 * Usage:
 *   auto frame = Frame::create();
 *   frame->read("design.aig");
 *   frame->runCommand("strash");
 *   frame->write("output.aig");
 *
 * Or with modern C++ patterns:
 *   {
 *     auto frame = Frame::create();
 *     // Use frame...
 *   } // Automatically cleaned up
 */
class Frame {
public:
    //------------------------------------------------------------------------
    // Factory methods
    //------------------------------------------------------------------------

    /**
     * @brief Creates a new ABC frame.
     * @return Unique pointer to Frame wrapper.
     */
    static std::unique_ptr<Frame> create() {
        Abc_Frame_t* raw = Abc_FrameAllocate();
        if (!raw) return nullptr;
        return std::unique_ptr<Frame>(new Frame(raw));
    }

    //------------------------------------------------------------------------
    // Destructor
    //------------------------------------------------------------------------

    ~Frame() {
        if (raw_) {
            Abc_FrameEnd(raw_);
            raw_ = nullptr;
        }
    }

    //------------------------------------------------------------------------
    // No copying - transfer ownership only
    //------------------------------------------------------------------------

    Frame(const Frame&) = delete;
    Frame& operator=(const Frame&) = delete;

    //------------------------------------------------------------------------
    // Move semantics
    //------------------------------------------------------------------------

    Frame(Frame&& other) noexcept : raw_(other.raw_) {
        other.raw_ = nullptr;
    }

    Frame& operator=(Frame&& other) noexcept {
        if (this != &other) {
            if (raw_) Abc_FrameEnd(raw_);
            raw_ = other.raw_;
            other.raw_ = nullptr;
        }
        return *this;
    }

    //------------------------------------------------------------------------
    // Accessors
    //------------------------------------------------------------------------

    Abc_Frame_t* get() { return raw_; }
    const Abc_Frame_t* get() const { return raw_; }

    Abc_Frame_t& operator*() { return *raw_; }
    const Abc_Frame_t& operator*() const { return *raw_; }

    Abc_Frame_t* operator->() { return raw_; }
    const Abc_Frame_t* operator->() const { return raw_; }

    //------------------------------------------------------------------------
    // Network access
    //------------------------------------------------------------------------

    /**
     * @brief Gets the current network.
     */
    Abc_Ntk_t* getCurrentNetwork() const;

    /**
     * @brief Sets the current network.
     */
    void setCurrentNetwork(Abc_Ntk_t* ntk);

    /**
     * @brief Gets the current GIA manager.
     */
    Gia_Man_t* getGia() const;

    /**
     * @brief Gets the best network by area.
     */
    Abc_Ntk_t* getBestNetwork() const;

    //------------------------------------------------------------------------
    // File operations
    //------------------------------------------------------------------------

    /**
     * @brief Reads a design from file.
     * @param filename Path to the design file.
     * @return true if successful.
     */
    bool read(const std::string& filename);

    /**
     * @brief Writes a design to file.
     * @param filename Output file path.
     * @return true if successful.
     */
    bool write(const std::string& filename);

    /**
     * @brief Reads a design in AIGER format.
     */
    bool readAiger(const std::string& filename, bool simple = false,
                   bool skipStrash = false);

    /**
     * @brief Writes a design in AIGER format.
     */
    bool writeAiger(const std::string& filename);

    //------------------------------------------------------------------------
    // Command execution
    //------------------------------------------------------------------------

    /**
     * @brief Runs a single ABC command.
     * @param cmd Command string to execute.
     * @return 0 on success, non-zero on failure.
     */
    int runCommand(const std::string& cmd);

    /**
     * @brief Runs multiple commands from a script.
     * @param filename Path to script file.
     * @return true if all commands succeeded.
     */
    bool runScript(const std::string& filename);

    /**
     * @brief Executes a command with callback for progress.
     */
    using CommandCallback = std::function<void(const char* cmd, double time)>;
    void runCommandWithCallback(const std::string& cmd, CommandCallback callback);

    //------------------------------------------------------------------------
    // Verification
    //------------------------------------------------------------------------

    /**
     * @brief Runs verification on the current design.
     * @return true if verification passed.
     */
    bool verify();

    /**
     * @brief Runs BMC verification.
     * @param nFrames Number of frames to check.
     * @return true if all frames pass.
     */
    bool verifyBmc(int nFrames);

    /**
     * @brief Gets the current verification status.
     * @return 1=proved, 0=disproved, -1=undecided.
     */
    int getStatus() const;

    //------------------------------------------------------------------------
    // Statistics
    //------------------------------------------------------------------------

    /**
     * @brief Gets the command execution time.
     */
    double getCommandTime() const;

    /**
     * @brief Gets the total runtime.
     */
    double getTotalTime() const;

    /**
     * @brief Gets the number of steps (commands executed).
     */
    int getStepCount() const;

    /**
     * @brief Resets the timer.
     */
    void resetTime();

    //------------------------------------------------------------------------
    // Check if valid
    //------------------------------------------------------------------------

    explicit operator bool() const { return raw_ != nullptr; }
    bool empty() const { return raw_ == nullptr; }

    //------------------------------------------------------------------------
    // Release ownership
    //------------------------------------------------------------------------

    Abc_Frame_t* release() {
        Abc_Frame_t* tmp = raw_;
        raw_ = nullptr;
        return tmp;
    }

private:
    explicit Frame(Abc_Frame_t* raw) : raw_(raw) {
        if (raw_) Abc_FrameInit(raw_);
    }

    Abc_Frame_t* raw_ = nullptr;
};

//============================================================================
// GiaMan wrapper for Frame
//============================================================================

/**
 * @brief Convenience wrapper that associates a GIA manager with a frame.
 *
 * Usage:
 *   auto gia = GiaWithFrame::create(frame.get(), 1000);
 */
class GiaWithFrame {
public:
    static std::unique_ptr<GiaWithFrame> create(Abc_Frame_t* frame, int nObjsMax = 0);

    Gia_Man_t* getGia() const;
    Abc_Frame_t* getFrame() const { return frame_; }

private:
    GiaWithFrame(Abc_Frame_t* frame, Gia_Man_t* gia)
        : frame_(frame), gia_(gia) {}

    Abc_Frame_t* frame_;
    Gia_Man_t* gia_;
};

//============================================================================
// Unique pointer type aliases
//============================================================================

using FrameUniquePtr = std::unique_ptr<Frame>;
using GiaWithFrameUniquePtr = std::unique_ptr<GiaWithFrame>;

//============================================================================
// Implementation details
//============================================================================

inline Abc_Ntk_t* Frame::getCurrentNetwork() const {
    return raw_ ? raw_->pNtkCur : nullptr;
}

inline void Frame::setCurrentNetwork(Abc_Ntk_t* ntk) {
    if (raw_) raw_->pNtkCur = ntk;
}

inline Gia_Man_t* Frame::getGia() const {
    return raw_ ? raw_->pGia : nullptr;
}

inline Abc_Ntk_t* Frame::getBestNetwork() const {
    return raw_ ? raw_->pNtkBest : nullptr;
}

inline int Frame::getStatus() const {
    return raw_ ? raw_->Status : -1;
}

inline double Frame::getCommandTime() const {
    return raw_ ? raw_->TimeCommand : 0.0;
}

inline double Frame::getTotalTime() const {
    return raw_ ? raw_->TimeTotal : 0.0;
}

inline int Frame::getStepCount() const {
    return raw_ ? raw_->nSteps : 0;
}

inline void Frame::resetTime() {
    if (raw_) {
        raw_->TimeCommand = 0.0;
        raw_->TimeTotal = 0.0;
    }
}

//============================================================================
// Backward compatibility
//============================================================================

/**
 * @brief Backward compatibility wrapper.
 *
 * Allows using Frame with legacy C code.
 */
struct FrameHandle {
    Abc_Frame_t* frame;

    FrameHandle() : frame(nullptr) {}
    explicit FrameHandle(Abc_Frame_t* f) : frame(f) {}

    Abc_Frame_t* get() const { return frame; }
    operator bool() const { return frame != nullptr; }
};

//============================================================================
// Exception types
//============================================================================

/**
 * @brief Base exception for ABC errors.
 */
class AbcException : public std::runtime_error {
public:
    AbcException(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @brief Exception for file operations.
 */
class AbcFileException : public AbcException {
public:
    AbcFileException(const std::string& msg) : AbcException(msg) {}
};

/**
 * @brief Exception for command execution.
 */
class AbcCommandException : public AbcException {
public:
    AbcCommandException(const std::string& cmd, int result)
        : AbcException("Command '" + cmd + "' failed with result " + std::to_string(result)),
          command(cmd), result(result) {}

    const std::string command;
    const int result;
};

} // namespace abc

#endif // __cplusplus

#endif // ABC__base__abc__abc_public_h