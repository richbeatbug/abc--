# SAT module CMakeLists.txt

#------------------------------------------------------------------------------
# SAT/BSAT (Minisat-based)
#------------------------------------------------------------------------------
abc_add_library(abc_sat_bsat OBJECT
    SOURCES
    src/sat/bsat/satMem.c
    src/sat/bsat/satInter.c
    src/sat/bsat/satInterA.c
    src/sat/bsat/satInterB.c
    src/sat/bsat/satInterP.c
    src/sat/bsat/satProof.c
    src/sat/bsat/satSolver.c
    src/sat/bsat/satSolver2.c
    src/sat/bsat/satSolver2i.c
    src/sat/bsat/satSolver3.c
    src/sat/bsat/satStore.c
    src/sat/bsat/satTrace.c
    src/sat/bsat/satTruth.c
    src/sat/bsat/satUtil.c
)

#------------------------------------------------------------------------------
# SAT/BSAT2 (Modern minisat with proof tracing)
#------------------------------------------------------------------------------
abc_add_library(abc_sat_bsat2 OBJECT
    SOURCES
    src/sat/bsat2/AbcApi.cpp
    src/sat/bsat2/Options.cpp
    src/sat/bsat2/SimpSolver.cpp
    src/sat/bsat2/Solver.cpp
    src/sat/bsat2/System.cpp
)

#------------------------------------------------------------------------------
# SAT/Glucose
#------------------------------------------------------------------------------
abc_add_library(abc_sat_glucose OBJECT
    SOURCES
    src/sat/glucose/ClauseHeap.cpp
    src/sat/glucose/SimpMain.cpp
    src/sat/glucose/Stats.cpp
    src/sat/glucose/System.cpp
)

#------------------------------------------------------------------------------
# SAT/Glucose2
#------------------------------------------------------------------------------
abc_add_library(abc_sat_glucose2 OBJECT
    SOURCES
    src/sat/glucose2/AbcApi.cpp
    src/sat/glucose2/Options.cpp
    src/sat/glucose2/SimpSolver.cpp
    src/sat/glucose2/Solver.cpp
    src/sat/glucose2/System.cpp
)

#------------------------------------------------------------------------------
# SAT/Cadical
#------------------------------------------------------------------------------
abc_add_library(abc_sat_cadical OBJECT
    SOURCES
    src/sat/cadical/src/api.cpp
    src/sat/cadical/src/architecture.cpp
    src/sat/cadical/src/assume.cpp
    src/sat/cadical/src/backtrack.cpp
    src/sat/cadical/src/clause.cpp
    src/sat/cadical/src/collect.cpp
    src/sat/cadical/src/complement.cpp
    src/sat/cadical/src/conflict.cpp
    src/sat/cadical/src/decide.cpp
    src/sat/cadical/src/extend.cpp
    src/sat/cadical/src/flags.cpp
    src/sat/cadical/src/format.cpp
    src/sat/cadical/src/garbage.cpp
    src/sat/cadical/src/internal.cpp
    src/sat/cadical/src/lookahead.cpp
    src/sat/cadical/src/message.cpp
    src/sat/cadical/src/occur.cpp
    src/sat/cadical/src/options.cpp
    src/sat/cadical/src/phases.cpp
    src/sat/cadical/src/profiler.cpp
    src/sat/cadical/src/program.cpp
    src/sat/cadical/src/propagate.cpp
    src/sat/cadical/src/reason.cpp
    src/sat/cadical/src/reduce.cpp
    src/sat/cadical/src/reinitialise.cpp
    src/sat/cadical/src/report.cpp
    src/sat/cadical/src/resume.cpp
    src/sat/cadical/src/search.cpp
    src/sat/cadical/src/simplify.cpp
    src/sat/cadical/src/subsume.cpp
    src/sat/cadical/src/ternary.cpp
    src/sat/cadical/src/trace.cpp
    src/sat/cadical/src/vars.cpp
    src/sat/cadical/src/version.cpp
)

