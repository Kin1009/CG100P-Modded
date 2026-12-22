# CGOS: a clone of the fx-CG100's own OS, built screen by screen from captures
# of Casio's emulator (~/dev/cg100/emu on the laptop).
cmake_minimum_required(VERSION 3.15)
project(CGOS VERSION 0.1 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

file(GLOB CGOS_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
cg100_addin(TARGET cgos FILE "CGOS.g3a" NAME "CG100+" GIAC
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  # V110FIN: the text of these files is kept deflated and unpacked after HOME's first frame (src/coldstr.c): nothing in
  # them may run before that (tests/v1fintest.py 7. checks it in the simulator)
  COLD x_formula.c x_eqx.c x_statnotes.c x_basen.c cas_cmd.c catalog.c DEFLATE tools/deflate.py
  SOURCES ${CGOS_SOURCES})
# THEME1: the active theme's palette goes on the way to the display (src/theme.c)
target_link_options(cgos PRIVATE -Wl,--wrap=dupdate -Wl,--wrap=cg_update_rect)
# V101CRASH: a crash and abort() leave a record for CG100P.LOG, and the crash screen is CG100+'s own (src/elog.c)
target_link_options(cgos PRIVATE -Wl,--wrap=cu_panic_show -Wl,--wrap=abort)

