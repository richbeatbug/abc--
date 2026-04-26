#include "gtest/gtest.h"

#include "sat/sat_adapters.h"

using namespace abc;
using namespace abc::sat;

TEST(SatModernTest, SolverCreateAndDestroy) {
    Solver solver;
    EXPECT_TRUE(solver.isHealthy());
}

TEST(SatModernTest, AddVariables) {
    Solver solver;

    int v0 = solver.addVar();
    int v1 = solver.addVar();
    int v2 = solver.addVar();

    EXPECT_EQ(v0, 0);
    EXPECT_EQ(v1, 1);
    EXPECT_EQ(v2, 2);
    EXPECT_EQ(solver.numVars(), 3);
}

TEST(SatModernTest, AddMultipleVariables) {
    Solver solver;

    int start = solver.addVars(5);
    EXPECT_EQ(start, 0);
    EXPECT_EQ(solver.numVars(), 5);

    int start2 = solver.addVars(3);
    EXPECT_EQ(start2, 5);
    EXPECT_EQ(solver.numVars(), 8);
}

TEST(SatModernTest, AddClauses) {
    Solver solver;

    solver.addVar();  // v0
    solver.addVar();  // v1
    solver.addVar();  // v2

    // Add a clause (v0 OR v1)
    EXPECT_TRUE(solver.addClause({0, 1}));

    // Add a binary clause
    EXPECT_TRUE(solver.addClause(0, ~0));  // v0 OR NOT v0

    // Add a unit clause
    EXPECT_TRUE(solver.addUnit(2));

    EXPECT_GE(solver.numClauses(), 2);
}

TEST(SatModernTest, SolveSimple) {
    Solver solver;

    solver.addVar();  // v0
    solver.addVar();  // v1

    // v0 OR v1
    solver.addClause({0, 1});

    Result res = solver.solve();
    EXPECT_EQ(res, Result::SAT);
}

TEST(SatModernTest, SolveUnsatisfiable) {
    Solver solver;

    solver.addVar();  // v0

    // Add v0
    solver.addUnit(0);
    // Add NOT v0
    solver.addUnit(~0);

    Result res = solver.solve();
    EXPECT_EQ(res, Result::UNSAT);
}

TEST(SatModernTest, SolveWithAssumptions) {
    Solver solver;

    solver.addVar();  // v0
    solver.addVar();  // v1

    // v0 OR v1
    solver.addClause({0, 1});
    // NOT v0 OR NOT v1
    solver.addClause({~0, ~1});

    // With assumption v0 = true, only v1 must be false
    auto result = solver.solveWithAssumptions({0});
    EXPECT_EQ(result.result, Result::SAT);
    ASSERT_TRUE(result.hasModel());
    EXPECT_EQ(result.model->get(1), 0);  // v1 is false
}

TEST(SatModernTest, SolveDetailed) {
    Solver solver;

    solver.addVar();
    solver.addVar();

    solver.addClause({0, 1});

    auto result = solver.solveDetailed();
    EXPECT_EQ(result.result, Result::SAT);
    EXPECT_TRUE(result.hasModel());
    EXPECT_TRUE(result.isSat());
    EXPECT_FALSE(result.isUnsat());
    EXPECT_FALSE(result.isUnknown());
}

TEST(SatModernTest, ModelAccess) {
    Solver solver;

    solver.addVar();  // 0
    solver.addVar();  // 1

    solver.addClause({0, 1});

    auto result = solver.solve();
    ASSERT_EQ(result, Result::SAT);

    Model model = solver.getModel();
    EXPECT_EQ(model.numVars(), 2);
    // At least one of v0, v1 must be true
    EXPECT_TRUE(model.get(0) == 1 || model.get(1) == 1);
}

TEST(SatModernTest, ModelLiteral) {
    Solver solver;

    solver.addVar();
    solver.addVar();
    solver.addClause({0, 1});

    auto result = solver.solve();
    ASSERT_EQ(result, Result::SAT);

    Model model = solver.getModel();
    int lit0 = model.literal(0);
    int lit1 = model.literal(1);

    // Literals should have proper form
    EXPECT_TRUE(lit0 >= 0);
    EXPECT_TRUE(lit1 >= 0);
}

TEST(SatModernTest, PushPopAssumptions) {
    Solver solver;

    solver.addVar();  // 0

    // Add clause v0
    solver.addUnit(0);

    // Solve with assumption v0 (should be SAT)
    solver.push(0);
    Result res1 = solver.solve();
    EXPECT_EQ(res1, Result::SAT);

    // Pop and solve with NOT v0 (should be UNSAT)
    solver.pop();
    solver.push(~0);
    Result res2 = solver.solve();
    EXPECT_EQ(res2, Result::UNSAT);
}

TEST(SatModernTest, ResetSolver) {
    Solver solver;

    solver.addVar();
    solver.addVar();
    solver.addClause({0, 1});

    auto result1 = solver.solve();
    EXPECT_EQ(result1, Result::SAT);

    solver.reset();

    solver.addVar();
    solver.addUnit(0);
    solver.addUnit(~0);

    auto result2 = solver.solve();
    EXPECT_EQ(result2, Result::UNSAT);
}

TEST(SatModernTest, LiteralsUtility) {
    EXPECT_EQ(Literals::makePositive(5), 5);
    EXPECT_EQ(Literals::makeNegative(5), ~5);
    EXPECT_EQ(Literals::make(5, true), ~5);
    EXPECT_EQ(Literals::make(5, false), 5);

    EXPECT_EQ(Literals::var(5), 5);
    EXPECT_EQ(Literals::var(~5), 5);

    EXPECT_TRUE(Literals::isNegated(~5));
    EXPECT_FALSE(Literals::isNegated(5));

    EXPECT_EQ(Literals::negate(5), ~5);
    EXPECT_EQ(Literals::negate(~5), 5);

    EXPECT_EQ(Literals::complement(5), ~5);
}

TEST(SatModernTest, SatObjectVariant) {
    SatObject literal = 5;
    SatObject clause = std::vector<int>{1, 2, 3};

    EXPECT_TRUE(std::visit(IsLiteralVisitor{}, literal));
    EXPECT_FALSE(std::visit(IsLiteralVisitor{}, clause));

    EXPECT_FALSE(std::visit(IsClauseVisitor{}, literal));
    EXPECT_TRUE(std::visit(IsClauseVisitor{}, clause));
}

TEST(SatModernTest, SolverMemoryUsage) {
    Solver solver;

    for (int i = 0; i < 10; i++) {
        solver.addVar();
    }

    for (int i = 0; i < 5; i++) {
        solver.addClause({i, i + 5});
    }

    double mem = solver.memoryUsage();
    EXPECT_GE(mem, 0.0);

    ABC_INT64_T conflicts = solver.numConflicts();
    EXPECT_GE(conflicts, 0);
}

TEST(SatModernTest, SolverFactory) {
    auto solver1 = SolverFactory::create();
    EXPECT_TRUE(solver1 != nullptr);

    auto solver2 = SolverFactory::createWithSeed(0.5);
    EXPECT_TRUE(solver2 != nullptr);
}

TEST(SatModernTest, OptionalSolveResult) {
    Solver solver;
    solver.addVar();
    solver.addClause({0});

    OptionalSolveResult optResult = solver.solveDetailed();

    ASSERT_TRUE(optResult.has_value());
    EXPECT_TRUE(optResult->isSat());
}