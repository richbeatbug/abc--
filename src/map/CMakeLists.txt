# Map module CMakeLists.txt

#------------------------------------------------------------------------------
# Map/Mapper
#------------------------------------------------------------------------------
abc_add_library(abc_map_mapper OBJECT
    SOURCES
    src/map/map/mapApi.c
    src/map/map/mapArea.c
    src/map/map/mapBalance.c
    src/map/map/mapCell.c
    src/map/map/mapChoice.c
    src/map/map/mapCones.c
    src/map/map/mapCut.c
    src/map/map/mapCutEx.c
    src/map/map/mapCutList.c
    src/map/map/mapCutTree.c
    src/map/map/mapDfs.c
    src/map/map/mapDup.c
    src/map/map/mapFanio.c
    src/map/map/mapFlow.c
    src/map/map/mapGain.c
    src/map/map/mapHide.c
    src/map/map/mapIf.c
    src/map/map/mapInt.h
    src/map/map/mapLib.c
    src/map/map/mapMan.c
    src/map/map/mapMerge.c
    src/map/map/mapMirrow.c
    src/map/map/mapNet.c
    src/map/map/mapNode.c
    src/map/map/mapObj.c
    src/map/map/mapOpt.c
    src/map/map/mapPort.c
    src/map/map/mapPower.c
    src/map/map/mapRead.c
    src/map/map/mapRect.c
    src/map/map/mapReq.c
    src/map/map/mapShow.c
    src/map/map/mapSignal.c
    src/map/map/mapStr.c
    src/map/map/mapSuper.c
    src/map/map/mapTim.c
    src/map/map/mapUtil.c
    src/map/map/mapWait.c
    src/map/map/mapWin.c
    src/map/map/mapWrite.c
)

#------------------------------------------------------------------------------
# Map/MIO (Library I/O)
#------------------------------------------------------------------------------
abc_add_library(abc_map_mio OBJECT
    SOURCES
    src/map/mio/mioApi.c
    src/map/mio/mioCell.c
    src/map/mio/mioCut.c
    src/map/mio/mioExp.c
    src/map/mio/mioFanin.c
    src/map/mio/mioFlow.c
    src/map/mio/mioGenlib.c
    src/map/mio/mioGroup.c
    src/map/mio/mioInit.c
    src/map/mio/mioInt.h
    src/map/mio/mioLib.c
    src/map/mio/mioLook.c
    src/map/mio/mioMatch.c
    src/map/mio/mioName.c
    src/map/mio/mioNet.c
    src/map/mio/mioNode.c
    src/map/mio/mioNtb.c
    src/map/mio/mioPage.c
    src/map/mio/mioParse.c
    src/map/mio/mioPath.c
    src/map/mio/mioPin.c
    src/map/mio/mioPort.c
    src/map/mio/mioRead.c
    src/map/mio/mioScl.c
    src/map/mio/mioSec.c
    src/map/mio/mioShape.c
    src/map/mio/mioSplit.c
    src/map/mio/mioTable.c
    src/map/mio/mioUtil.c
    src/map/mio/mioVar.c
    src/map/mio/mioVer.c
)

#------------------------------------------------------------------------------
# Map/Super
#------------------------------------------------------------------------------
abc_add_library(abc_map_super OBJECT
    SOURCES
    src/map/super/super.h
    src/map/super/superApi.c
    src/map/super/superBlk.c
    src/map/super/superCut.c
    src/map/super/superCutEx.c
    src/map/super/superCutList.c
    src/map/super/superDfs.c
    src/map/super/superInt.h
    src/map/super/superLib.c
    src/map/super/superMan.c
    src/map/super/superNew.c
    src/map/super/superParse.c
    src/map/super/superPort.c
    src/map/super/superPrint.c
    src/map/super/superProcs.c
    src/map/super/superRead.c
    src/map/super/superSim.c
    src/map/super/superTable.c
    src/map/super/superTest.c
    src/map/super/superTime.c
    src/map/super/superUtil.c
)

#------------------------------------------------------------------------------
# Map/IF (Interface)
#------------------------------------------------------------------------------
abc_add_library(abc_map_if OBJECT
    SOURCES
    src/map/if/ifApi.c
    src/map/if/ifArch.c
    src/map/if/ifBox.c
    src/map/if/ifCache.c
    src/map/if/ifCut.c
    src/map/if/ifDelay.c
    src/map/if/ifDfs.c
    src/map/if/ifDump.c
    src/map/if/ifEdge.c
    src/map/if/ifEquiv.c
    src/map/if/ifFact.c
    src/map/if/ifFancy.c
    src/map/if/ifFlow.c
    src/map/if/ifGraph.c
    src/map/if/ifHash.c
    src/map/if/ifInfo.c
    src/map/if/ifInt.h
    src/map/if/ifJoin.c
    src/map/if/ifKmap.c
    src/map/if/ifMan.c
    src/map/if/ifMem.c
    src/map/if/ifMerge.c
    src/map/if/if Muriel.c
    src/map/if/ifNtb.c
    src/map/if/ifParse.c
    src/map/if/ifPart.c
    src/map/if/ifRect.c
    src/map/if/ifSat.c
    src/map/if/ifSec.c
    src/map/if/ifSeq.c
    src/map/if/ifShow.c
    src/map/if/ifStr.c
    src/map/if/ifTable.c
    src/map/if/ifTruth.c
    src/map/if/ifUtil.c
    src/map/if/ifWin.c
)

