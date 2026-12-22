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
cg100_addin(TARGET eact FILE "EACT.g3a" NAME "eActivity" GIAC
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  SOURCES src/main.c ${EACT_SOURCES})
target_include_directories(eact PRIVATE "${CGOS}")
# as cgos: the active theme's palette goes on the way to the display (theme.c)
target_link_options(eact PRIVATE -Wl,--wrap=dupdate -Wl,--wrap=cg_update_rect)
