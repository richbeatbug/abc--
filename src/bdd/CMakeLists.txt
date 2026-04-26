# BDD module CMakeLists.txt

#------------------------------------------------------------------------------
# BDD/CUDD
#------------------------------------------------------------------------------
abc_add_library(abc_bdd_cudd OBJECT
    SOURCES
    src/bdd/cudd/cuddAPI.c
    src/bdd/cudd/cuddAddAbs.c
    src/bdd/cudd/cuddAddApply.c
    src/bdd/cudd/cuddAddFind.c
    src/bdd/cudd/cuddAddInv.c
    src/bdd/cudd/cuddAddIte.c
    src/bdd/cudd/cuddAddNeg.c
    src/bdd/cudd/cuddAddWalsh.c
    src/bdd/cudd/cuddAndAbs.c
    src/bdd/cudd/cuddAnneal.c
    src/bdd/cudd/cuddApa.c
    src/bdd/cudd/cuddApprox.c
    src/bdd/cudd/cuddBddAbs.c
    src/bdd/cudd/cuddBddCorr.c
    src/bdd/cudd/cuddBddIte.c
    src/bdd/cudd/cuddBridge.c
    src/bdd/cudd/cuddCache.c
    src/bdd/cudd/cuddCheck.c
    src/bdd/cudd/cuddClip.c
    src/bdd/cudd/cuddCof.c
    src/bdd/cudd/cuddCompose.c
    src/bdd/cudd/cuddDecomp.c
    src/bdd/cudd/cuddEssent.c
    src/bdd/cudd/cuddExact.c
    src/bdd/cudd/cuddExport.c
    src/bdd/cudd/cuddGenCof.c
    src/bdd/cudd/cuddGenetic.c
    src/bdd/cudd/cuddGroup.c
    src/bdd/cudd/cuddHarwell.c
    src/bdd/cudd/cuddInit.c
    src/bdd/cudd/cuddInteract.c
    src/bdd/cudd/cuddLCache.c
    src/bdd/cudd/cuddLevelQ.c
    src/bdd/cudd/cuddLinear.c
    src/bdd/cudd/cuddLiteral.c
    src/bdd/cudd/cuddMatMult.c
    src/bdd/cudd/cuddPriority.c
    src/bdd/cudd/cuddRead.c
    src/bdd/cudd/cuddRef.c
    src/bdd/cudd/cuddReorder.c
    src/bdd/cudd/cuddSat.c
    src/bdd/cudd/cuddSign.c
    src/bdd/cudd/cuddSolve.c
    src/bdd/cudd/cuddSplit.c
    src/bdd/cudd/cuddSubsetHB.c
    src/bdd/cudd/cuddSubsetSP.c
    src/bdd/cudd/cuddSymmetry.c
    src/bdd/cudd/cuddTable.c
    src/bdd/cudd/cuddUtil.c
    src/bdd/cudd/cuddWindow.c
    src/bdd/cudd/cuddZddCount.c
    src/bdd/cudd/cuddZddFuncs.c
    src/bdd/cudd/cuddZddGroup.c
    src/bdd/cudd/cuddZddIsop.c
    src/bdd/cudd/cuddZddLin.c
    src/bdd/cudd/cuddZddMisc.c
    src/bdd/cudd/cuddZddPort.c
    src/bdd/cudd/cuddZddReord.c
    src/bdd/cudd/cuddZddSetop.c
    src/bdd/cudd/cuddZddSymm.c
    src/bdd/cudd/cuddZddUtil.c
)

