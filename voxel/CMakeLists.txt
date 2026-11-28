cmake_minimum_required(VERSION 3.15)
project(BlockWld VERSION 1.0 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

cg100_addin(TARGET blockwld FILE "BlockWorld.g3a" NAME "BlockWorld"
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  SOURCES src/main.c src/game.c src/render.c src/world.c)
