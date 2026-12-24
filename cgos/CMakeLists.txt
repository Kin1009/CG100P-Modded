# CGOS: a clone of the fx-CG100's own OS, built screen by screen from captures
# of Casio's emulator (~/dev/cg100/emu on the laptop).
cmake_minimum_required(VERSION 3.15)
project(CGOS VERSION 0.1 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

file(GLOB CGOS_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
# V200CS: Computer Science (AQA 7517). The build copied to RAM is full (0x370000 bytes): it has the number tools, which Base-N's
# TOOLS opens too, and not the other seven topics (83 KB too many, 24 Dec). The builds that run from flash have them all.
# CG_CS=1 or 0 (environment) says otherwise
set(CGOS_CS "")
if(DEFINED ENV{CG_CS})
  set(cs "$ENV{CG_CS}")
elseif(DEFINED ENV{CG_GIAC} OR DEFINED ENV{CG_ROM_MIB})
  set(cs 1)
else()
  set(cs 0)
endif()
if(cs)
  set(CGOS_CS cs_bool.c cs_prog.c cs_algo.c cs_data.c cs_theory.c cs_net.c cs_facts.c)
  add_compile_definitions(CG_CS=1)
else()
  list(FILTER CGOS_SOURCES EXCLUDE REGEX "/(cs|dm)_[a-z]+\\.c$")          # V200DISC: Discrete (dm_*.c) is on the same screens and goes with it
  add_compile_definitions(CG_CS=0)
endif()
# V110PYTHON: the Python app's interpreter (mpy/: MicroPython 1.9.4, MIT), 125 KB
file(GLOB CGOS_MPY CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/mpy/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/mpy/py/*.c")
# PY129: ... and the one of the + (mpy129/: MicroPython 1.29, MIT); mpy129/rename.h keeps their names apart
file(GLOB CGOS_MPY129 CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/py/*.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/extmod/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/shared/*/*.c")
# (tests/v101tlbtest.py's build has the first one only: it is about the add-in in RAM, and its own code on top leaves no room for both)
set(CGOS_PYPLUS pyplus=mpy129/*.obj)      # (its constants are a pack: LATE, below)
if(DEFINED ENV{CG_CODEMAP_TEST})
  set(CGOS_MPY129 "")
  set(CGOS_PYPLUS "")
  add_compile_definitions(CG_NO_PY129=1)
endif()
list(APPEND CGOS_SOURCES ${CGOS_MPY} ${CGOS_MPY129} "${CMAKE_CURRENT_SOURCE_DIR}/mpy/switch.S")
cg100_addin(TARGET cgos FILE "CGOS.g3a" NAME "CG100+" GIAC ROM 3 ROM_K 3520
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  # V110FIN, V110G3D: the text of these files, and of every file that is link-time optimised (all but a few, below), is
  # kept deflated and unpacked before main() (src/coldstr.c, a constructor): nothing of theirs may run before that
  # (tests/v1fintest.py 7. checks it)
  COLD conic.c cas_cmd.c help.c settings.c homesearch.c DEFLATE tools/deflate.py
  # all the constants of these files, tables too, deflated: each pack is unpacked the first time its app (or for the
  # science forms, HOME's search too) is opened (src/coldstr.h)
  LATE sci=src/sci.c.obj,src/sci_mr.c.obj lab=src/sci_chem.c.obj,src/sci_bio.c.obj phys=src/sci_phys.c.obj solve=src/x_solve.c.obj,src/x_eqx.c.obj,src/x_alg.c.obj,src/x_mech.c.obj catalog=src/catalog.c.obj formula=src/x_formula.c.obj,src/x_freebody.c.obj notes=src/x_statnotes.c.obj python=mpy/*.obj ${CGOS_PYPLUS} cs=src/cs.c.obj,src/cs_*.c.obj,src/x_basen.c.obj
  # the largest of them take turns in one area (src/coldstr.h: what that asks of the code), in memory of the heap: the static RAM
  # is 512 KiB for all, and with this area in it there were 990 (tests/latetest.py looks)
  # the area may have SHARE_ROOM bytes: it is RAM the heap for Python doesn't get. A pack that needs more ends the build: make
  # it smaller, or give the area more if the heap can spare it
  SHARE solve lab phys
  SHARE_ROOM 425984
  # these too, each in a place of its own there; the other packs are static RAM. (The interpreters first: the power-off draws three
  # frames in the area, the third over these, which nothing is in the middle of unless a program runs, and over what follows them, which
  # it unpacks again: the smaller ones, so that this is quick: src/coldstr.c, late_lend)
  HEAP python pyplus formula cs catalog
  # and in the packs of these their code (src/coldstr.h)
  LATE_CODE solve=src/x_alg.c.obj,src/x_mech.c.obj lab=src/sci_chem.c.obj,src/sci_bio.c.obj phys=src/sci_phys.c.obj cs=src/x_basen.c.obj
  SOURCES ${CGOS_SOURCES})
# THEME1: the active theme's palette goes on the way to the display (src/theme.c)
target_link_options(cgos PRIVATE -Wl,--wrap=dupdate -Wl,--wrap=cg_update_rect)
# V101CRASH: a crash and abort() leave a record for CG100P.LOG, and the crash screen is CG100+'s own (src/elog.c)
target_link_options(cgos PRIVATE -Wl,--wrap=cu_panic_show -Wl,--wrap=abort)
set_source_files_properties(${CGOS_MPY} PROPERTIES COMPILE_OPTIONS "-I${CMAKE_CURRENT_SOURCE_DIR}/mpy;-DNDEBUG;-w;-fno-merge-constants")
if(CGOS_MPY129)
  set_source_files_properties(${CGOS_MPY129} PROPERTIES COMPILE_OPTIONS "-I${CMAKE_CURRENT_SOURCE_DIR}/mpy129;-DNDEBUG;-w;-fno-merge-constants")
  foreach(f vm gc map mpz runtime obj objfun)      # PY129: what every step of a script goes through, for speed
    set_property(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/py/${f}.c" APPEND PROPERTY COMPILE_OPTIONS -O2)
  endforeach()
endif()
# A small build loads faster and leaves the heap more (the limit is 3548 KiB). Measured (V101GEOM3, V110G3D) on all of CG100+ at -Os: the passes switched off here
# cost code on the SH-4, renaming registers saves some, and link-time optimisation saves 30 KB more (-flto=auto: 9 s a
# build) and has all the text deflated (105 KB more). The flags must be the same in every file, or nothing is inlined
# from one to another. Left as they were: what draws or inflates against the clock (3D Graph's picture, My files'
# pictures, the theme's rows, the power-off effects), and from link-time optimisation the --wrap'd calls above (theme, elog, boot, keywait),
# what runs before the text is unpacked (main, coldstr, inflate) and rigcfg (its id is patched in the file).
# And the LATE files (x_formula, x_freebody, x_solve, x_eqx, x_alg, x_mech, x_statnotes, the science forms): unpacking theirs at the start made that longer (V110FMPURE:
# the Further types' text: 25 ms)
# V110FMMECH: and catalog, the search's text: with it a key pressed at once after a long off was heard 20 ms later (v200snaptest)
# V110PYTHON: not the interpreter (mpy/): it keeps its own flags, and its stack switch is no code to move about
set(CGOS_OWN ${CGOS_SOURCES})
list(REMOVE_ITEM CGOS_OWN ${CGOS_MPY} ${CGOS_MPY129} "${CMAKE_CURRENT_SOURCE_DIR}/mpy/switch.S")
foreach(f ${CGOS_OWN})
  get_filename_component(n "${f}" NAME_WE)
  if(NOT n MATCHES "^(g3d_draw|cudb_img|fxdraw|theme|inflate|keywait|boot)$")
    set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-move-loop-invariants -fno-tree-loop-im -fno-tree-dominator-opts -fno-caller-saves -fmerge-all-constants -fno-tree-sra -fno-reorder-blocks -fno-tree-pre -frename-registers -fno-tree-forwprop -fno-optimize-sibling-calls)
    if(n MATCHES "^(sci.*|x_formula|x_freebody|x_solve|x_eqx|x_alg|x_mech|x_statnotes|catalog|cs|cs_.*|x_basen)$")          # (LATE, above)
      set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-merge-constants -fno-guess-branch-probability)
      if(NOT n MATCHES "^(x_formula|sci_chem|sci_bio|sci_phys)$")          # (1 KB less; x_formula: 0.1 KB more; the others: LATE_CODE, below)
        set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-tree-fre)
      endif()
      if(n STREQUAL "x_solve")          # (its inliner's choices: 1.2 KB less, 17 KB before edx-fix4's helpers were noinline)
        set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-ipa-sra -fno-inline-functions-called-once)
      endif()
      if(NOT n MATCHES "^(x_freebody|catalog)$")  # (forms: 13 KB less; what they reckon with is in the cas, eval and distmath files)
        set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-inline-small-functions)
      endif()
      if(n MATCHES "^(x_solve|x_eqx|x_mech|catalog)$")
        set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-tree-sink -fno-tree-copy-prop)
      endif()
      if(n STREQUAL "x_alg")
        set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-ipa-sra -fno-inline-functions-called-once)
      endif()
      if(n MATCHES "^sci_(chem|bio|phys)$")  # (LATE_CODE: what deflates best, not what is shortest: 13 KB more code, 12 KB less in the file)
        set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-schedule-insns2 -fno-rename-registers -fno-delayed-branch -fno-tree-tail-merge)
      endif()
    elseif(NOT n MATCHES "^(boot|main|coldstr|inflate|theme|elog|keywait|rigcfg)$")
      set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -flto)
    endif()
  endif()
endforeach()
target_link_options(cgos PRIVATE -Wl,-O2 -flto=auto)       # (-O2: strings that end alike are one)
# Every build links two or three times (lib/coldlink.py): a part whose code is the same is not compiled again, in those and in
# the next build of this folder. The file is the same byte for byte (23 Dec)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/lto")
target_link_options(cgos PRIVATE "-flto-incremental=${CMAKE_CURRENT_BINARY_DIR}/lto")
