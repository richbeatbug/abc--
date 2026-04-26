# Opt module CMakeLists.txt

#------------------------------------------------------------------------------
# Opt/Cut
#------------------------------------------------------------------------------
abc_add_library(abc_opt_cut OBJECT
    SOURCES
    src/opt/cut/cutApi.c
    src/opt/cut/cutCanon.c
    src/opt/cut/cutCheck.c
    src/opt/cut/cutCore.c
    src/opt/cut/cutCut.c
    src/opt/cut/cutCutEx.c
    src/opt/cut/cutDfs.c
    src/opt/cut/cutEcho.c
    src/opt/cut/cutEncode.c
    src/opt/cut/cutFact.c
    src/opt/cut/cutFec.c
    src/opt/cut/cutFlow.c
    src/opt/cut/cutGen.c
    src/opt/cut/cutHash.c
    src/opt/cut/cutInt.h
    src/opt/cut/cutLib.c
    src/opt/cut/cutList.c
    src/opt/cut/cutMan.c
    src/opt/cut/cutMem.c
    src/opt/cut/cutMerge.c
    src/opt/cut/cutNet.c
    src/opt/cut/cutNode.c
    src/opt/cut/cutPara.c
    src/opt/cut/cutPart.c
    src/opt/cut/cutPerm.c
    src/opt/cut/cutPrint.c
    src/opt/cut/cutProb.c
    src/opt/cut/cutRead.c
    src/opt/cut/cutReal.c
    src/opt/cut/cutReconv.c
    src/opt/cut/cutRef.c
    src/opt/cut/cutRemap.c
    src/opt/cut/cutSat.c
    src/opt/cut/cutSelect.c
    src/opt/cut/cutSeq.c
    src/opt/cut/cutShow.c
    src/opt/cut/cutSim.c
    src/opt/cut/cutStr.c
    src/opt/cut/cutTable.c
    src/opt/cut/cutTruth.c
    src/opt/cut/cutUtil.c
    src/opt/cut/cutWin.c
)

#------------------------------------------------------------------------------
# Opt/LPK (Logic performance kit)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_lpk OBJECT
    SOURCES
    src/opt/lpk/lpkAbc.c
    src/opt/lpk/lpkApi.c
    src/opt/lpk/lpkBalance.c
    src/opt/lpk/lpkCut.c
    src/opt/lpk/lpkDfs.c
    src/opt/lpk/lpkDup.c
    src/opt/lpk/lpkEquiv.c
    src/opt/lpk/lpkFactor.c
    src/opt/lpk/lpkFlow.c
    src/opt/lpk/lpkFxu.c
    src/opt/lpk/lpkGen.c
    src/opt/lpk/lpkInt.h
    src/opt/lpk/lpkIsop.c
    src/opt/lpk/lpkKit.c
    src/opt/lpk/lpkMan.c
    src/opt/lpk/lpkMatch.c
    src/opt/lpk/lpkMf.c
    src/opt/lpk/lpkMux.c
    src/opt/lpk/lpkNtb.c
    src/opt/lpk/lpkOpt.c
    src/opt/lpk/lpkPara.c
    src/opt/lpk/lpkPerm.c
    src/opt/lpk/lpkPort.c
    src/opt/lpk/lpkPower.c
    src/opt/lpk/lpkPrint.c
    src/opt/lpk/lpkProb.c
    src/opt/lpk/lpkRarity.c
    src/opt/lpk/lpkRead.c
    src/opt/lpk/lpkReconv.c
    src/opt/lpk/lpkRedund.c
    src/opt/lpk/lpkRef.c
    src/opt/lpk/lpkRepr.c
    src/opt/lpk/lpkSat.c
    src/opt/lpk/lpkScale.c
    src/opt/lpk/lpkSeq.c
    src/opt/lpk/lpkShow.c
    src/opt/lpk/lpkSim.c
    src/opt/lpk/lpkSop.c
    src/opt/lpk/lpkStr.c
    src/opt/lpk/lpkSuper.c
    src/opt/lpk/lpkTable.c
    src/opt/lpk/lpkTim.c
    src/opt/lpk/lpkUtil.c
    src/opt/lpk/lpkWin.c
    src/opt/lpk/lpkWrite.c
)