#------------------------------------------------------------------------------
# Map/IF/ACD
#------------------------------------------------------------------------------
abc_add_library(abc_map_if_acd OBJECT
    SOURCES
    src/map/if/acd/acd.h
    src/map/if/acd/acdApi.c
    src/map/if/acd/acdCore.c
    src/map/if/acd/acdMan.c
    src/map/if/acd/acdMerge.c
    src/map/if/acd/acdNtb.c
    src/map/if/acd/acdSat.c
    src/map/if/acd/acdSec.c
    src/map/if/acd/acdSim.c
    src/map/if/acd/acdUtil.c
)

#------------------------------------------------------------------------------
# Map/Amap
#------------------------------------------------------------------------------
abc_add_library(abc_map_amap OBJECT
    SOURCES
    src/map/amap/amapApi.c
    src/map/amap/amapCell.c
    src/map/amap/amapLib.c
    src/map/amap/amapMatch.c
    src/map/amap/amapNet.c
    src/map/amap/amapNode.c
    src/map/amap/amapParse.c
    src/map/amap/amapRead.c
    src/map/amap/amapShow.c
    src/map/amap/amapTable.c
    src/map/amap/amapTiming.c
    src/map/amap/amapUtil.c
)

#------------------------------------------------------------------------------
# Map/Cov
#------------------------------------------------------------------------------
abc_add_library(abc_map_cov OBJECT
    SOURCES
    src/map/cov/covApi.c
    src/map/cov/covCut.c
    src/map/cov/covDfs.c
    src/map/cov/covFlow.c
    src/map/cov/covInt.h
    src/map/cov/covMan.c
    src/map/cov/covNtb.c
    src/map/cov/covPrint.c
    src/map/cov/covSat.c
    src/map/cov/covSim.c
    src/map/cov/covUtil.c
)

#------------------------------------------------------------------------------
# Map/SCL (Standard Cell Library)
#------------------------------------------------------------------------------
abc_add_library(abc_map_scl OBJECT
    SOURCES
    src/map/scl/sclApi.c
    src/map/scl/sclBuf.c
    src/map/scl/sclCap.c
    src/map/scl/sclCell.c
    src/map/scl/sclCon.c
    src/map/scl/sclConn.c
    src/map/scl/sclDelay.c
    src/map/scl/sclExt.c
    src/map/scl/sclFan.c
    src/map/scl/sclFlow.c
    src/map/scl/sclGen.c
    src/map/scl/sclGraph.c
    src/map/scl/sclHazard.c
    src/map/scl/scl history.c
    src/map/scl/sclInit.c
    src/map/scl/sclInt.h
    src/map/scl/sclLib.c
    src/map/scl/sclMan.c
    src/map/scl/sclNet.c
    src/map/scl/sclObj.c
    src/map/scl/sclPath.c
    src/map/scl/sclPin.c
    src/map/scl/sclPort.c
    src/map/scl/sclRead.c
    src/map/scl/sclRec.c
    src/map/scl/sclRing.c
    src/map/scl/sclSat.c
    src/map/scl/sclSeq.c
    src/map/scl/sclShow.c
    src/map/scl/sclSignal.c
    src/map/scl/sclStr.c
    src/map/scl/sclTable.c
    src/map/scl/sclTech.c
    src/map/scl/sclTime.c
    src/map/scl/sclTimWin.c
    src/map/scl/sclTrans.c
    src/map/scl/sclUtil.c
    src/map/scl/sclVec.c
)

#------------------------------------------------------------------------------
# Map/MPM
#------------------------------------------------------------------------------
abc_add_library(abc_map_mpm OBJECT
    SOURCES
    src/map/mpm/mpmAbs.c
    src/map/mpm/mpmApi.c
    src/map/mpm/mpmCut.c
    src/map/mpm/mpmDfs.c
    src/map/mpm/mpmEqn.c
    src/map/mpm/mpmFlow.c
    src/map/mpm/mpmInt.h
    src/map/mpm/mpmMan.c
    src/map/mpm/mpmNpn.c
    src/map/mpm/mpmNtb.c
    src/map/mpm/mpmPrint.c
    src/map/mpm/mpmSat.c
    src/map/mpm/mpmStr.c
    src/map/mpm/mpmTruth.c
    src/map/mpm/mpmUtil.c
)

#------------------------------------------------------------------------------
# Map/FPGA
#------------------------------------------------------------------------------
abc_add_library(abc_map_fpga OBJECT
    SOURCES
    src/map/fpga/fpgaApi.c
    src/map/fpga/fpgaCell.c
    src/map/fpga/fpgaDfs.c
    src/map/fpga/fpgaFlow.c
    src/map/fpga/fpgaGen.c
    src/map/fpga/fpgaInt.h
    src/map/fpga/fpgaLib.c
    src/map/fpga/fpgaMap.c
    src/map/fpga/fpgaMatch.c
    src/map/fpga/fpgaMf.c
    src/map/fpga/fpgaMf7.c
    src/map/fpga/fpgaMf8.c
    src/map/fpga/fpgaShow.c
    src/map/fpga/fpgaStr.c
    src/map/fpga/fpgaSuper.c
    src/map/fpga/fpgaTable.c
    src/map/fpga/fpgaUtil.c
)

#------------------------------------------------------------------------------
# Combine all Map submodules
#------------------------------------------------------------------------------
add_library(abc_map OBJECT)
target_sources(abc_map PRIVATE
    $<TARGET_OBJECTS:abc_map_mapper>
    $<TARGET_OBJECTS:abc_map_mio>
    $<TARGET_OBJECTS:abc_map_super>
    $<TARGET_OBJECTS:abc_map_if>
    $<TARGET_OBJECTS:abc_map_if_acd>
    $<TARGET_OBJECTS:abc_map_amap>
    $<TARGET_OBJECTS:abc_map_cov>
    $<TARGET_OBJECTS:abc_map_scl>
    $<TARGET_OBJECTS:abc_map_mpm>
    $<TARGET_OBJECTS:abc_map_fpga>
)
