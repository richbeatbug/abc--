/**CFile****************************************************************

  FileName    [sat_adapters.h]

  SystemName  [ABC: Logic synthesis and verification system.]

  PackageName [SAT solver C++ adapters.]

  Synopsis    [Type-safe C++ wrapper for SAT solvers.]

  Author      [ABC Team]

  Affiliation [UC Berkeley]

  Date        [Ver. 1.0. Started - April 23, 2026.]

***********************************************************************/

#ifndef ABC__sat__sat_adapters_h
#define ABC__sat__sat_adapters_h

#include <memory>
#include <vector>
#include <utility>
#include <optional>
#include <variant>
#include <stdexcept>
#include "sat/bsat/satSolver.h"
#include "sat/bsat/satVec.h"
#include "misc/util/abc_smart_ptr.h"

#ifdef __cplusplus

namespace abc {
namespace sat {

//============================================================================
// SAT Solver result types
//============================================================================

/**
 * @brief Result of SAT solving operation.
 */
enum class Result {
    SAT,       // Problem is satisfiable
    UNSAT,     // Problem is unsatisfiable
    UNKNOWN,   // Solving was interrupted or inconclusive
    ERROR      // An error occurred during solving
};

/**
 * @brief Model returned by SAT solver when problem is satisfiable.
 */
class Model {
public:
    Model() = default;

    explicit Model(int numVars) {
        values_.resize(numVars, 0);
    }

    void resize(int numVars) {
        values_.resize(numVars, 0);
    }

    int numVars() const { return static_cast<int>(values_.size()); }
    bool empty() const { return values_.empty(); }

    int get(int var) const {
        return var < numVars() ? values_[var] : 0;
    }

    void set(int var, int value) {
        if (var >= numVars()) {
            values_.resize(var + 1, 0);
        }
        values_[var] = value;
    }

    const std::vector<int>& data() const { return values_; }

    /**
     * @brief Get the literal value (var with sign).
     *
     * Returns positive literal if value is 1, complemented if 0.
     */
    int literal(int var) const {
        return values_[var] ? var : ~var;
    }

private:
    std::vector<int> values_;
};

/**
 * @brief Detailed solve result with model or conflict clause.
 */
struct SolveResult {
    Result result = Result::UNKNOWN;
    std::optional<Model> model;  // Valid if SAT
    std::vector<int> conflict;    // Valid if UNSAT (under assumptions)

    bool isSat() const { return result == Result::SAT; }
    bool isUnsat() const { return result == Result::UNSAT; }
    bool isUnknown() const { return result == Result::UNKNOWN; }
    bool hasModel() const { return model.has_value(); }
    bool hasConflict() const { return !conflict.empty(); }
};

//============================================================================
// Type-safe SAT solver wrapper
//============================================================================

/**
 * @brief Modern C++ wrapper for sat_solver_t.
 *
 * Provides type-safe interface with RAII semantics. The solver is
 * automatically cleaned up when the wrapper goes out of scope.
 *
 * Usage:
 *   Solver solver;
 *   solver.addVar();  // Creates variable (returns var id)
 *   solver.addClause({1, 2, -3});  // x1 OR x2 OR NOT x3
 *   auto result = solver.solve();
 *   if (result.isSat()) {
 *       auto model = result.model.value();
 *       int val = model.get(var);
 *   }
 */
class Solver {
public:
    /**
     * @brief Constructs a new SAT solver.
     */
    Solver() : solver_(nullptr, Deleter{}) {
        solver_.reset(sat_solver_new());
    }

    /**
     * @brief Constructs a solver from existing pointer (takes ownership).
     */
    explicit Solver(sat_solver* s) : solver_(s, Deleter{}) {}

    // No copying - each solver is unique
    Solver(const Solver&) = delete;
    Solver& operator=(const Solver&) = delete;

    // Move semantics
    Solver(Solver&&) noexcept = default;
    Solver& operator=(Solver&&) noexcept = default;

