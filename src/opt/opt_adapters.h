/**CFile****************************************************************

  FileName    [opt_adapters.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [Optimization STL adapters.]

  Synopsis    [STL-compatible adapters for opt module data structures.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__opt__opt_adapters_h
#define ABC__opt__opt_adapters_h

#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <functional>
#include <utility>
#include "misc/vec/vecPtr.h"
#include "misc/vec/vecInt.h"
#include "misc/util/abc_smart_ptr.h"

#ifdef __cplusplus

namespace abc {
namespace opt {

//============================================================================
// Optimization container adapters
//============================================================================

/**
 * @brief Range-based iteration result for optimization operations.
 */
template <typename T>
struct OptRange {
    T begin_;
    T end_;

    T begin() const { return begin_; }
    T end() const { return end_; }
    bool empty() const { return begin_ == end_; }
    size_t size() const { return std::distance(begin_, end_); }
};

/**
 * @brief Statistics collector for optimization passes.
 */
class OptStats {
public:
    OptStats() : objects_(0), improved_(0), removed_(0), time_(0.0) {}

    void reset() {
        objects_ = improved_ = removed_ = 0;
        time_ = 0.0;
    }

    void incObjects(int n = 1) { objects_ += n; }
    void incImproved(int n = 1) { improved_ += n; }
    void incRemoved(int n = 1) { removed_ += n; }
    void setTime(double t) { time_ = t; }

    int objects() const { return objects_; }
    int improved() const { return improved_; }
    int removed() const { return removed_; }
    double time() const { return time_; }

    double improvementRatio() const {
        return objects_ > 0 ? static_cast<double>(improved_) / objects_ : 0.0;
    }

private:
    int objects_;
    int improved_;
    int removed_;
    double time_;
};

/**
 * @brief Callback for optimization progress reporting.
 */
class OptProgressCallback {
public:
    virtual ~OptProgressCallback() = default;

    virtual void onStart(int total) = 0;
    virtual void onProgress(int current) = 0;
    virtual void onComplete(const OptStats& stats) = 0;
    virtual void onError(const std::string& msg) = 0;
};

/**
 * @brief Default progress callback that prints to FILE*.
 */
class DefaultProgressCallback : public OptProgressCallback {
public:
    explicit DefaultProgressCallback(FILE* fp = stdout)
        : fp_(fp), total_(0), last_percent_(0) {}

    void onStart(int total) override {
        total_ = total;
        last_percent_ = 0;
        if (fp_) fprintf(fp_, "Optimization: 0%%");
    }

    void onProgress(int current) override {
        if (fp_ && total_ > 0) {
            int percent = (current * 100) / total_;
            if (percent != last_percent_) {
                fprintf(fp_, "\rOptimization: %d%%", percent);
                fflush(fp_);
                last_percent_ = percent;
            }
        }
    }

    void onComplete(const OptStats& stats) override {
        if (fp_) {
            fprintf(fp_, "\rOptimization: 100%% (objects=%d improved=%d removed=%d time=%.2f)\n",
                    stats.objects(), stats.improved(), stats.removed(), stats.time());
        }
    }

    void onError(const std::string& msg) override {
        if (fp_) {
            fprintf(fp_, "\nError: %s\n", msg.c_str());
        }
    }

private:
    FILE* fp_;
    int total_;
    int last_percent_;
};

//============================================================================
// Cut data structure adapter
//============================================================================

/**
 * @brief Modern adapter for ABC's cut data structures.
 *
 * Cuts are used in technology mapping to represent candidate
 * implementations of a node.
 */
class CutData {
public:
    using Literal = int;
    using LiteralSet = std::vector<int>;

    CutData() : limit_(0), mask_(0) {}

    explicit CutData(int limit) : limit_(limit), mask_(0) {}

    int limit() const { return limit_; }
    void setLimit(int l) { limit_ = l; }

    int mask() const { return mask_; }
    void setMask(int m) { mask_ = m; }

    bool isFull() const { return leaves_.size() >= static_cast<size_t>(limit_); }

    void clear() {
        mask_ = 0;
        leaves_.clear();
    }