#------------------------------------------------------------------------------
# Opt/Sim (Simulation)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_sim OBJECT
    SOURCES
    src/opt/sim/simApi.c
    src/opt/sim/simBit.c
    src/opt/sim/simBit2.c
    src/opt/sim/simBit3.c
    src/opt/sim/simBit4.c
    src/opt/sim/simBit6.c
    src/opt/sim/simBit7.c
    src/opt/sim/simBit8.c
    src/opt/sim/simCheck.c
    src/opt/sim/simCoef.c
    src/opt/sim/simDsd.c
    src/opt/sim/simEval.c
    src/opt/sim/simFlow.c
    src/opt/sim/simGen.c
    src/opt/sim/simInt.h
    src/opt/sim/simLib.c
    src/opt/sim/simMan.c
    src/opt/sim/simNtb.c
    src/opt/sim/simPat.c
    src/opt/sim/simProb.c
    src/opt/sim/simRarity.c
    src/opt/sim/simRead.c
    src/opt/sim/simRes.c
    src/opt/sim/simSat.c
    src/opt/sim/simSec.c
    src/opt/sim/simSeq.c
    src/opt/sim/simShow.c
    src/opt/sim/simSim.c
    src/opt/sim/simSolve.c
    src/opt/sim/simStr.c
    src/opt/sim/simTable.c
    src/opt/sim/simTime.c
    src/opt/sim/simTruth.c
    src/opt/sim/simUtil.c
    src/opt/sim/simVar.c
    src/opt/sim/simVec.c
)

#------------------------------------------------------------------------------
# Opt/RET (Retiming)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_ret OBJECT
    SOURCES
    src/opt/ret/retApi.c
    src/opt/ret/retBalance.c
    src/opt/ret/retCheck.c
    src/opt/ret/retCore.c
    src/opt/ret/retCut.c
    src/opt/ret/retDfs.c
    src/opt/ret/retEquiv.c
    src/opt/ret/retFactor.c
    src/opt/ret/retFlow.c
    src/opt/ret/retGen.c
    src/opt/ret/retInt.h
    src/opt/ret/retInt2.c
    src/opt/ret/retIso.c
    src/opt/ret/retMan.c
    src/opt/ret/retMatch.c
    src/opt/ret/retMf.c
    src/opt/ret/retNode.c
    src/opt/ret/retOpt.c
    src/opt/ret/retPara.c
    src/opt/ret/retSat.c
    src/opt/ret/retSeq.c
    src/opt/ret/retShow.c
    src/opt/ret/retSplit.c
    src/opt/ret/retStr.c
    src/opt/ret/retTable.c
    src/opt/ret/retUtil.c
)

#------------------------------------------------------------------------------
# Opt/DSR (Don't touch redundancy)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_dsr OBJECT
    SOURCES
    src/opt/dsr/dsrApi.c
    src/opt/dsr/dsrDfs.c
    src/opt/dsr/dsrDup.c
    src/opt/dsr/dsrEquiv.c
    src/opt/dsr/dsrInt.h
    src/opt/dsr/dsrMan.c
    src/opt/dsr/dsrNtb.c
    src/opt/dsr/dsrPrint.c
    src/opt/dsr/dsrReconv.c
    src/opt/dsr/dsrSat.c
    src/opt/dsr/dsrSeq.c
    src/opt/dsr/dsrSim.c
    src/opt/dsr/dsrUtil.c
)

#------------------------------------------------------------------------------
# Opt/FSIM (Functional simulation)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_fsim OBJECT
    SOURCES
    src/opt/fsim/fsimApi.c
    src/opt/fsim/fsimCanon.c
    src/opt/fsim/fsimCore.c
    src/opt/fsim/fsimDfs.c
    src/opt/fsim/fsimEcho.c
    src/opt/fsim/fsimFau.c
    src/opt/fsim/fsimFlow.c
    src/opt/fsim/fsimGen.c
    src/opt/fsim/fsimInt.h
    src/opt/fsim/fsimKit.c
    src/opt/fsim/fsimMan.c
    src/opt/fsim/fsimNtb.c
    src/opt/fsim/fsimOne.c
    src/opt/fsim/fsimPat.c
    src/opt/fsim/fsimPerm.c
    src/opt/fsim/fsimProb.c
    src/opt/fsim/fsimRarity.c
    src/opt/fsim/fsimRes.c
    src/opt/fsim/fsimSat.c
    src/opt/fsim/fsimSeq.c
    src/opt/fsim/fsimShow.c
    src/opt/fsim/fsimSim.c
    src/opt/fsim/fsimTable.c
    src/opt/fsim/fsimTruth.c
    src/opt/fsim/fsimUtil.c
)

