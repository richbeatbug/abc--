# Misc module CMakeLists.txt

#------------------------------------------------------------------------------
# Misc/Vec (Vectors)
#------------------------------------------------------------------------------
# Note: Vec module uses header-only approach - no .c files, just headers

#------------------------------------------------------------------------------
# Misc/Hash
#------------------------------------------------------------------------------
abc_add_library(abc_misc_hash OBJECT
    SOURCES
    src/misc/hash/hash.c
)

#------------------------------------------------------------------------------
# Misc/ST (Symbol table)
#------------------------------------------------------------------------------
abc_add_library(abc_misc_st OBJECT
    SOURCES
    src/misc/st/st.c
)

#------------------------------------------------------------------------------
# Misc/Extra
#------------------------------------------------------------------------------
abc_add_library(abc_misc_extra OBJECT
    SOURCES
    src/misc/extra/extraBdd.c
    src/misc/extra/extraBits.c
    src/misc/extra/extraUtil.c
    src/misc/extra/extraabs.c
    src/misc/extra/extraBitMap.c
    src/misc/extra/extraBmc.c
    src/misc/extra/extraChar.c
    src/misc/extra/extraCommand.c
    src/misc/extra/extraComplement.c
    src/misc/extra/extraConvert.c
    src/misc/extra/extraCool.c
    src/misc/extra/extraDump.c
    src/misc/extra/extraEqn.c
    src/misc/extra/extraExpr.c
    src/misc/extra/extraFact.c
    src/misc/extra/extraFile.c
    src/misc/extra/extraGen.c
    src/misc/extra/extraInt.c
    src/misc/extra/extraLoig.c
    src/misc/extra/extraMappable.c
    src/misc/extra/extraMint.c
    src/misc/extra/extraPerm.c
    src/misc/extra/extraRead.c
    src/misc/extra/extraStress.c
    src/misc/extra/extraTable.c
    src/misc/extra/extraUtil.c
    src/misc/extra/extraVerify.c
    src/misc/extra/extraVerilog.c
)

#------------------------------------------------------------------------------
# Misc/Util
#------------------------------------------------------------------------------
abc_add_library(abc_misc_util OBJECT
    SOURCES
    src/misc/util/utilAigSim.c
    src/misc/util/utilBridge.c
    src/misc/util/utilBipart.c
    src/misc/util/utilBSet.c
    src/misc/util/utilCex.c
    src/misc/util/utilColor.c
    src/misc/util/utilFile.c
    src/misc/util/utilIsop.c
    src/misc/util/utilLinear.c
    src/misc/util/utilMiniver.c
    src/misc/util/utilMulSim.c
    src/misc/util/utilNam.c
    src/misc/util/utilNet.c
    src/misc/util/utilPrefix.cpp
    src/misc/util/utilPth.c
    src/misc/util/utilSignal.c
    src/misc/util/utilSort.c
)

#------------------------------------------------------------------------------
# Misc/Tim (Timing)
#------------------------------------------------------------------------------
abc_add_library(abc_misc_tim OBJECT
    SOURCES
    src/misc/tim/timApi.c
    src/misc/tim/timBox.c
    src/misc/tim/timCell.c
    src/misc/tim/timConv.c
    src/misc/tim/timDelay.c
    src/misc/tim/timDump.c
    src/misc/tim/timInt.h
    src/misc/tim/timMan.c
    src/misc/tim/timMemory.c
    src/misc/tim/timPara.c
    src/misc/tim/timPath.c
    src/misc/tim/timPrint.c
    src/misc/tim/timRead.c
    src/misc/tim/timRing.c
    src/misc/tim/timSaw.c
    src/misc/tim/timSignal.c
    src/misc/tim/timUtil.c
    src/misc/tim/timVec.c
)

#------------------------------------------------------------------------------
# Misc/Mem (Memory)
#------------------------------------------------------------------------------
abc_add_library(abc_misc_mem OBJECT
    SOURCES
    src/misc/mem/mem.c
    src/misc/mem/memCmd.c
    src/misc/mem/memDs.c
    src/misc/mem/memFill.c
    src/misc/mem/memLib.c
    src/misc/mem/memMan.c
    src/misc/mem/memOpt.c
    src/misc/mem/memPool.c
    src/misc/mem/memRec.c
    src/misc/mem/memRing.c
    src/misc/mem/memSat.c
    src/misc/mem/memSec.c
    src/misc/mem/memShow.c
    src/misc/mem/memUtil.c
    src/misc/mem/mem Verify.c
)