    void addLeaf(int lit) {
        if (!isFull()) {
            leaves_.push_back(lit);
            mask_ |= (1 << (lit & 31));
        }
    }

    const LiteralSet& leaves() const { return leaves_; }
    int numLeaves() const { return static_cast<int>(leaves_.size()); }

    // Check if cut contains a literal
    bool contains(int lit) const {
        return (mask_ & (1 << (lit & 31))) != 0;
    }

    // Check if cut is matching another
    bool matches(const CutData& other) const {
        return mask_ == other.mask_;
    }

private:
    int limit_;
    int mask_;
    LiteralSet leaves_;
};

/**
 * @brief Container for multiple cuts.
 */
class CutContainer {
public:
    using CutPtr = std::unique_ptr<CutData>;
    using const_iterator = std::vector<CutPtr>::const_iterator;

    explicit CutContainer(int numNodes) {
        cuts_.resize(numNodes);
    }

    CutData* getCut(int nodeId) {
        if (nodeId >= static_cast<int>(cuts_.size())) {
            return nullptr;
        }
        return cuts_[nodeId].get();
    }

    void setCut(int nodeId, CutPtr cut) {
        if (nodeId < static_cast<int>(cuts_.size())) {
            cuts_[nodeId] = std::move(cut);
        }
    }

    void clear() {
        for (auto& cut : cuts_) {
            cut.reset();
        }
    }

    size_t size() const { return cuts_.size(); }
    bool empty() const { return cuts_.empty(); }

    const_iterator begin() const { return cuts_.begin(); }
    const_iterator end() const { return cuts_.end(); }

private:
    std::vector<CutPtr> cuts_;
};

//============================================================================
// Network delay calculator adapter
//============================================================================

/**
 * @brief Adapter for delay calculation results.
 */
class DelayResult {
public:
    DelayResult() : arrival_(0.0), required_(0.0), slack_(0.0), critical_(false) {}

    DelayResult(double arr, double req)
        : arrival_(arr), required_(req),
          slack_(req - arr),
          critical_(slack_ <= 0.0) {}

    double arrival() const { return arrival_; }
    double required() const { return required_; }
    double slack() const { return slack_; }
    bool critical() const { return critical_; }

    void update(double arr, double req) {
        arrival_ = arr;
        required_ = req;
        slack_ = req - arr;
        critical_ = slack_ <= 0.0;
    }

private:
    double arrival_;
    double required_;
    double slack_;
    bool critical_;
};

/**
 * @brief Path delay information.
 */
class PathInfo {
public:
    PathInfo() : delay_(0.0), slack_(0.0) {}

    const std::vector<int>& nodes() const { return nodes_; }
    double delay() const { return delay_; }
    double slack() const { return slack_; }

    void addNode(int id) { nodes_.push_back(id); }
    void setDelay(double d) { delay_ = d; }
    void setSlack(double s) { slack_ = s; }

    void reverse() { std::reverse(nodes_.begin(), nodes_.end()); }

    int size() const { return static_cast<int>(nodes_.size()); }
    bool empty() const { return nodes_.empty(); }

private:
    std::vector<int> nodes_;
    double delay_;
    double slack_;
};

//============================================================================
// Timing window adapter
//============================================================================

/**
 * @brief Time window for sequential optimization.
 */
class TimeWindow {
public:
    TimeWindow() : start_(0.0), end_(0.0) {}

    TimeWindow(double start, double end)
        : start_(start), end_(end) {}

    double start() const { return start_; }
    double end() const { return end_; }
    double duration() const { return end_ - start_; }

    bool contains(double t) const {
        return t >= start_ && t <= end_;
    }

    bool overlaps(const TimeWindow& other) const {
        return !(end_ < other.start_ || start_ > other.end_);
    }

private:
    double start_;
    double end_;
};

/**
 * @brief Collection of timing windows.
 */
class TimeWindowSet {
public:
    using const_iterator = std::vector<TimeWindow>::const_iterator;

    void addWindow(double start, double end) {
        windows_.emplace_back(start, end);
    }

    void clear() { windows_.clear(); }

    size_t size() const { return windows_.size(); }
    bool empty() const { return windows_.empty(); }