#------------------------------------------------------------------------------
# Opt/MFS (Multi-level factorization)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_mfs OBJECT
    SOURCES
    src/opt/mfs/mfsAbc.c
    src/opt/mfs/mfsApi.c
    src/opt/mfs/mfsBiDec.c
    src/opt/mfs/mfsBool.c
    src/opt/mfs/mfsCanon.c
    src/opt/mfs/mfsCheck.c
    src/opt/mfs/mfsConvert.c
    src/opt/mfs/mfsCut.c
    src/opt/mfs/mfsDec.c
    src/opt/mfs/mfsDfs.c
    src/opt/mfs/mfsDiv.c
    src/opt/mfs/mfsEcho.c
    src/opt/mfs/mfsExdc.c
    src/opt/mfs/mfsFace.c
    src/opt/mfs/mfsFactor.c
    src/opt/mfs/mfsFlow.c
    src/opt/mfs/mfsGen.c
    src/opt/mfs/mfsIsop.c
    src/opt/mfs/mfsLib.c
    src/opt/mfs/mfsMan.c
    src/opt/mfs/mfsMatch.c
    src/opt/mfs/mfsNtb.c
    src/opt/mfs/mfsParse.c
    src/opt/mfs/mfsPart.c
    src/opt/mfs/mfsPerm.c
    src/opt/mfs/mfsPrint.c
    src/opt/mfs/mfsRead.c
    src/opt/mfs/mfsRes.c
    src/opt/mfs/mfsSat.c
    src/opt/mfs/mfsSec.c
    src/opt/mfs/mfsShow.c
    src/opt/mfs/mfsSim.c
    src/opt/mfs/mfsSplit.c
    src/opt/mfs/mfsStr.c
    src/opt/mfs/mfsSuper.c
    src/opt/mfs/mfsTable.c
    src/opt/mfs/mfsTim.c
    src/opt/mfs/mfsTruth.c
    src/opt/mfs/mfsUtil.c
    src/opt/mfs/mfsWrite.c
)

#------------------------------------------------------------------------------
# Opt/CGT (Clock gating)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_cgt OBJECT
    SOURCES
    src/opt/cgt/cgtApi.c
    src/opt/cgt/cgtCut.c
    src/opt/cgt/cgtDfs.c
    src/opt/cgt/cgtGate.c
    src/opt/cgt/cgtInt.h
    src/opt/cgt/cgtMan.c
    src/opt/cgt/cgtSeq.c
    src/opt/cgt/cgtShow.c
    src/opt/cgt/cgtStr.c
    src/opt/cgt/cgtTable.c
    src/opt/cgt/cgtUtil.c
)

#------------------------------------------------------------------------------
# Opt/CSW (Circuit switching)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_csw OBJECT
    SOURCES
    src/opt/csw/cswApi.c
    src/opt/csw/cswDfs.c
    src/opt/csw/cswFlow.c
    src/opt/csw/cswInt.h
    src/opt/csw/cswMan.c
    src/opt/csw/cswPrint.c
    src/opt/csw/cswSeq.c
    src/opt/csw/cswSim.c
    src/opt/csw/cswStr.c
    src/opt/csw/cswUtil.c
)