#------------------------------------------------------------------------------
# SAT/Kissat
#------------------------------------------------------------------------------
abc_add_library(abc_sat_kissat OBJECT
    SOURCES
    src/sat/kissat/src/allocate.cpp
    src/sat/kissat/src/analyze.cpp
    src/sat/kissat/src/assign.cpp
    src/sat/kissat/src/backtrack.cpp
    src/sat/kissat/src/boost.cpp
    src/sat/kissat/src/chrono.cpp
    src/sat/kissat/src/clause.cpp
    src/sat/kissat/src/collect.cpp
    src/sat/kissat/src/conflict.cpp
    src/sat/kissat/src/decide.cpp
    src/sat/kissat/src/duplicates.cpp
    src/sat/kissat/src/elastic.cpp
    src/sat/kissat/src/embed.cpp
    src/sat/kissat/src/error.cpp
    src/sat/kissat/src/export.cpp
    src/sat/kissat/src/finite.cpp
    src/sat/kissat/src/format.cpp
    src/sat/kissat/src/garbage.cpp
    src/sat/kissat/src/harden.cpp
    src/sat/kissat/src/hash.cpp
    src/sat/kissat/src/heuristic.cpp
    src/sat/kissat/src/import.cpp
    src/sat/kissat/src/init.cpp
    src/sat/kissat/src/instrument.cpp
    src/sat/kissat/src/learn.cpp
    src/sat/kissat/src/link.cpp
    src/sat/kissat/src/literal.cpp
    src/sat/kissat/src/lookup.cpp
    src/sat/kissat/src/main.cpp
    src/sat/kissat/src/parse.cpp
    src/sat/kissat/src/print.cpp
    src/sat/kissat/src/probe.cpp
    src/sat/kissat/src/proof.cpp
    src/sat/kissat/src/reap.cpp
    src/sat/kissat/src/rebuild.cpp
    src/sat/kissat/src/reduce.cpp
    src/sat/kissat/src/relax.cpp
    src/sat/kissat/src/report.cpp
    src/sat/kissat/src/reserve.cpp
    src/sat/kissat/src/schedule.cpp
    src/sat/kissat/src/search.cpp
    src/sat/kissat/src/setup.cpp
    src/sat/kissat/src/simplify.cpp
    src/sat/kissat/src/stats.cpp
    src/sat/kissat/src/stack.cpp
    src/sat/kissat/src/sweep.cpp
    src/sat/kissat/src/terminate.cpp
    src/sat/kissat/src/trail.cpp
    src/sat/kissat/src/transform.cpp
    src/sat/kissat/src/value.cpp
    src/sat/kissat/src/vectors.cpp
)

#------------------------------------------------------------------------------
# SAT/Satoko
#------------------------------------------------------------------------------
abc_add_library(abc_sat_satoko OBJECT
    SOURCES
    src/sat/satoko/St祺.cpp
    src/sat/satoko/abccomponent.cpp
    src/sat/satoko/alive.cpp
    src/sat/satoko/bidir.cpp
    src/sat/satoko/decoder.cpp
    src/sat/satoko/delegate.cpp
    src/sat/satoko/encoder.cpp
    src/sat/satoko/equivalence.cpp
    src/sat/satoko/exp.cpp
    src/sat/satoko/fla.cpp
    src/sat/satoko/func.cpp
    src/sat/satoko/generator.cpp
    src/sat/satoko/graph.cpp
    src/sat/satoko/ind.cpp
    src/sat/satoko/interface.cpp
    src/sat/satoko/kit.cpp
    src/sat/satoko/literal.cpp
    src/sat/satoko/mem.cpp
    src/sat/satoko/options.cpp
    src/sat/satoko/paramblock.cpp
    src/sat/satoko/parser.cpp
    src/sat/satoko/part.cpp
    src/sat/satoko/p溜r.cpp
    src/sat/satoko/random.cpp
    src/sat/satoko/range.cpp
    src/sat/satoko/satoko.cpp
    src/sat/satoko/scope.cpp
    src/sat/satoko/sha.cpp
    src/sat/satoko/solver.cpp
    src/sat/satoko/stack.cpp
    src/sat/satoko/store.cpp
    src/sat/satoko/str.cpp
    src/sat/satoko/struct.cpp
    src/sat/satoko/tracer.cpp
    src/sat/satoko/trie.cpp
    src/sat/satoko/type.cpp
    src/sat/satoko/util.cpp
    src/sat/satoko/vars.cpp
    src/sat/satoko/version.cpp
    src/sat/satoko/vlog.cpp
)