    const TimeWindow& operator[](size_t i) const { return windows_[i]; }

    const_iterator begin() const { return windows_.begin(); }
    const_iterator end() const { return windows_.end(); }

private:
    std::vector<TimeWindow> windows_;
};

//============================================================================
// Buffer insertion helper
//============================================================================

/**
 * @brief Buffer insertion plan for timing optimization.
 */
struct BufferInsertion {
    int driver;       // Driver node
    int load;         // Load node
    double delay;     // Delay to add
    int buffer;       // New buffer node (after insertion)

    BufferInsertion()
        : driver(-1), load(-1), delay(0.0), buffer(-1) {}

    BufferInsertion(int d, int l, double delay_)
        : driver(d), load(l), delay(delay_), buffer(-1) {}
};

/**
 * @brief Set of buffer insertions.
 */
class BufferInsertionSet {
public:
    using const_iterator = std::vector<BufferInsertion>::const_iterator;

    void add(const BufferInsertion& bi) {
        insertions_.push_back(bi);
    }

    void clear() { insertions_.clear(); }

    size_t size() const { return insertions_.size(); }
    bool empty() const { return insertions_.empty(); }

    const BufferInsertion& operator[](size_t i) const { return insertions_[i]; }

    const_iterator begin() const { return insertions_.begin(); }
    const_iterator end() const { return insertions_.end(); }

private:
    std::vector<BufferInsertion> insertions_;
};

//============================================================================
// Library cell wrapper
//============================================================================

/**
 * @brief Wrapper for library cells with timing information.
 */
class CellWrapper {
public:
    CellWrapper() : id_(-1), area_(0.0), delay_(0.0) {}

    CellWrapper(int id, double area, double delay)
        : id_(id), area_(area), delay_(delay) {}

    int id() const { return id_; }
    double area() const { return area_; }
    double delay() const { return delay_; }

    void setArea(double a) { area_ = a; }
    void setDelay(double d) { delay_ = d; }

private:
    int id_;
    double area_;
    double delay_;
};

//============================================================================
// Optimization result
//============================================================================

/**
 * @brief Result of an optimization pass.
 */
struct OptResult {
    bool success;
    int nodesProcessed;
    int nodesImproved;
    int nodesRemoved;
    double timeElapsed;
    std::string message;

    static OptResult makeSuccess(int processed, int improved, int removed, double time) {
        return OptResult{true, processed, improved, removed, time, "OK"};
    }

    static OptResult makeFailure(const std::string& msg) {
        return OptResult{false, 0, 0, 0, 0.0, msg};
    }

    bool isSuccess() const { return success; }
};

//============================================================================
// Function wrapper for optimization operations
//============================================================================

/**
 * @brief Generic optimization function type.
 */
using OptFunction = std::function<OptResult()>;

/**
 * @brief Composable optimization pass.
 */
class OptPass {
public:
    OptPass() : name_("unnamed") {}
    explicit OptPass(const std::string& name) : name_(name) {}

    virtual ~OptPass() = default;

    virtual OptResult run() = 0;

    const std::string& name() const { return name_; }
    void setName(const std::string& n) { name_ = n; }

protected:
    std::string name_;
};

/**
 * @brief Compose multiple optimization passes.
 */
class OptPipeline {
public:
    void add(std::unique_ptr<OptPass> pass) {
        passes_.push_back(std::move(pass));
    }

    OptResult runAll() {
        OptResult total{true, 0, 0, 0, 0.0, ""};
        for (auto& pass : passes_) {
            OptResult r = pass->run();
            total.nodesProcessed += r.nodesProcessed;
            total.nodesImproved += r.nodesImproved;
            total.nodesRemoved += r.nodesRemoved;
            total.timeElapsed += r.timeElapsed;
            if (!r.isSuccess()) {
                total.success = false;
                total.message = r.message;
                break;
            }
        }
        return total;
    }

    size_t size() const { return passes_.size(); }
    bool empty() const { return passes_.empty(); }

private:
    std::vector<std::unique_ptr<OptPass>> passes_;
};

} // namespace opt
} // namespace abc

#endif // __cplusplus

#endif // ABC__opt__opt_adapters_h