    ~Solver() = default;

    //========================================================================
    // Variable management
    //========================================================================

    /**
     * @brief Adds a new variable to the solver.
     * @return The index of the new variable (0-based).
     */
    int addVar() {
        return sat_solver_addvar(solver_.get());
    }

    /**
     * @brief Adds multiple new variables.
     * @param count Number of variables to add.
     * @return The index of the first new variable.
     */
    int addVars(int count) {
        int start = sat_solver_nvars(solver_.get());
        for (int i = 0; i < count; ++i) {
            sat_solver_addvar(solver_.get());
        }
        return start;
    }

    /**
     * @brief Sets the number of variables to a specific count.
     */
    void setNumVars(int n) {
        sat_solver_setnvars(solver_.get(), n);
    }

    /**
     * @brief Returns the number of variables in the solver.
     */
    int numVars() const {
        return sat_solver_nvars(solver_.get());
    }

    //========================================================================
    // Clause operations
    //========================================================================

    /**
     * @brief Adds a clause to the solver.
     *
     * Usage:
     *   solver.addClause({1, 2, -3});  // x1 OR x2 OR NOT x3
     *   solver.addClause({});          // Empty clause (UNSAT)
     *
     * @param lits Literals (positive = variable, negative = negated).
     * @return true if clause was added successfully.
     */
    bool addClause(const std::vector<int>& lits) {
        if (lits.empty()) {
            // Empty clause is always false - solver becomes unsatisfiable
            return sat_solver_addclause(solver_.get(), nullptr, nullptr) != 0;
        }
        return sat_solver_addclause(
            solver_.get(),
            const_cast<int*>(lits.data()),
            const_cast<int*>(lits.data() + lits.size())
        ) != 0;
    }

    /**
     * @brief Adds a clause from iterator range.
     */
    template <typename Iter>
    bool addClause(Iter begin, Iter end) {
        std::vector<int> lits(begin, end);
        return addClause(lits);
    }

    /**
     * @brief Convenience method to add a binary clause.
     */
    bool addClause(int lit1, int lit2) {
        int lits[2] = {lit1, lit2};
        return sat_solver_addclause(
            solver_.get(),
            lits,
            lits + 2
        ) != 0;
    }

    /**
     * @brief Adds a unit clause.
     */
    bool addUnit(int lit) {
        return sat_solver_addclause(solver_.get(), &lit, &lit + 1) != 0;
    }

    //========================================================================
    // Solving
    //========================================================================

    /**
     * @brief Solves the SAT problem with no assumptions.
     * @return Result indicating SAT/UNSAT/UNKNOWN.
     */
    Result solve() {
        int res = sat_solver_solve(solver_.get(), nullptr, nullptr, 0, 0, 0, 0);
        return convertResult(res);
    }

    /**
     * @brief Solves with assumptions.
     *
     * Usage:
     *   auto result = solver.solveWithAssumptions({1, -2, 3});
     *
     * @param assumptions Literals that must be true.
     * @return SolveResult with detailed outcome.
     */
    SolveResult solveWithAssumptions(const std::vector<int>& assumptions) {
        SolveResult result;

        int* assumpBegin = assumptions.empty() ? nullptr :
            const_cast<int*>(assumptions.data());
        int* assumpEnd = assumptions.empty() ? nullptr :
            const_cast<int*>(assumptions.data() + assumptions.size());

        int res = sat_solver_solve(
            solver_.get(),
            assumpBegin,
            assumpEnd,
            0, 0, 0, 0
        );

        result.result = convertResult(res);

        if (result.isSat()) {
            result.model = extractModel();
        } else if (result.isUnsat() && !assumptions.empty()) {
            result.conflict = extractConflict();
        }

        return result;
    }

    /**
     * @brief Solves with no assumptions, returns detailed result.
     */
    SolveResult solveDetailed() {
        return solveWithAssumptions({});
    }

