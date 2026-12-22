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
set_source_files_properties(${CGOS_MPY} PROPERTIES COMPILE_OPTIONS "-I${CMAKE_CURRENT_SOURCE_DIR}/mpy;-DNDEBUG;-w")
# V101GEOM3: a smaller build (measured on all of CG100+: 2,120 KB with -Os alone, 2,088 KB so). The four passes
# off cost code on the SH-4 at -Os; link-time optimisation only for the maths and the apps' own files (gint's is
# already so): boot, the OS hooks, the display and the crash screen (the --wrap'd calls above) stay as they were.
target_compile_options(cgos PRIVATE -fno-move-loop-invariants -fno-tree-loop-im -fno-tree-dominator-opts -fno-caller-saves)
set(CGOS_LTO "")
# (CSAIO: and the other files of the maths and the apps, for the lock, Link, the pictures and the rest that came with them)
foreach(p cas* x* geom conic* eq* dist* stat* sheet* recur* gt* bigint calc cudb* db* database dyna* eval expr fin fn_* g4e
    home homesearch lockui logos math2d matrix* memory numineq onboard prob* question settings solver sysapp usblink varmenu vars basen)
  file(GLOB f CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/${p}.c")
  list(APPEND CGOS_LTO ${f})
endforeach()
# V110FIN: not the COLD files: their text is found by the file's own object, which link-time optimisation does away with
list(FILTER CGOS_LTO EXCLUDE REGEX "/(x_formula|x_eqx|x_statnotes|x_basen|cas_cmd|catalog|x_solve|help|dblearn|homesearch|cudb|fin|fin_work|probsim|dbconst|dbtable|memory)\\.c$")
set_source_files_properties(${CGOS_LTO} PROPERTIES COMPILE_OPTIONS "-flto")
