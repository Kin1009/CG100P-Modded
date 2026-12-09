# CUCheck: the GINT1 calculator checks (REPORT-gint1.md, DEVICE-TODO.md "gint1:").
# Build with toolchain-gint1:  CG_TOOLCHAIN=~/dev/cg100/toolchain-gint1 ./build.sh cucheck
# (with the shared toolchain it builds too and says it needs gint-cu).
cmake_minimum_required(VERSION 3.15)
project(CUCheck VERSION 1.0 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

cg100_addin(TARGET cucheck FILE "CUCheck.g3a" NAME "CUCheck"
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  SOURCES src/main.c)