#------------------------------------------------------------------------------
# Opt/DAR (DARwin)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_dar OBJECT
    SOURCES
    src/opt/dar/darApi.c
    src/opt/dar/darCell.c
    src/opt/dar/darCellOld.c
    src/opt/dar/darCut.c
    src/opt/dar/darCut2.c
    src/opt/dar/darCut3.c
    src/opt/dar/darCut4.c
    src/opt/dar/darDfs.c
    src/opt/dar/darDup.c
    src/opt/dar/darEquiv.c
    src/opt/dar/darFaith.c
    src/opt/dar/darFlow.c
    src/opt/dar/darGen.c
    src/opt/dar/darInt.h
    src/opt/dar/darLib.c
    src/opt/dar/darLut.c
    src/opt/dar/darMan.c
    src/opt/dar/darMatch.c
    src/opt/dar/darMf.c
    src/opt/dar/darMf7.c
    src/opt/dar/darMf8.c
    src/opt/dar/darNf.c
    src/opt/dar/darNtb.c
    src/opt/dar/darOpt.c
    src/opt/dar/darPara.c
    src/opt/dar/darPath.c
    src/opt/dar/darPrint.c
    src/opt/dar/darRead.c
    src/opt/dar/darRef.c
    src/opt/dar/darSat.c
    src/opt/dar/darShow.c
    src/opt/dar/darSim.c
    src/opt/dar/darStr.c
    src/opt/dar/darTable.c
    src/opt/dar/darTim.c
    src/opt/dar/darUtil.c
)

#------------------------------------------------------------------------------
# Opt/DAU (Database utilities)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_dau OBJECT
    SOURCES
    src/opt/dau/dauApi.c
    src/opt/dau/dauCanon.c
    src/opt/dau/dauCut.c
    src/opt/dau/dauDau.c
    src/opt/dau/dauFlow.c
    src/opt/dau/dauGen.c
    src/opt/dau/dauInt.h
    src/opt/dau/dauIsop.c
    src/opt/dau/dauMan.c
    src/opt/dau/dauNtb.c
    src/opt/dau/dauPerm.c
    src/opt/dau/dauPrint.c
    src/opt/dau/dauSat.c
    src/opt/dau/dauShow.c
    src/opt/dau/dauSim.c
    src/opt/dau/dauStr.c
    src/opt/dau/dauTable.c
    src/opt/dau/dauTruth.c
    src/opt/dau/dauUtil.c
)

#------------------------------------------------------------------------------
# Opt/SBD (Scari-Bridge-D)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_sbd OBJECT
    SOURCES
    src/opt/sbd/sbdApi.c
    src/opt/sbd/sbdCheck.c
    src/opt/sbd/sbdCut.c
    src/opt/sbd/sbdDfs.c
    src/opt/sbd/sbdDup.c
    src/opt/sbd/sbdInt.h
    src/opt/sbd/sbdMan.c
    src/opt/sbd/sbdSat.c
    src/opt/sbd/sbdShow.c
    src/opt/sbd/sbdSim.c
    src/opt/sbd/sbdStr.c
    src/opt/sbd/sbdUtil.c
)

#------------------------------------------------------------------------------
# Opt/RES (Resynthesis)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_res OBJECT
    SOURCES
    src/opt/res/resApi.c
    src/opt/res/resCut.c
    src/opt/res/resDfs.c
    src/opt/res/resDup.c
    src/opt/res/resEquiv.c
    src/opt/res/resFlow.c
    src/opt/res/resInt.h
    src/opt/res/resMan.c
    src/opt/res/resNf.c
    src/opt/res/resNtb.c
    src/opt/res/resPrint.c
    src/opt/res/resRead.c
    src/opt/res/resSat.c
    src/opt/res/resShow.c
    src/opt/res/resSim.c
    src/opt/res/resStr.c
    src/opt/res/resTable.c
    src/opt/res/resUtil.c
)

#------------------------------------------------------------------------------
# Opt/RWR (Rewiring)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_rwr OBJECT
    SOURCES
    src/opt/rwr/rwrApi.c
    src/opt/rwr/rwrCut.c
    src/opt/rwr/rwrDfs.c
    src/opt/rwr/rwrDup.c
    src/opt/rwr/rwrEquiv.c
    src/opt/rwr/rwrFlow.c
    src/opt/rwr/rwrInt.h
    src/opt/rwr/rwrMan.c
    src/opt/rwr/rwrPara.c
    src/opt/rwr/rwrPrint.c
    src/opt/rwr/rwrSat.c
    src/opt/rwr/rwrShow.c
    src/opt/rwr/rwrSim.c
    src/opt/rwr/rwrStr.c
    src/opt/rwr/rwrTable.c
    src/opt/rwr/rwrUtil.c
)