    /**
     * @brief Solves with resource limits.
     *
     * @param conflictLimit Max conflicts before giving up.
     * @param implyLimit Max implications before giving up.
     * @return SolveResult with detailed outcome.
     */
    SolveResult solveWithLimits(ABC_INT64_T conflictLimit, ABC_INT64_T implyLimit = 0) {
        SolveResult result;

        sat_solver_set_resource_limits(solver_.get(), conflictLimit, implyLimit, 0, 0);

        int res = sat_solver_solve(solver_.get(), nullptr, nullptr, 0, 0, 0, 0);

        result.result = convertResult(res);

        if (result.isSat()) {
            result.model = extractModel();
        }

        return result;
    }

    /**
     * @brief Simplifies the solver's internal state.
     */
    bool simplify() {
        return sat_solver_simplify(solver_.get()) != 0;
    }

    /**
     * @brief Resets the solver to start fresh (preserving variables).
     */
    void reset() {
        sat_solver_restart(solver_.get());
    }

    /**
     * @brief Rolls back to the state before the last solve.
     */
    void rollback() {
        sat_solver_rollback(solver_.get());
    }

    //========================================================================
    // Assumption stack (push/pop)
    //========================================================================

    /**
     * @brief Pushes an assumption onto the stack.
     */
    void push(int lit) {
        sat_solver_push(solver_.get(), lit);
    }

    /**
     * @brief Pops the last assumption from the stack.
     */
    void pop() {
        sat_solver_pop(solver_.get());
    }

    /**
     * @brief Clears all assumptions.
     */
    void clearAssumptions() {
        while (sat_solver_count_assigned(solver_.get()) > numVars()) {
            pop();
        }
    }

    //========================================================================
    // Model access
    //========================================================================

    /**
     * @brief Gets the value of a variable in the model.
     *
     * Only valid after a SAT result.
     */
    int getValue(int var) const {
        return sat_solver_get_var_value(solver_.get(), var);
    }

    /**
     * @brief Returns the full model as a vector.
     */
    Model getModel() const {
        int nVars = sat_solver_nvars(solver_.get());
        Model model(nVars);
        for (int i = 0; i < nVars; ++i) {
            model.set(i, sat_solver_get_var_value(solver_.get(), i));
        }
        return model;
    }

    /**
     * @brief Returns the number of conflicts since last solve.
     */
    ABC_INT64_T numConflicts() const {
        return sat_solver_nconflicts(solver_.get());
    }

    /**
     * @brief Returns estimated memory usage in bytes.
     */
    double memoryUsage() const {
        return sat_solver_memory(solver_.get());
    }

    //========================================================================
    // Statistics
    //========================================================================

    /**
     * @brief Returns the number of clauses.
     */
    int numClauses() const {
        return sat_solver_nclauses(solver_.get());
    }

    /**
     * @brief Returns the number of learned clauses.
     */
    int numLearned() const {
        return sat_solver_nclauses(solver_.get());
    }

    //========================================================================
    // Solver state
    //========================================================================

    /**
     * @brief Checks if the solver is in a consistent state.
     */
    bool isHealthy() const {
        return solver_ != nullptr;
    }

    /**
     * @brief Returns the raw pointer (for C compatibility).
     */
    sat_solver* get() { return solver_.get(); }
    const sat_solver* get() const { return solver_.get(); }

    /**
     * @brief Releases ownership of the underlying solver.
     */
    sat_solver* release() {
        return solver_.release();
    }

    //========================================================================
    // File operations
    //========================================================================

    /**
     * @brief Writes the problem to a DIMACS file.
     */
    void writeDimacs(const std::string& filename) {
        Sat_SolverWriteDimacs(solver_.get(), const_cast<char*>(filename.c_str()),
                              nullptr, nullptr, 0);
    }

    /**
     * @brief Prints solver statistics.
     */
    void printStats(FILE* fp = stdout) const {
        Sat_SolverPrintStats(fp, solver_.get());
    }

private:
    // RAII deleter for sat_solver
    struct Deleter {
        void operator()(sat_solver* s) const {
            if (s) sat_solver_delete(s);
        }
    };

