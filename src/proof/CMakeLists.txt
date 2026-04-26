# Proof module CMakeLists.txt

#------------------------------------------------------------------------------
# Proof/Fraig
#------------------------------------------------------------------------------
abc_add_library(abc_proof_fraig OBJECT
    SOURCES
    src/proof/fraig/fraigApi.c
    src/proof/fraig/fraigBalance.c
    src/proof/fraig/fraigCand.c
    src/proof/fraig/fraigCheck.c
    src/proof/fraig/fraigChoice.c
    src/proof/fraig/fraigClock.c
    src/proof/fraig/fraigCnf.c
    src/proof/fraig/fraigComp.c
    src/proof/fraig/fraigCore.c
    src/proof/fraig/fraigD供求.c
    src/proof/fraig/fraigDec.c
    src/proof/fraig/fraigDiff.c
    src/proof/fraig/fraigEquiv.c
    src/proof/fraig/fraigExact.c
    src/proof/fraig/fraigF候.c
    src/proof/fraig/fraigFanout.c
    src/proof/fraig/fraigFlow.c
    src/proof/fraig/fraigInt.h
    src/proof/fraig/fraigJoin.c
    src/proof/fraig/fraigMan.c
    src/proof/fraig/fraigMerge.c
    src/proof/fraig/fraigMf.c
    src/proof/fraig/fraigNtb.c
    src/proof/fraig/fraigPh.c
    src/proof/fraig/fraigProb.c
    src/proof/fraig/fraigPub.c
    src/proof/fraig/fraigRand.c
    src/proof/fraig/fraigRead.c
    src/proof/fraig/fraigReconv.c
    src/proof/fraig/fraigRef.c
    src/proof/fraig/fraigSat.c
    src/proof/fraig/fraigSec.c
    src/proof/fraig/fraigSeq.c
    src/proof/fraig/fraigSign.c
    src/proof/fraig/fraigSim.c
    src/proof/fraig/fraigSib.c
    src/proof/fraig/fraigSplit.c
    src/proof/fraig/fraigStat.c
    src/proof/fraig/fraigStoch.c
    src/proof/fraig/fraigStr.c
    src/proof/fraig/fraigTable.c
    src/proof/fraig/fraigTrust.c
    src/proof/fraig/fraigUtil.c
)

#------------------------------------------------------------------------------
# Proof/Fra (Framework)
#------------------------------------------------------------------------------
abc_add_library(abc_proof_fra OBJECT
    SOURCES
    src/proof/fra/fraApi.c
    src/proof/fra/fraBmc.c
    src/proof/fra/fraCex.c
    src/proof/fra/fraCore.c
    src/proof/fra/fraDfs.c
    src/proof/fra/fraEquiv.c
    src/proof/fra/fraFlow.c
    src/proof/fra/fraInt.h
    src/proof/fra/fraJar.c
    src/proof/fra/fraMan.c
    src/proof/fra/fraMf.c
    src/proof/fra/fraNtb.c
    src/proof/fra/fraPrint.c
    src/proof/fra/fraRead.c
    src/proof/fra/fraRef.c
    src/proof/fra/fraSat.c
    src/proof/fra/fraSec.c
    src/proof/fra/fraSeq.c
    src/proof/fra/fraSim.c
    src/proof/fra/fraSplit.c
    src/proof/fra/fraStr.c
    src/proof/fra/fraTrust.c
    src/proof/fra/fraUtil.c
)

#------------------------------------------------------------------------------
# Proof/PDR (Property Directed Reachability)
#------------------------------------------------------------------------------
abc_add_library(abc_proof_pdr OBJECT
    SOURCES
    src/proof/pdr/pdrAbs.c
    src/proof/pdr/pdrApi.c
    src/proof/pdr/pdrCnf.c
    src/proof/pdr/pdrCore.c
    src/proof/pdr/pdrDrup.c
    src/proof/pdr/pdrEncode.c
    src/proof/pdr/pdrFsm.c
    src/proof/pdr/pdrInt.h
    src/proof/pdr/pdrMan.c
    src/proof/pdr/pdrObj.c
    src/proof/pdr/pdrPrint.c
    src/proof/pdr/pdrProp.c
    src/proof/pdr/pdrPub.c
    src/proof/pdr/pdrSat.c
    src/proof/pdr/pdrSolve.c
    src/proof/pdr/pdrTrace.c
    src/proof/pdr/pdrUtil.c
)

