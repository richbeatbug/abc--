/**
 * @file example_sat_solver.cpp
 * @brief Example demonstrating SAT solver modern C++ usage.
 *
 * This example shows how to use the type-safe SAT solver wrapper
 * with RAII semantics and STL-compatible interface.
 */

#include <iostream>
#include <vector>
#include "sat/sat_adapters.h"

using namespace abc;
using namespace abc::sat;

int main() {
    std::cout << "=== SAT Solver Basic Example ===" << std::endl;

    // Create a SAT solver with RAII semantics
    std::cout << "Creating SAT solver..." << std::endl;
    try {
        Solver solver;
        std::cout << "Solver created successfully" << std::endl;

        // Add variables
        std::cout << "\nAdding variables..." << std::endl;
        int varA = solver.addVar();  // x0
        int varB = solver.addVar();  // x1
        int varC = solver.addVar();  // x2

        std::cout << "Variable indices: A=" << varA << ", B=" << varB << ", C=" << varC << std::endl;
        std::cout << "Total variables: " << solver.numVars() << std::endl;

        // Add clauses: (A OR B OR NOT C)
        std::cout << "\nAdding clauses..." << std::endl;

        // Clause 1: A OR B (binary clause)
        solver.addClause(varA, varB);
        std::cout << "Added: A OR B" << std::endl;

        // Clause 2: NOT A OR NOT B (at least one is false)
        solver.addClause(Literals::negate(varA), Literals::negate(varB));
        std::cout << "Added: NOT A OR NOT B" << std::endl;

        // Clause 3: C (unit clause)
        solver.addUnit(varC);
        std::cout << "Added: C" << std::endl;

        // Clause 4: NOT A OR C OR B
        solver.addClause({Literals::negate(varA), varC, varB});
        std::cout << "Added: NOT A OR C OR B" << std::endl;

        std::cout << "Total clauses: " << solver.numClauses() << std::endl;

        // Solve
        std::cout << "\nSolving..." << std::endl;
        auto result = solver.solveDetailed();

        if (result.isSat()) {
            std::cout << "Result: SATISFIABLE" << std::endl;

            if (result.hasModel()) {
                const auto& model = result.model.value();
                std::cout << "Model:" << std::endl;
                std::cout << "  A = " << model.get(varA) << std::endl;
                std::cout << "  B = " << model.get(varB) << std::endl;
                std::cout << "  C = " << model.get(varC) << std::endl;
            }
        } else if (result.isUnsat()) {
            std::cout << "Result: UNSATISFIABLE" << std::endl;
        } else {
            std::cout << "Result: UNKNOWN" << std::endl;
        }

        // Example 2: Simple contradiction
        std::cout << "\n--- Testing contradiction ---" << std::endl;
        solver.reset();
        solver.addVar();  // x0
        solver.addVar();  // x1

        // Add: x0 AND NOT x0 (always unsatisfiable)
        solver.addClause({0, 1});      // x0 OR x1
        solver.addClause({0, ~0});     // x0 OR NOT x0 (redundant but shows API)
        // Actually let's make a proper unsatisfiable formula:
        // x AND NOT x for the same variable

        solver.addClause({0});         // x0
        solver.addClause({~0});       // NOT x0

        auto result2 = solver.solve();
        std::cout << "x AND NOT x: " << (result2 == Result::UNSAT ? "UNSAT" : "not UNSAT") << std::endl;

        // Example 3: Using assumptions
        std::cout << "\n--- Testing assumptions ---" << std::endl;
        solver.reset();
        solver.addVar();  // 0
        solver.addVar();  // 1
        solver.addVar();  // 2

        // (A OR B)
        solver.addClause({0, 1});
        // (NOT A OR NOT B)
        solver.addClause({~0, ~1});
        // (A OR NOT B OR C)
        solver.addClause({0, ~1, 2});

        // Solve with assumption A = true (literal 0)
        auto result3 = solver.solveWithAssumptions({0});
        std::cout << "With assumption A=true: ";
        if (result3.isSat()) {
            std::cout << "SAT, B=" << result3.model->get(1) << std::endl;
        } else if (result3.isUnsat()) {
            std::cout << "UNSAT" << std::endl;
        } else {
            std::cout << "UNKNOWN" << std::endl;
        }

        // Example 4: Using Literals utility
        std::cout << "\n--- Testing Literals utility ---" << std::endl;
        int posLit = Literals::makePositive(5);
        int negLit = Literals::makeNegative(5);
        int mkLit = Literals::make(5, true);  // negated

        std::cout << "Positive literal of 5: " << posLit << std::endl;
        std::cout << "Negative literal of 5: " << negLit << " (should be " << (~5) << ")" << std::endl;
        std::cout << "Made literal (5, negated): " << mkLit << std::endl;
        std::cout << "Variable of " << negLit << ": " << Literals::var(negLit) << std::endl;
        std::cout << "Is " << negLit << " negated: " << Literals::isNegated(negLit) << std::endl;
        std::cout << "Negate " << posLit << ": " << Literals::negate(posLit) << std::endl;

        // Example 5: Using variant type
        std::cout << "\n--- Testing SatObject variant ---" << std::endl;
        SatObject obj1 = 5;  // Literal
        SatObject obj2 = std::vector<int>{1, 2, 3};  // Clause

        std::cout << "obj1 is " << (std::visit(IsLiteralVisitor{}, obj1) ? "literal" : "clause") << std::endl;
        std::cout << "obj2 is " << (std::visit(IsClauseVisitor{}, obj2) ? "clause" : "literal") << std::endl;

        std::cout << "\n=== Example completed successfully ===" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}