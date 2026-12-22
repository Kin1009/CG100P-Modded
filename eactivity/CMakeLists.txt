# EACT2: eActivity, an add-in of its own that CG100+ opens from its cell on HOME (cgos/src/home.c). It is
# CG100+'s own code with another main(): the maths, the graphs and the apps behind the strips are the same
# files, and what neither eActivity nor a strip uses is dropped by the linker (--gc-sections).
# Build it together with CG100+: both read and write CG100P.VAR and the settings file.
cmake_minimum_required(VERSION 3.15)
project(EACT VERSION 1.0 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

set(CGOS "${CMAKE_CURRENT_SOURCE_DIR}/../cgos/src")
file(GLOB EACT_SOURCES CONFIGURE_DEPENDS "${CGOS}/*.c")
list(REMOVE_ITEM EACT_SOURCES "${CGOS}/main.c" "${CGOS}/home.c")
cg100_addin(TARGET eact FILE "EACT.g3a" NAME "eActivity" GIAC ROM 3
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  # as cgos: these files' text is kept deflated, and unpacked by assets_unpack_rest() (src/main.c calls it before eActivity)
  COLD x_formula.c x_eqx.c x_statnotes.c x_basen.c cas_cmd.c catalog.c x_solve.c help.c dblearn.c
       homesearch.c cudb.c fin.c fin_work.c probsim.c dbconst.c dbtable.c memory.c DEFLATE ../cgos/tools/deflate.py
  SOURCES src/main.c ${EACT_SOURCES})
target_include_directories(eact PRIVATE "${CGOS}")
# as cgos: the active theme's palette goes on the way to the display (theme.c)
target_link_options(eact PRIVATE -Wl,--wrap=dupdate -Wl,--wrap=cg_update_rect)
# ... a crash and abort() leave a record for CG100P.LOG (elog.c)
target_link_options(eact PRIVATE -Wl,--wrap=cu_panic_show -Wl,--wrap=abort)
# ... and the same options and link-time optimisation, for the size (cgos/CMakeLists.txt says what each is worth)
target_compile_options(eact PRIVATE -fno-move-loop-invariants -fno-tree-loop-im -fno-tree-dominator-opts -fno-caller-saves)
set(EACT_LTO "")
foreach(p cas* x* geom conic* eq* dist* stat* sheet* recur* gt*)
  file(GLOB f CONFIGURE_DEPENDS "${CGOS}/${p}.c")
  list(APPEND EACT_LTO ${f})
endforeach()
list(FILTER EACT_LTO EXCLUDE REGEX "/(x_formula|x_eqx|x_statnotes|x_basen|cas_cmd|catalog|x_solve|help|dblearn|homesearch|cudb|fin|fin_work|probsim|dbconst|dbtable|memory)\\.c$")
set_source_files_properties(${EACT_LTO} PROPERTIES COMPILE_OPTIONS "-flto")