#------------------------------------------------------------------------------
# Proof/ABS (Abstract)
#------------------------------------------------------------------------------
abc_add_library(abc_proof_abs OBJECT
    SOURCES
    src/proof/abs/absApi.c
    src/proof/abs/absCore.c
    src/proof/abs/absCut.c
    src/proof/abs/absDfs.c
    src/proof/abs/absDup.c
    src/proof/abs/absEquiv.c
    src/proof/abs/absFlow.c
    src/proof/abs/absInt.h
    src/proof/abs/absMan.c
    src/proof/abs/absMf.c
    src/proof/abs/absNtb.c
    src/proof/abs/absOpt.c
    src/proof/abs/absPara.c
    src/proof/abs/absPat.c
    src/proof/abs/absPrint.c
    src/proof/abs/absRead.c
    src/proof/abs/absRef.c
    src/proof/abs/absSat.c
    src/proof/abs/absSeq.c
    src/proof/abs/absSim.c
    src/proof/abs/absSplit.c
    src/proof/abs/absStr.c
    src/proof/abs/absTable.c
    src/proof/abs/absUtil.c
)

#------------------------------------------------------------------------------
# Proof/Live (Liveness)
#------------------------------------------------------------------------------
abc_add_library(abc_proof_live OBJECT
    SOURCES
    src/proof/live/liveApi.c
    src/proof/live/liveCore.c
    src/proof/live/liveCut.c
    src/proof/live/liveDfs.c
    src/proof/live/liveDup.c
    src/proof/live/liveEquiv.c
    src/proof/live/liveFlow.c
    src/proof/live/liveFsm.c
    src/proof/live/liveGen.c
    src/proof/live/liveInt.h
    src/proof/live/liveMan.c
    src/proof/live/liveNtb.c
    src/proof/live/livePrint.c
    src/proof/live/liveSat.c
    src/proof/live/liveSeq.c
    src/proof/live/liveSim.c
    src/proof/live/liveStr.c
    src/proof/live/liveTable.c
    src/proof/live/liveUtil.c
)

#------------------------------------------------------------------------------
# Proof/SSC (Sequential SAT-based comparison)
#------------------------------------------------------------------------------
abc_add_library(abc_proof_ssc OBJECT
    SOURCES
    src/proof/ssc/sscApi.c
    src/proof/ssc/sscCex.c
    src/proof/ssc/sscCore.c
    src/proof/ssc/sscCut.c
    src/proof/ssc/sscDfs.c
    src/proof/ssc/sscDup.c
    src/proof/ssc/sscEquiv.c
    src/proof/ssc/sscFlow.c
    src/proof/ssc/sscInt.h
    src/proof/ssc/sscMan.c
    src/proof/ssc/sscMf.c
    src/proof/ssc/sscNtb.c
    src/proof/ssc/sscPrint.c
    src/proof/ssc/sscRef.c
    src/proof/ssc/sscSat.c
    src/proof/ssc/sscSim.c
    src/proof/ssc/sscStr.c
    src/proof/ssc/sscTable.c
    src/proof/ssc/sscUtil.c
)

#------------------------------------------------------------------------------
# Proof/INT (Internal)
#------------------------------------------------------------------------------
abc_add_library(abc_proof_int OBJECT
    SOURCES
    src/proof/int/intApi.c
    src/proof/int/intCut.c
    src/proof/int/intDfs.c
    src/proof/int/intDup.c
    src/proof/int/intEquiv.c
    src/proof/int/intFlow.c
    src/proof/int/intInt.h
    src/proof/int/intMan.c
    src/proof/int/intNtb.c
    src/proof/int/intPrint.c
    src/proof/int/intSat.c
    src/proof/int/intSim.c
    src/proof/int/intStr.c
    src/proof/int/intUtil.c
)

#------------------------------------------------------------------------------
# Proof/INT2
#------------------------------------------------------------------------------
abc_add_library(abc_proof_int2 OBJECT
    SOURCES
    src/proof/int2/int2Api.c
    src/proof/int2/int2Cut.c
    src/proof/int2/int2Dfs.c
    src/proof/int2/int2Dup.c
    src/proof/int2/int2Equiv.c
    src/proof/int2/int2Flow.c
    src/proof/int2/int2Int.h
    src/proof/int2/int2Man.c
    src/proof/int2/int2Ntb.c
    src/proof/int2/int2Print.c
    src/proof/int2/int2Sat.c
    src/proof/int2/int2Sim.c
    src/proof/int2/int2Str.c
    src/proof/int2/int2Util.c
)

#------------------------------------------------------------------------------
# Proof/CEC (Combinational Equivalence Checking)
#------------------------------------------------------------------------------
abc_add_library(abc_proof_cec OBJECT
    SOURCES
    src/proof/cec/cecApi.c
    src/proof/cec/cecCore.c
    src/proof/cec/cecCut.c
    src/proof/cec/cecDfs.c
    src/proof/cec/cecDup.c
    src/proof/cec/cecEquiv.c
    src/proof/cec/cecFlow.c
    src/proof/cec/cecInt.h
    src/proof/cec/cecMan.c
    src/proof/cec/cecNtb.c
    src/proof/cec/cecPrint.c
    src/proof/cec/cecRef.c
    src/proof/cec/cecSat.c
    src/proof/cec/cecSim.c
    src/proof/cec/cecStr.c
    src/proof/cec/cecUtil.c
)

