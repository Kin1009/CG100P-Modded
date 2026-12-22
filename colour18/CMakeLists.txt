cmake_minimum_required(VERSION 3.15)
project(Colour18 VERSION 1.0 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

cg100_addin(TARGET colour18 FILE "Colour18.g3a" NAME "Colour18"
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  SOURCES src/main.c)