    std::unique_ptr<sat_solver, Deleter> solver_;

    Result convertResult(int res) const {
        // sat_solver_solve returns: 1 = SAT, 0 = UNSAT
        if (res == 1) return Result::SAT;
        if (res == 0) return Result::UNSAT;
        return Result::UNKNOWN;
    }

    Model extractModel() const {
        int nVars = sat_solver_nvars(solver_.get());
        Model model(nVars);
        for (int i = 0; i < nVars; ++i) {
            model.set(i, sat_solver_get_var_value(solver_.get(), i));
        }
        return model;
    }

    std::vector<int> extractConflict() const {
        std::vector<int> conflict;
        int* pArray = nullptr;
        int size = sat_solver_final(solver_.get(), &pArray);
        if (pArray && size > 0) {
            conflict.assign(pArray, pArray + size);
        }
        return conflict;
    }
};

//============================================================================
// Solver factory with options
//============================================================================

/**
 * @brief Creates a configured SAT solver.
 *
 * Usage:
 *   auto solver = SolverFactory::create();
 *   auto solverWithSeed = SolverFactory::createWithSeed(0.5);
 */
class SolverFactory {
public:
    /**
     * @brief Creates a default SAT solver.
     */
    static std::unique_ptr<Solver> create() {
        return std::make_unique<Solver>();
    }

    /**
     * @brief Creates a SAT solver with a specific random seed.
     */
    static std::unique_ptr<Solver> createWithSeed(double seed) {
        sat_solver* raw = zsat_solver_new_seed(seed);
        if (!raw) return nullptr;
        return std::make_unique<Solver>(raw);
    }
};

//============================================================================
// Optional result type for optional SAT operations
//============================================================================

/**
 * @brief Optional result that can represent failure.
 *
 * Usage:
 *   OptionalSolveResult result = trySolveWithTimeout(solver, 1000);
 *   if (result.has_value()) {
 *       if (result->isSat()) { ... }
 *   } else {
 *       // Solve timed out
 *   }
 */
using OptionalSolveResult = std::optional<SolveResult>;

//============================================================================
// Literal utilities
//============================================================================

/**
 * @brief Type-safe literal operations.
 */
struct Literals {
    /**
     * @brief Creates a positive literal for variable.
     */
    static int makePositive(int var) { return var; }

    /**
     * @brief Creates a negative (negated) literal for variable.
     */
    static int makeNegative(int var) { return ~var; }

    /**
     * @brief Creates a literal with specified sign.
     */
    static int make(int var, bool isNegated) {
        return isNegated ? ~var : var;
    }

    /**
     * @brief Returns the variable part of a literal.
     */
    static int var(int lit) { return lit < 0 ? ~lit : lit; }

    /**
     * @brief Returns true if literal is negated.
     */
    static bool isNegated(int lit) { return lit < 0; }

    /**
     * @brief Negates a literal.
     */
    static int negate(int lit) { return ~lit; }

    /**
     * @brief Returns the complement of a literal.
     */
    static int complement(int lit) { return ~lit; }
};

//============================================================================
// Variant type for SAT objects
//============================================================================

/**
 * @brief Type-safe variant for representing different SAT objects.
 */
using SatObject = std::variant<
    int,              // Literal
    std::vector<int>  // Clause
>;

/**
 * @brief Visitor to check if a SatObject is a clause.
 */
struct IsClauseVisitor {
    bool operator()(int) const { return false; }
    bool operator()(const std::vector<int>&) const { return true; }
};

/**
 * @brief Visitor to check if a SatObject is a literal.
 */
struct IsLiteralVisitor {
    bool operator()(int) const { return true; }
    bool operator()(const std::vector<int>&) const { return false; }
};

} // namespace sat
} // namespace abc

#endif // __cplusplus

#endif // ABC__sat__sat_adapters_h