#------------------------------------------------------------------------------
# Misc/Bar (Barrier)
#------------------------------------------------------------------------------
abc_add_library(abc_misc_bar OBJECT
    SOURCES
    src/misc/bar/bar.c
)

#------------------------------------------------------------------------------
# Misc/BBL
#------------------------------------------------------------------------------
abc_add_library(abc_misc_bbl OBJECT
    SOURCES
    src/misc/bbl/bbl.c
)

#------------------------------------------------------------------------------
# Misc/Parse
#------------------------------------------------------------------------------
abc_add_library(abc_misc_parse OBJECT
    SOURCES
    src/misc/parse/parse.c
)

#------------------------------------------------------------------------------
# Misc/BTOR (Bitstream)
#------------------------------------------------------------------------------
abc_add_library(abc_misc_btor OBJECT
    SOURCES
    src/misc/btor/btor.c
)

#------------------------------------------------------------------------------
# Misc/Zlib
#------------------------------------------------------------------------------
abc_add_library(abc_misc_zlib OBJECT
    SOURCES
    src/misc/zlib/adler32.c
    src/misc/zlib/compress.c
    src/misc/zlib/crc32.c
    src/misc/zlib/deflate.c
    src/misc/zlib/gzio.c
    src/misc/zlib/infback.c
    src/misc/zlib/inffast.c
    src/misc/zlib/inflate.c
    src/misc/zlib/inftrees.c
    src/misc/zlib/trees.c
    src/misc/zlib/uncompr.c
    src/misc/zlib/zutil.c
)

#------------------------------------------------------------------------------
# Misc/BZlib
#------------------------------------------------------------------------------
abc_add_library(abc_misc_bzlib OBJECT
    SOURCES
    src/misc/bzlib/blocksort.c
    src/misc/bzlib/bzlib.c
    src/misc/bzlib/compress.c
    src/misc/bzlib/crctable.c
    src/misc/bzlib/decompress.c
    src/misc/bzlib/huffman.c
    src/misc/bzlib/randtable.c
)

#------------------------------------------------------------------------------
# Misc/Espresso
#------------------------------------------------------------------------------
abc_add_library(abc_misc_espresso OBJECT
    SOURCES
    src/misc/espresso/esspresso.c
    src/misc/espresso/expand.c
    src/misc/espresso/globals.c
    src/misc/espresso/hashtable.c
    src/misc/espresso/implode.c
    src/misc/espresso/int.c
    src/misc/espresso/io.c
    src/misc/espresso/main.c
    src/misc/espresso/matrix.c
    src/misc/espresso/mincov.c
    src/misc/espresso/output.c
    src/misc/espresso/partitions.c
    src/misc/espresso/prime.c
    src/misc/espresso/rows1.c
    src/misc/espresso/signature.c
    src/misc/espresso/simplify.c
    src/misc/espresso/sparse.c
    src/misc/espresso/unate.c
)

#------------------------------------------------------------------------------
# Misc/MVC (Minimum Vertex Cover)
#------------------------------------------------------------------------------
abc_add_library(abc_misc_mvc OBJECT
    SOURCES
    src/misc/mvc/mvc.c
)

#------------------------------------------------------------------------------
# Misc/NM (Name manager)
#------------------------------------------------------------------------------
abc_add_library(abc_misc_nm OBJECT
    SOURCES
    src/misc/nm/nm.c
)

#------------------------------------------------------------------------------
# Combine all Misc submodules
#------------------------------------------------------------------------------
add_library(abc_misc OBJECT)
target_sources(abc_misc PRIVATE
    $<TARGET_OBJECTS:abc_misc_hash>
    $<TARGET_OBJECTS:abc_misc_st>
    $<TARGET_OBJECTS:abc_misc_extra>
    $<TARGET_OBJECTS:abc_misc_util>
    $<TARGET_OBJECTS:abc_misc_tim>
    $<TARGET_OBJECTS:abc_misc_mem>
    $<TARGET_OBJECTS:abc_misc_bar>
    $<TARGET_OBJECTS:abc_misc_bbl>
    $<TARGET_OBJECTS:abc_misc_parse>
    $<TARGET_OBJECTS:abc_misc_btor>
    $<TARGET_OBJECTS:abc_misc_zlib>
    $<TARGET_OBJECTS:abc_misc_bzlib>
    $<TARGET_OBJECTS:abc_misc_espresso>
    $<TARGET_OBJECTS:abc_misc_mvc>
    $<TARGET_OBJECTS:abc_misc_nm>
)