#------------------------------------------------------------------------------
# SAT/Other SAT solvers
#------------------------------------------------------------------------------
abc_add_library(abc_sat_csat OBJECT
    SOURCES
    src/sat/csat/csatAbs.c
    src/sat/csat/csatCore.c
    src/sat/csat/csatCubes.c
    src/sat/csat/csatDrup.c
    src/sat/csat/csatFuns.c
    src/sat/csat/csatMan.c
    src/sat/csat/csatPar.c
    src/sat/csat/csatProof.c
    src/sat/csat/csatSec.c
    src/sat/csat/csatSimple.c
    src/sat/csat/csatSolve.c
    src/sat/csat/csatTran.c
)

abc_add_library(abc_sat_msat OBJECT
    SOURCES
    src/sat/msat/msat_api.c
    src/sat/msat/msat_config.c
    src/sat/msat/msat_core.c
    src/sat/msat/msat_data.c
    src/sat/msat/msat_disk.c
    src/sat/msat/msat_dual.c
    src/sat/msat/msat_global.c
    src/sat/msat/msat_int.h
    src/sat/msat/msat_options.c
    src/sat/msat/msat_point.c
    src/sat/msat/msat_proof.c
    src/sat/msat/msat_qfun.c
    src/sat/msat/msat_qnum.c
    src/sat/msat/msat_queue.c
    src/sat/msat/msat_random.c
    src/sat/msat/msat_solver.c
    src/sat/msat/msat_sort.c
    src/sat/msat/msat_term.c
    src/sat/msat/msat_time.c
    src/sat/msat/msat_uMathSAT.c
    src/sat/msat/msat_vec.c
)

abc_add_library(abc_sat_xsat OBJECT
    SOURCES
    src/sat/xsat/xsat.c
)

abc_add_library(abc_sat_cnf OBJECT
    SOURCES
    src/sat/cnf/cnf Eccles.c
    src/sat/cnf/cnfDumper.c
    src/sat/cnf/cnfFance.c
    src/sat/cnf/cnfFill.c
    src/sat/cnf/cnfMerge.c
    src/sat/cnf/cnfRead.c
    src/sat/cnf/cnfUtils.c
)

abc_add_library(abc_sat_bmc OBJECT
    SOURCES
    src/sat/bmc/bmcAbs.c
    src/sat/bmc/bmcAlive.c
    src/sat/bmc/bmcClean.c
    src/sat/bmc/bmcMaj.c
    src/sat/bmc/bmcStr.c
    src/sat/bmc/bmcTable.c
    src/sat/bmc/bmcUtils.c
)

abc_add_library(abc_sat_psat OBJECT
    SOURCES
    src/sat/psat/psatAbs.c
    src/sat/psat/psatApi.c
    src/sat/psat/psatCore.c
    src/sat/psat/psatDprio.c
    src/sat/psat/psatFlow.c
    src/sat/psat/psatMan.c
    src/sat/psat/psatSat.c
    src/sat/psat/psatSec.c
    src/sat/psat/psatSolve.c
    src/sat/psat/psatUtil.c
)

#------------------------------------------------------------------------------
# Combine all SAT submodules
#------------------------------------------------------------------------------
add_library(abc_sat OBJECT)
target_sources(abc_sat PRIVATE
    $<TARGET_OBJECTS:abc_sat_bsat>
    $<TARGET_OBJECTS:abc_sat_bsat2>
    $<TARGET_OBJECTS:abc_sat_glucose>
    $<TARGET_OBJECTS:abc_sat_glucose2>
    $<TARGET_OBJECTS:abc_sat_cadical>
    $<TARGET_OBJECTS:abc_sat_kissat>
    $<TARGET_OBJECTS:abc_sat_satoko>
    $<TARGET_OBJECTS:abc_sat_csat>
    $<TARGET_OBJECTS:abc_sat_msat>
    $<TARGET_OBJECTS:abc_sat_xsat>
    $<TARGET_OBJECTS:abc_sat_cnf>
    $<TARGET_OBJECTS:abc_sat_bmc>
    $<TARGET_OBJECTS:abc_sat_psat>
)