#------------------------------------------------------------------------------
# Opt/RWT (Retiming with timing)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_rwt OBJECT
    SOURCES
    src/opt/rwt/rwtApi.c
    src/opt/rwt/rwtCut.c
    src/opt/rwt/rwtDfs.c
    src/opt/rwt/rwtDup.c
    src/opt/rwt/rwtFlow.c
    src/opt/rwt/rwtInt.h
    src/opt/rwt/rwtMan.c
    src/opt/rwt/rwtPrint.c
    src/opt/rwt/rwtSat.c
    src/opt/rwt/rwtShow.c
    src/opt/rwt/rwtSim.c
    src/opt/rwt/rwtStr.c
    src/opt/rwt/rwtUtil.c
)

#------------------------------------------------------------------------------
# Opt/RAR (Retiming and aliasing reduction)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_rar OBJECT
    SOURCES
    src/opt/rar/rarApi.c
    src/opt/rar/rarCut.c
    src/opt/rar/rarDfs.c
    src/opt/rar/rarDup.c
    src/opt/rar/rarEquiv.c
    src/opt/rar/rarFlow.c
    src/opt/rar/rarInt.h
    src/opt/rar/rarMan.c
    src/opt/rar/rarNtb.c
    src/opt/rar/rarPrint.c
    src/opt/rar/rarSat.c
    src/opt/rar/rarShow.c
    src/opt/rar/rarSim.c
    src/opt/rar/rarStr.c
    src/opt/rar/rarUtil.c
)

#------------------------------------------------------------------------------
# Opt/NWK (Network)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_nwk OBJECT
    SOURCES
    src/opt/nwk/nwkApi.c
    src/opt/nwk/nwkCut.c
    src/opt/nwk/nwkDfs.c
    src/opt/nwk/nwkDup.c
    src/opt/nwk/nwkFlow.c
    src/opt/nwk/nwkGraph.c
    src/opt/nwk/nwkInt.h
    src/opt/nwk/nwkMan.c
    src/opt/nwk/nwkNf.c
    src/opt/nwk/nwkNtb.c
    src/opt/nwk/nwkPrint.c
    src/opt/nwk/nwkSat.c
    src/opt/nwk/nwkShow.c
    src/opt/nwk/nwkSim.c
    src/opt/nwk/nwkStr.c
    src/opt/nwk/nwkUtil.c
)

#------------------------------------------------------------------------------
# Opt/FXU (Fanout optimization)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_fxu OBJECT
    SOURCES
    src/opt/fxu/fxuApi.c
    src/opt/fxu/fxuCut.c
    src/opt/fxu/fxuDfs.c
    src/opt/fxu/fxuDup.c
    src/opt/fxu/fxuEquiv.c
    src/opt/fxu/fxuFlow.c
    src/opt/fxu/fxuInt.h
    src/opt/fxu/fxuMan.c
    src/opt/fxu/fxuNf.c
    src/opt/fxu/fxuNtb.c
    src/opt/fxu/fxuPrint.c
    src/opt/fxu/fxuSat.c
    src/opt/fxu/fxuShow.c
    src/opt/fxu/fxuSim.c
    src/opt/fxu/fxuStr.c
    src/opt/fxu/fxuUtil.c
)

#------------------------------------------------------------------------------
# Opt/FXCH (Fanout exchange)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_fxch OBJECT
    SOURCES
    src/opt/fxch/fxchApi.c
    src/opt/fxch/fxchCut.c
    src/opt/fxch/fxchDfs.c
    src/opt/fxch/fxchDup.c
    src/opt/fxch/fxchEquiv.c
    src/opt/fxch/fxchFlow.c
    src/opt/fxch/fxchInt.h
    src/opt/fxch/fxchMan.c
    src/opt/fxch/fxchNf.c
    src/opt/fxch/fxchNtb.c
    src/opt/fxch/fxchPrint.c
    src/opt/fxch/fxchSat.c
    src/opt/fxch/fxchShow.c
    src/opt/fxch/fxchSim.c
    src/opt/fxch/fxchStr.c
    src/opt/fxch/fxchUtil.c
)

