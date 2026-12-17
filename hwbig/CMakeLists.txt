# V1HW: an add-in with 600 KiB of static data, more than the 512 KiB of user RAM the Casio Unlocked
# loader maps (as the fx-CG50's OS does). gint-cu v1hw's start() moves its user RAM to one 1 MiB page at
# the start of the loader's free RAM (and gives the old 512 KiB back as a heap area). HwBigF is the same
# with 3.6 MiB of constant data, too big for RAM: the loader runs it from flash (4 KiB pages mapped on
# demand), so the move is tried there too. cgos/tests/v1hwtest.py runs both in cgemu under two loaders.
# Build: CG_TOOLCHAIN=~/dev/cg100/toolchain-v1hw ./build.sh hwbig
cmake_minimum_required(VERSION 3.15)
project(HwBig VERSION 1.0 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

cg100_addin(TARGET hwbig FILE "HwBig.g3a" NAME "HwBig"
  ICON_UNS ../hello/assets/icon-uns.png ICON_SEL ../hello/assets/icon-sel.png
  SOURCES src/main.c)
cg100_addin(TARGET hwbigf FILE "HwBigF.g3a" NAME "HwBigF"
  ICON_UNS ../hello/assets/icon-uns.png ICON_SEL ../hello/assets/icon-sel.png
  SOURCES src/main.c)
target_compile_definitions(hwbigf PRIVATE HWBIG_FLASH=1)