#------------------------------------------------------------------------------
# BDD/Extra
#------------------------------------------------------------------------------
abc_add_library(abc_bdd_extrab OBJECT
    SOURCES
    src/bdd/extrab/extraBddAdvance.c
    src/bdd/extrab/extraBddApply.c
    src/bdd/extrab/extraBddBitChar.c
    src/bdd/extrab/extraBddBitStr.c
    src/bdd/extrab/extraBddBits.c
    src/bdd/extrab/extraBddBuild.c
    src/bdd/extrab/extraBddComm.c
    src/bdd/extrab/extraBddCond.c
    src/bdd/extrab/extraBddCount.c
    src/bdd/extrab/extraBddCube.c
    src/bdd/extrab/extraBddDbg.c
    src/bdd/extrab/extraBdd德育.c
    src/bdd/extrab/extraBddEquiv.c
    src/bdd/extrab/extraBddExist.c
    src/bdd/extrab/extraBddExtract.c
    src/bdd/extrab/extraBddFault.c
    src/bdd/extrab/extraBddFrom.c
    src/bdd/extrab/extraBddGen.c
    src/bdd/extrab/extraBddImage.c
    src/bdd/extrab/extraBddInt.h
    src/bdd/extrab/extraBddMisc.c
    src/bdd/extrab/extraBddMtr.c
    src/bdd/extrab/extraBddPart.c
    src/bdd/extrab/extraBddPerm.c
    src/bdd/extrab/extraBddPort.c
    src/bdd/extrab/extraBddQbf.c
    src/bdd/extrab/extraBddRandom.c
    src/bdd/extrab/extraBddReconv.c
    src/bdd/extrab/extraBddRedun.c
    src/bdd/extrab/extraBddRegroup.c
    src/bdd/extrab/extraBddRestrict.c
    src/bdd/extrab/extraBddSat.c
    src/bdd/extrab/extraBddSifting.c
    src/bdd/extrab/extraBddSimulation.c
    src/bdd/extrab/extraBddStruct.c
    src/bdd/extrab/extraBddTest.c
    src/bdd/extrab/extraBddTime.c
    src/bdd/extrab/extraBddUtil.c
    src/bdd/extrab/extraBddVar.c
    src/bdd/extrab/extraBddVrfy.c
    src/bdd/extrab/extraBddWin.c
    src/bdd/extrab/extraUtil.c
)

#------------------------------------------------------------------------------
# BDD/DSR (DSD)
#------------------------------------------------------------------------------
abc_add_library(abc_bdd_dsd OBJECT
    SOURCES
    src/bdd/dsd/dsd.c
    src/bdd/dsd/dsdDec.c
    src/bdd/dsd/dsdMan.c
    src/bdd/dsd/dsdPrint.c
    src/bdd/dsd/dsdProc.c
    src/bdd/dsd/dsdUtils.c
)

#------------------------------------------------------------------------------
# BDD/EPD
#------------------------------------------------------------------------------
abc_add_library(abc_bdd_epd OBJECT
    SOURCES
    src/bdd/epd/epd.c
    src/bdd/epd/epdBuild.c
    src/bdd/epd/epdCore.c
    src/bdd/epd/epdMan.c
    src/bdd/epd/epdPrint.c
    src/bdd/epd/epdProcs.c
    src/bdd/epd/epdUtils.c
)

#------------------------------------------------------------------------------
# BDD/MTR
#------------------------------------------------------------------------------
abc_add_library(abc_bdd_mtr OBJECT
    SOURCES
    src/bdd/mtr/mtr.c
    src/bdd/mtr/mtrAbs.c
    src/bdd/mtr/mtrBasic.c
    src/bdd/mtr/mtrClust.c
    src/bdd/mtr/mtrDump.c
    src/bdd/mtr/mtrExtract.c
    src/bdd/mtr/mtrFormat.c
    src/bdd/mtr/mtrInc.c
    src/bdd/mtr/mtrInit.c
    src/bdd/mtr/mtrPrint.c
    src/bdd/mtr/mtrPriMs.c
    src/bdd/mtr/mtrPrint.c
    src/bdd/mtr/mtrRegroup.c
    src/bdd/mtr/mtrShuffle.c
    src/bdd/mtr/mtrTest.c
    src/bdd/mtr/mtrUtils.c
)

#------------------------------------------------------------------------------
# BDD/REO
#------------------------------------------------------------------------------
abc_add_library(abc_bdd_reo OBJECT
    SOURCES
    src/bdd/reo/reo.c
    src/bdd/reo/reoBuild.c
    src/bdd/reo/reoCore.c
    src/bdd/reo/reoMan.c
    src/bdd/reo/reoPrint.c
    src/bdd/reo/reoProcs.c
    src/bdd/reo/reoUtils.c
)

#------------------------------------------------------------------------------
# BDD/CAS
#------------------------------------------------------------------------------
abc_add_library(abc_bdd_cas OBJECT
    SOURCES
    src/bdd/cas/casAbc.c
    src/bdd/cas/casApi.c
    src/bdd/cas/casBdd.c
    src/bdd/cas/casCex.c
    src/bdd/cas/casChk.c
    src/bdd/cas/casCom.c
    src/bdd/cas/casCut.c
    src/bdd/cas/casDsl.c
    src/bdd/cas/casDup.c
    src/bdd/cas/casExt.c
    src/bdd/cas/casFlow.c
    src/bdd/cas/casGen.c
    src/bdd/cas/casGia.c
    src/bdd/cas/casInt.c
    src/bdd/cas/casMan.c
    src/bdd/cas/casNf.c
    src/bdd/cas/casSat.c
    src/bdd/cas/casSeq.c
    src/bdd/cas/casSim.c
    src/bdd/cas/casStr.c
    src/bdd/cas/casUtil.c
)