#------------------------------------------------------------------------------
# Opt/ESLIM (e-SLIM)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_eslim OBJECT
    SOURCES
    src/opt/eslim/eslimApi.c
    src/opt/eslim/eslimCec.c
    src/opt/eslim/eslimCut.c
    src/opt/eslim/eslimDfs.c
    src/opt/eslim/eslimDup.c
    src/opt/eslim/eslimEquiv.c
    src/opt/eslim/eslimFlow.c
    src/opt/eslim/eslimInt.h
    src/opt/eslim/eslimMan.c
    src/opt/eslim/eslimMf.c
    src/opt/eslim/eslimNf.c
    src/opt/eslim/eslimNtb.c
    src/opt/eslim/eslimPrint.c
    src/opt/eslim/eslimSat.c
    src/opt/eslim/eslimShow.c
    src/opt/eslim/eslimSim.c
    src/opt/eslim/eslimStr.c
    src/opt/eslim/eslimUtil.c
)

#------------------------------------------------------------------------------
# Opt/UFAR
#------------------------------------------------------------------------------
abc_add_library(abc_opt_ufar OBJECT
    SOURCES
    src/opt/ufar/ufarApi.c
    src/opt/ufar/ufarCut.c
    src/opt/ufar/ufarDfs.c
    src/opt/ufar/ufarDup.c
    src/opt/ufar/ufarEquiv.c
    src/opt/ufar/ufarFlow.c
    src/opt/ufar/ufarInt.h
    src/opt/ufar/ufarMan.c
    src/opt/ufar/ufarNtb.c
    src/opt/ufar/ufarPrint.c
    src/opt/ufar/ufarSat.c
    src/opt/ufar/ufarShow.c
    src/opt/ufar/ufarSim.c
    src/opt/ufar/ufarStr.c
    src/opt/ufar/ufarUtil.c
)

#------------------------------------------------------------------------------
# Opt/UNTK (Unrolling toolkit)
#------------------------------------------------------------------------------
abc_add_library(abc_opt_untk OBJECT
    SOURCES
    src/opt/untk/untkApi.c
    src/opt/untk/untkCut.c
    src/opt/untk/untkDfs.c
    src/opt/untk/untkDup.c
    src/opt/untk/untkEquiv.c
    src/opt/untk/untkFlow.c
    src/opt/untk/untkInt.h
    src/opt/untk/untkMan.c
    src/opt/untk/untkNtb.c
    src/opt/untk/untkPrint.c
    src/opt/untk/untkSat.c
    src/opt/untk/untkShow.c
    src/opt/untk/untkSim.c
    src/opt/untk/untkStr.c
    src/opt/untk/untkUtil.c
)

#------------------------------------------------------------------------------
# Opt/Util
#------------------------------------------------------------------------------
abc_add_library(abc_opt_util OBJECT
    SOURCES
    src/opt/util/utilBuffer.c
    src/opt/util/utilTruth.c
)

#------------------------------------------------------------------------------
# Combine all Opt submodules
#------------------------------------------------------------------------------
add_library(abc_opt OBJECT)
target_sources(abc_opt PRIVATE
    $<TARGET_OBJECTS:abc_opt_cut>
    $<TARGET_OBJECTS:abc_opt_lpk>
    $<TARGET_OBJECTS:abc_opt_sim>
    $<TARGET_OBJECTS:abc_opt_ret>
    $<TARGET_OBJECTS:abc_opt_dsr>
    $<TARGET_OBJECTS:abc_opt_fsim>
    $<TARGET_OBJECTS:abc_opt_mfs>
    $<TARGET_OBJECTS:abc_opt_cgt>
    $<TARGET_OBJECTS:abc_opt_csw>
    $<TARGET_OBJECTS:abc_opt_dar>
    $<TARGET_OBJECTS:abc_opt_dau>
    $<TARGET_OBJECTS:abc_opt_sbd>
    $<TARGET_OBJECTS:abc_opt_res>
    $<TARGET_OBJECTS:abc_opt_rwr>
    $<TARGET_OBJECTS:abc_opt_rwt>
    $<TARGET_OBJECTS:abc_opt_rar>
    $<TARGET_OBJECTS:abc_opt_nwk>
    $<TARGET_OBJECTS:abc_opt_fxu>
    $<TARGET_OBJECTS:abc_opt_fxch>
    $<TARGET_OBJECTS:abc_opt_eslim>
    $<TARGET_OBJECTS:abc_opt_ufar>
    $<TARGET_OBJECTS:abc_opt_untk>
    $<TARGET_OBJECTS:abc_opt_util>
)
