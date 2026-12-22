# CGOS: a clone of the fx-CG100's own OS, built screen by screen from captures
# of Casio's emulator (~/dev/cg100/emu on the laptop).
cmake_minimum_required(VERSION 3.15)
project(CGOS VERSION 0.1 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

file(GLOB CGOS_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
# V110PYTHON: the Python app's interpreter (mpy/: MicroPython 1.9.4, MIT), 125 KB
file(GLOB CGOS_MPY CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/mpy/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/mpy/py/*.c")
list(APPEND CGOS_SOURCES ${CGOS_MPY} "${CMAKE_CURRENT_SOURCE_DIR}/mpy/switch.S")
cg100_addin(TARGET cgos FILE "CGOS.g3a" NAME "CG100+" GIAC ROM 3
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  # V110FIN: the text of these files is kept deflated and unpacked after HOME's first frame (src/coldstr.c): nothing in
  # them may run before that (tests/v1fintest.py 7. checks it in the simulator)
  COLD x_formula.c x_eqx.c x_statnotes.c x_basen.c cas_cmd.c catalog.c x_solve.c help.c dblearn.c
       homesearch.c cudb.c fin.c fin_work.c probsim.c dbconst.c dbtable.c memory.c DEFLATE tools/deflate.py
  SOURCES ${CGOS_SOURCES})
# THEME1: the active theme's palette goes on the way to the display (src/theme.c)
target_link_options(cgos PRIVATE -Wl,--wrap=dupdate -Wl,--wrap=cg_update_rect)
# V101CRASH: a crash and abort() leave a record for CG100P.LOG, and the crash screen is CG100+'s own (src/elog.c)
target_link_options(cgos PRIVATE -Wl,--wrap=cu_panic_show -Wl,--wrap=abort)
# (the interpreter keeps its own flags: compiled as MicroPython is, not link-time optimised)
set_source_files_properties(${CGOS_MPY} PROPERTIES COMPILE_OPTIONS "-I${CMAKE_CURRENT_SOURCE_DIR}/mpy;-DNDEBUG;-w;-fno-move-loop-invariants;-fno-tree-loop-im;-fno-tree-dominator-opts;-fno-caller-saves")
file(GLOB CGOS_OWN CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
# A smaller add-in leaves more heap. Measured (V101GEOM3, V110G3D) on all of CG100+ at -Os: the passes switched off here
# cost code on the SH-4, renaming registers saves some, and link-time optimisation saves 30 KB more (-flto=auto: 9 s a
# build). The flags must be the same in every file, or nothing is inlined from one to another. Left as they were: what
# draws or inflates against the clock (3D Graph's picture, My files' pictures, the theme's rows), and from link-time
# optimisation the --wrap'd calls above (theme, elog, boot, keywait), main, coldstr, inflate and rigcfg (its id is
# patched in the file).
set(CGOS_LTO "")
foreach(f ${CGOS_OWN})
  get_filename_component(n "${f}" NAME_WE)
  if(NOT n MATCHES "^(g3d_draw|cudb_img|theme|inflate|keywait|boot)$")
    set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-move-loop-invariants -fno-tree-loop-im -fno-tree-dominator-opts -fno-caller-saves -fmerge-all-constants -fno-tree-sra -fno-reorder-blocks -fno-tree-pre -frename-registers -fno-tree-forwprop -fno-optimize-sibling-calls)
    if(NOT n MATCHES "^(main|coldstr|elog|rigcfg)$")
      list(APPEND CGOS_LTO ${f})
    endif()
  endif()
endforeach()
# V110FIN: not the COLD files: their text is found by the file's own object, which link-time optimisation does away with
list(FILTER CGOS_LTO EXCLUDE REGEX "/(x_formula|x_eqx|x_statnotes|x_basen|cas_cmd|catalog|x_solve|help|dblearn|homesearch|cudb|fin|fin_work|probsim|dbconst|dbtable|memory)\\.c$")
set_property(SOURCE ${CGOS_LTO} APPEND PROPERTY COMPILE_OPTIONS -flto)
target_link_options(cgos PRIVATE -Wl,-O2 -flto=auto)       # (-O2: strings that end alike are one)