#------------------------------------------------------------------------------
# BDD/BBR (BDD-based Boolean reasoning)
#------------------------------------------------------------------------------
abc_add_library(abc_bdd_bbr OBJECT
    SOURCES
    src/bdd/bbr/bbrAbs.c
    src/bdd/bbr/bbrApi.c
    src/bdd/bbr/bbrBuild.c
    src/bdd/bbr/bbrCore.c
    src/bdd/bbr/bbrCount.c
    src/bdd/bbr/bbrDau.c
    src/bdd/bbr/bbrEquiv.c
    src/bdd/bbr/bbrExist.c
    src/bdd/bbr/bbrExtr.c
    src/bdd/bbr/bbrGen.c
    src/bdd/bbr/bbrInt.h
    src/bdd/bbr/bbrIsop.c
    src/bdd/bbr/bbrMan.c
    src/bdd/bbr/bbrMisc.c
    src/bdd/bbr/bbrNtb.c
    src/bdd/bbr/bbrPar.c
    src/bdd/bbr/bbrPort.c
    src/bdd/bbr/bbrRarity.c
    src/bdd/bbr/bbrRead.c
    src/bdd/bbr/bbrReconv.c
    src/bdd/bbr/bbrRedund.c
    src/bdd/bbr/bbrRestrict.c
    src/bdd/bbr/bbrSat.c
    src/bdd/bbr/bbrScl.c
    src/bdd/bbr/bbrShift.c
    src/bdd/bbr/bbrSim.c
    src/bdd/bbr/bbrSol.c
    src/bdd/bbr/bbrStr.c
    src/bdd/bbr/bbrSupp.c
    src/bdd/bbr/bbrTime.c
    src/bdd/bbr/bbrTransform.c
    src/bdd/bbr/bbrUtil.c
    src/bdd/bbr/bbrWin.c
)

#------------------------------------------------------------------------------
# BDD/LLB
#------------------------------------------------------------------------------
abc_add_library(abc_bdd_llb OBJECT
    SOURCES
    src/bdd/llb/llb1.c
    src/bdd/llb/llb2.c
    src/bdd/llb/llb3.c
    src/bdd/llb/llbApi.c
    src/bdd/llb/llbAs.c
    src/bdd/llb/llbCk.c
    src/bdd/llb/llbCore.c
    src/bdd/llb/llbDd.c
    src/bdd/llb/llbDsg.c
    src/bdd/llb/llbEquiv.c
    src/bdd/llb/llbFile.c
    src/bdd/llb/llbIs.c
    src/bdd/llb/llbJoin.c
    src/bdd/llb/llbKit.c
    src/bdd/llb/llbMan.c
    src/bdd/llb/llbMf.c
    src/bdd/llb/llbPrint.c
    src/bdd/llb/llbRarity.c
    src/bdd/llb/llbRead.c
    src/bdd/llb/llbSat.c
    src/bdd/llb/llbSim.c
    src/bdd/llb/llbStoch.c
    src/bdd/llb/llbStr.c
    src/bdd/llb/llbTime.c
    src/bdd/llb/llbUtil.c
)

#------------------------------------------------------------------------------
# Combine all BDD submodules
#------------------------------------------------------------------------------
add_library(abc_bdd OBJECT)
target_sources(abc_bdd PRIVATE
    $<TARGET_OBJECTS:abc_bdd_cudd>
    $<TARGET_OBJECTS:abc_bdd_extrab>
    $<TARGET_OBJECTS:abc_bdd_dsd>
    $<TARGET_OBJECTS:abc_bdd_epd>
    $<TARGET_OBJECTS:abc_bdd_mtr>
    $<TARGET_OBJECTS:abc_bdd_reo>
    $<TARGET_OBJECTS:abc_bdd_cas>
    $<TARGET_OBJECTS:abc_bdd_bbr>
    $<TARGET_OBJECTS:abc_bdd_llb>
)
