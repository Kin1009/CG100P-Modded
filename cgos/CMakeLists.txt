# CGOS: a clone of the fx-CG100's own OS, built screen by screen from captures
# of Casio's emulator (~/dev/cg100/emu on the laptop).
cmake_minimum_required(VERSION 3.15)
project(CGOS VERSION 0.1 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

file(GLOB CGOS_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
cg100_addin(TARGET cgos FILE "CGOS.g3a" NAME "CG100+"
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  SOURCES ${CGOS_SOURCES}
  ASSETS assets/home_u0.png assets/home_u1.png assets/home_u2.png assets/home_sel.png assets/statusbar_home.png assets/calc_status.png assets/calc_tabs.png
  assets/mod_shift.png assets/mod_alpha.png assets/mod_alock.png
  assets/calc_status_deg.png assets/calc_status_gra.png
  assets/tabs_vec.png assets/tabs_mat.png assets/status_list.png
  assets/gt_header.png assets/gt_tabs_func.png assets/gt_tabs_graph.png assets/gt_buttons.png
  assets/gt_style_blue.png assets/gt_style_red.png assets/gt_style_green.png assets/gt_status_trace.png assets/gt_status_select.png assets/gt_tabs_table.png
  assets/gt_buttons_draw.png assets/gt_buttons_table.png assets/gt_header_sel.png
  assets/sys_status.png
  assets/dist_status.png assets/dist_status_res.png assets/dist_status_full.png assets/dist_tabs_select.png assets/dist_tabs_setup.png
  assets/dist_tabs_results.png assets/dist_corner.png assets/dist_icons.png assets/dist_tail.png assets/dist_poptail.png assets/dist_execute.png
  assets/stat_status.png assets/stat_tabs.png)
