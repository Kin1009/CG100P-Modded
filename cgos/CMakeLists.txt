# CGOS: a clone of the fx-CG100's own OS, built screen by screen from captures
# of Casio's emulator (~/dev/cg100/emu on the laptop).
cmake_minimum_required(VERSION 3.15)
project(CGOS VERSION 0.1 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

file(GLOB CGOS_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
cg100_addin(TARGET cgos FILE "CGOS.g3a" NAME "CG100+" GIAC
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  SOURCES ${CGOS_SOURCES})
# V110G3D: the forms' tables of texts, deflated (src/tables.h)
set(tabs "${CMAKE_CURRENT_BINARY_DIR}/tables_packed.h")
add_custom_command(OUTPUT "${tabs}"
  COMMAND python3 "${CMAKE_CURRENT_SOURCE_DIR}/tools/mktables.py" "${CMAKE_C_COMPILER}" "${tabs}"
  DEPENDS tools/mktables.py tools/deflate.py src/x_eqx_tab.h src/x_formula_tab.h src/catalog_tab.h src/x_statnotes_tab.h src/x_formula.h src/x_eqx.h src/x_solve.h src/tables.h
  COMMENT "The forms' tables, deflated")
set_source_files_properties(src/tables.c PROPERTIES OBJECT_DEPENDS "${tabs}")
# V110G3D: CGOS.g3a must stay under 2 MiB. What makes code longer to make loops shorter (30 KB of it) is left out,
# but for the files that draw, evaluate or inflate: those keep it.
set(FAST boot calc cudb_img eval fn_num g3d_draw gt_exact gt_graph home inflate keywait math2d numfmt osfont popup probsim theme)
foreach(f ${CGOS_SOURCES})
  get_filename_component(n "${f}" NAME_WE)
  if(NOT n IN_LIST FAST)
    set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-tree-loop-im -fno-move-loop-invariants
      -fno-caller-saves -fno-tree-dominator-opts -fipa-pta -fno-ipa-sra -fmerge-all-constants)
  endif()
endforeach()
# THEME1: the active theme's palette goes on the way to the display (src/theme.c)
target_link_options(cgos PRIVATE -Wl,--wrap=dupdate -Wl,--wrap=cg_update_rect)
# V101CRASH: a crash and abort() leave a record for CG100P.LOG, and the crash screen is CG100+'s own (src/elog.c)
target_link_options(cgos PRIVATE -Wl,--wrap=cu_panic_show -Wl,--wrap=abort)