#------------------------------------------------------------------------------
# Proof/ACEC
#------------------------------------------------------------------------------
abc_add_library(abc_proof_acec OBJECT
    SOURCES
    src/proof/acec/acecApi.c
    src/proof/acec/acecCore.c
    src/proof/acec/acecCut.c
    src/proof/acec/acecDfs.c
    src/proof/acec/acecDup.c
    src/proof/acec/acecEquiv.c
    src/proof/acec/acecFlow.c
    src/proof/acec/acecInt.h
    src/proof/acec/acecMan.c
    src/proof/acec/acecNtb.c
    src/proof/acec/acecPrint.c
    src/proof/acec/acecRef.c
    src/proof/acec/acecSat.c
    src/proof/acec/acecSim.c
    src/proof/acec/acecStr.c
    src/proof/acec/acecUtil.c
)

#------------------------------------------------------------------------------
# Proof/DCH
#------------------------------------------------------------------------------
abc_add_library(abc_proof_dch OBJECT
    SOURCES
    src/proof/dch/dchApi.c
    src/proof/dch/dchBalance.c
    src/proof/dch/dchCex.c
    src/proof/dch/dchCore.c
    src/proof/dch/dchCut.c
    src/proof/dch/dchDfs.c
    src/proof/dch/dchDup.c
    src/proof/dch/dchEquiv.c
    src/proof/dch/dchFlow.c
    src/proof/dch/dchGen.c
    src/proof/dch/dchInt.h
    src/proof/dch/dchMan.c
    src/proof/dch/dchMf.c
    src/proof/dch/dchNtb.c
    src/proof/dch/dchPara.c
    src/proof/dch/dchPat.c
    src/proof/dch/dchPrint.c
    src/proof/dch/dchRead.c
    src/proof/dch/dchRef.c
    src/proof/dch/dchSat.c
    src/proof/dch/dchSim.c
    src/proof/dch/dchSplit.c
    src/proof/dch/dchStr.c
    src/proof/dch/dchTable.c
    src/proof/dch/dchUtil.c
)

#------------------------------------------------------------------------------
# Proof/SSW
#------------------------------------------------------------------------------
abc_add_library(abc_proof_ssw OBJECT
    SOURCES
    src/proof/ssw/sswAbs.c
    src/proof/ssw/sswApi.c
    src/proof/ssw/sswBra.c
    src/proof/ssw/sswCex.c
    src/proof/ssw/sswChe.c
    src/proof/ssw/sswCore.c
    src/proof/ssw/sswCut.c
    src/proof/ssw/sswDfs.c
    src/proof/ssw/sswDup.c
    src/proof/ssw/sswEquiv.c
    src/proof/ssw/sswFlow.c
    src/proof/ssw/sswFsm.c
    src/proof/ssw/sswGen.c
    src/proof/ssw/sswInt.h
    src/proof/ssw/sswJar.c
    src/proof/ssw/sswMan.c
    src/proof/ssw/sswMf.c
    src/proof/ssw/sswNtb.c
    src/proof/ssw/sswPara.c
    src/proof/ssw/sswPat.c
    src/proof/ssw/sswPrint.c
    src/proof/ssw/sswProb.c
    src/proof/ssw/sswRall.c
    src/proof/ssw/sswRead.c
    src/proof/ssw/sswRef.c
    src/proof/ssw/sswSat.c
    src/proof/ssw/sswSec.c
    src/proof/ssw/sswSeq.c
    src/proof/ssw/sswSim.c
    src/proof/ssw/sswSplit.c
    src/proof/ssw/sswStr.c
    src/proof/ssw/sswTable.c
    src/proof/ssw/sswTime.c
    src/proof/ssw/sswTrans.c
    src/proof/ssw/sswUtil.c
)

#------------------------------------------------------------------------------
# Combine all Proof submodules
#------------------------------------------------------------------------------
add_library(abc_proof OBJECT)
target_sources(abc_proof PRIVATE
    $<TARGET_OBJECTS:abc_proof_fraig>
    $<TARGET_OBJECTS:abc_proof_fra>
    $<TARGET_OBJECTS:abc_proof_pdr>
    $<TARGET_OBJECTS:abc_proof_abs>
    $<TARGET_OBJECTS:abc_proof_live>
    $<TARGET_OBJECTS:abc_proof_ssc>
    $<TARGET_OBJECTS:abc_proof_int>
    $<TARGET_OBJECTS:abc_proof_int2>
    $<TARGET_OBJECTS:abc_proof_cec>
    $<TARGET_OBJECTS:abc_proof_acec>
    $<TARGET_OBJECTS:abc_proof_dch>
    $<TARGET_OBJECTS:abc_proof_ssw>
)
