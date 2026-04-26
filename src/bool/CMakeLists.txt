# Bool module CMakeLists.txt

#------------------------------------------------------------------------------
# Bool/Dec (decomposition)
#------------------------------------------------------------------------------
abc_add_library(abc_bool_dec OBJECT
    SOURCES
    src/bool/dec/decApi.c
    src/bool/dec/decBench.c
    src/bool/dec/decClique.c
    src/bool/dec/decCreate.c
    src/bool/dec/decColor.c
    src/bool/dec/decConv.c
    src/bool/dec/decCut.c
    src/bool/dec/decDump.c
    src/bool/dec/decFill.c
    src/bool/dec/decFlow.c
    src/bool/dec/decGen.c
    src/bool/dec/decGraph.c
    src/bool/dec/decHash.c
    src/bool/dec/decHier.c
    src/bool/dec/decIsop.c
    src/bool/dec/decLib.c
    src/bool/dec/decMan.c
    src/bool/dec/decMerge.c
    src/bool/dec/decNtb.c
    src/bool/dec/decPerm.c
    src/bool/dec/decPort.c
    src/bool/dec/decPrint.c
    src/bool/dec/decRain.c
    src/bool/dec/decReconv.c
    src/bool/dec/decReduce.c
    src/bool/dec/decSat.c
    src/bool/dec/decStr.c
    src/bool/dec/decSuper.c
    src/bool/dec/decTim.c
    src/bool/dec/decUtil.c
    src/bool/dec/decWin.c
)

#------------------------------------------------------------------------------
# Bool/Deco (decomposition optimization)
#------------------------------------------------------------------------------
abc_add_library(abc_bool_deco OBJECT
    SOURCES
    src/bool/deco/decoApi.c
    src/bool/deco/decoChord.c
    src/bool/deco/decoCut.c
    src/bool/deco/decoDsd.c
    src/bool/deco/decoGen.c
    src/bool/deco/decoInt.h
    src/bool/deco/decoMan.c
    src/bool/deco/decoMatch.c
    src/bool/deco/decoNtb.c
    src/bool/deco/decoPar.c
    src/bool/deco/decoPart.c
    src/bool/deco/decoPerm.c
    src/bool/deco/decoPort.c
    src/bool/deco/decoPrint.c
    src/bool/deco/decoRead.c
    src/bool/deco/decoShare.c
    src/bool/deco/decoSignal.c
    src/bool/deco/decoSim.c
    src/bool/deco/decoTruth.c
    src/bool/deco/decoUtil.c
)

#------------------------------------------------------------------------------
# Bool/BDC (Boolean difference circuit)
#------------------------------------------------------------------------------
abc_add_library(abc_bool_bdc OBJECT
    SOURCES
    src/bool/bdc/bdcApi.c
    src/bool/bdc/bdcDca.c
    src/bool/bdc/bdcInt.h
    src/bool/bdc/bdcIsop.c
    src/bool/bdc/bdcMan.c
    src/bool/bdc/bdcSat.c
    src/bool/bdc/bdcSeq.c
    src/bool/bdc/bdcTime.c
    src/bool/bdc/bdcUtil.c
)

#------------------------------------------------------------------------------
# Bool/Kit (Boolean kit)
#------------------------------------------------------------------------------
abc_add_library(abc_bool_kit OBJECT
    SOURCES
    src/bool/kit/kitApi.c
    src/bool/kit/kitDelay.c
    src/bool/kit/kitDfs.c
    src/bool/kit/kitEsop.c
    src/bool/kit/kitExtract.c
    src/bool/kit/kitInt.h
    src/bool/kit/kitLib.c
    src/bool/kit/kitMerge.c
    src/bool/kit/kitNode.c
    src/bool/kit/kitShow.c
    src/bool/kit/kitSim.c
    src/bool/kit/kitSop.c
    src/bool/kit/kitStr.c
    src/bool/kit/kitTable.c
    src/bool/kit/kitTruth.c
    src/bool/kit/kitUtil.c
)

#------------------------------------------------------------------------------
# Bool/Lucky
#------------------------------------------------------------------------------
abc_add_library(abc_bool_lucky OBJECT
    SOURCES
    src/bool/lucky/lucky.c
)

#------------------------------------------------------------------------------
# Bool/RSB (Recursive shaving bundle)
#------------------------------------------------------------------------------
abc_add_library(abc_bool_rsb OBJECT
    SOURCES
    src/bool/rsb/rsbAbc.c
    src/bool/rsb/rsbApi.c
    src/bool/rsb/rsbCut.c
    src/bool/rsb/rsbDfs.c
    src/bool/rsb/rsbEval.c
    src/bool/rsb/rsbInt.h
    src/bool/rsb/rsbMan.c
    src/bool/rsb/rsbMatch.c
    src/bool/rsb/rsbPrint.c
    src/bool/rsb/rsbProb.c
    src/bool/rsb/rsbRead.c
    src/bool/rsb/rsbReduce.c
    src/bool/rsb/rsbSat.c
    src/bool/rsb/rsbSim.c
    src/bool/rsb/rsbSplit.c
    src/bool/rsb/rsbSupp.c
    src/bool/rsb/rsbUtil.c
    src/bool/rsb/rsbWin.c
)

#------------------------------------------------------------------------------
# Bool/RPO (Recursive post-optimization)
#------------------------------------------------------------------------------
abc_add_library(abc_bool_rpo OBJECT
    SOURCES
    src/bool/rpo/rpo.c
        src/bool/rpo/rpoCore.c
        src/bool/rpo/rpoDau.c
        src/bool/rpo/rpoInt.c
        src/bool/rpo/rpoMan.c
        src/bool/rpo/rpoNtb.c
        src/bool/rpo/rpoPrint.c
        src/bool/rpo/rpoReconv.c
        src/bool/rpo/rpoSat.c
        src/bool/rpo/rpoSim.c
        src/bool/rpo/rpoUtil.c
)

#------------------------------------------------------------------------------
# Combine all Bool submodules
#------------------------------------------------------------------------------
add_library(abc_bool OBJECT)
target_sources(abc_bool PRIVATE
    $<TARGET_OBJECTS:abc_bool_dec>
    $<TARGET_OBJECTS:abc_bool_deco>
    $<TARGET_OBJECTS:abc_bool_bdc>
    $<TARGET_OBJECTS:abc_bool_kit>
    $<TARGET_OBJECTS:abc_bool_lucky>
    $<TARGET_OBJECTS:abc_bool_rsb>
    $<TARGET_OBJECTS:abc_bool_rpo>
)
