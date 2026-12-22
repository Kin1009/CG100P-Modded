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
# THEME1: the active theme's palette goes on the way to the display (src/theme.c)
target_link_options(cgos PRIVATE -Wl,--wrap=dupdate -Wl,--wrap=cg_update_rect)
# V101CRASH: a crash and abort() leave a record for CG100P.LOG, and the crash screen is CG100+'s own (src/elog.c)
target_link_options(cgos PRIVATE -Wl,--wrap=cu_panic_show -Wl,--wrap=abort)
# CGOS.g3a must stay under 2 MiB. Measured (V101GEOM3, V110G3D) on all of CG100+ at -Os: the passes switched off here
# cost code on the SH-4, renaming registers saves some, and link-time optimisation saves 30 KB more (2,124 KB without
# it, 2,087 KB so; -flto=auto: 9 s a build). The flags must be the same in every file, or nothing is inlined from one
# to another. Left as they were: what draws or inflates against the clock (3D Graph's picture, My files' pictures, the
# theme's rows), and from link-time optimisation the --wrap'd calls below (theme, elog, boot, keywait), main and
# rigcfg (its id is patched in the file).
foreach(f ${CGOS_SOURCES})
  get_filename_component(n "${f}" NAME_WE)
  if(NOT n MATCHES "^(g3d_draw|cudb_img|theme|inflate|keywait|boot)$")
    set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-move-loop-invariants -fno-tree-loop-im -fno-tree-dominator-opts -fno-caller-saves -fmerge-all-constants -fno-tree-sra -fno-reorder-blocks -fno-tree-pre -frename-registers -fno-tree-forwprop)
    if(NOT n MATCHES "^(boot|main|theme|elog|keywait|rigcfg)$")
      set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -flto)
    endif()
  endif()
endforeach()
target_link_options(cgos PRIVATE -Wl,-O2 -flto=auto)       # (-O2: strings that end alike are one)
