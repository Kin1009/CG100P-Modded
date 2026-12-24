# CGOS: a clone of the fx-CG100's own OS, built screen by screen from captures
# of Casio's emulator (~/dev/cg100/emu on the laptop).
cmake_minimum_required(VERSION 3.15)
project(CGOS VERSION 0.1 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

file(GLOB CGOS_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
# V200CS: Computer Science (AQA 7517). The build copied to RAM is full (0x370000 bytes): it has the number tools, which Base-N's
# TOOLS opens too, and not the other seven topics (83 KB too many, 24 Dec). The builds that run from flash have them all.
# CG_CS=1 or 0 (environment) says otherwise
set(CGOS_CS "")
if(DEFINED ENV{CG_CS})
  set(cs "$ENV{CG_CS}")
elseif(DEFINED ENV{CG_GIAC} OR DEFINED ENV{CG_ROM_MIB})
  set(cs 1)
else()
  set(cs 0)
endif()
if(cs)
  set(CGOS_CS cs_bool.c cs_prog.c cs_algo.c cs_data.c cs_theory.c cs_net.c cs_facts.c)
  add_compile_definitions(CG_CS=1)
else()
  list(FILTER CGOS_SOURCES EXCLUDE REGEX "/cs_[a-z]+\\.c$")
  add_compile_definitions(CG_CS=0)
endif()
# V110PYTHON: the Python app's interpreter (mpy/: MicroPython 1.9.4, MIT), 125 KB
file(GLOB CGOS_MPY CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/mpy/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/mpy/py/*.c")
# PY129: ... and the one of the + (mpy129/: MicroPython 1.29, MIT); mpy129/rename.h keeps their names apart
file(GLOB CGOS_MPY129 CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/py/*.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/extmod/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/shared/*/*.c")
# (tests/v101tlbtest.py's build has the first one only: it is about the add-in in RAM, and its own code on top leaves no room for both)
if(DEFINED ENV{CG_CODEMAP_TEST})
  set(CGOS_MPY129 "")
  add_compile_definitions(CG_NO_PY129=1)
endif()
list(APPEND CGOS_SOURCES ${CGOS_MPY} ${CGOS_MPY129} "${CMAKE_CURRENT_SOURCE_DIR}/mpy/switch.S")
cg100_addin(TARGET cgos FILE "CGOS.g3a" NAME "CG100+" GIAC ROM 4
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  # V110FIN, V110G3D: the text of these files, and of every file that is link-time optimised (all but a few, below), is
  # kept deflated and unpacked before main() (src/coldstr.c, a constructor): nothing of theirs may run before that
  # (tests/v1fintest.py 7. checks it)
  COLD x_statnotes.c cas_cmd.c help.c settings.c homesearch.c DEFLATE tools/deflate.py
  # imp2: ... and the text of these after the first screen (src/coldstr.h says what they have to do for it), 386 KB kept as 148 KB. It is
  # on the heap, not static RAM. Without it both Pythons and the sciences are too much for RAM, and from flash every save takes longer
  LATE catalog.c x_solve.c x_eqx.c x_formula.c x_mech.c x_alg.c sci.c sci_mr.c sci_chem.c sci_bio.c sci_phys.c
    cs.c x_basen.c ${CGOS_CS}
    # V200CS: the two Pythons' messages and names (16 KB): src/py_run.c is the only way into them, and unpacks first
    qstr.c objstr.c compile.c runtime.c objtype.c obj.c argcheck.c lexer.c bc.c
  SOURCES ${CGOS_SOURCES})
# THEME1: the active theme's palette goes on the way to the display (src/theme.c)
target_link_options(cgos PRIVATE -Wl,--wrap=dupdate -Wl,--wrap=cg_update_rect)
# V101CRASH: a crash and abort() leave a record for CG100P.LOG, and the crash screen is CG100+'s own (src/elog.c)
target_link_options(cgos PRIVATE -Wl,--wrap=cu_panic_show -Wl,--wrap=abort)
set_source_files_properties(${CGOS_MPY} PROPERTIES COMPILE_OPTIONS "-I${CMAKE_CURRENT_SOURCE_DIR}/mpy;-DNDEBUG;-w")
if(CGOS_MPY129)
  set_source_files_properties(${CGOS_MPY129} PROPERTIES COMPILE_OPTIONS "-I${CMAKE_CURRENT_SOURCE_DIR}/mpy129;-DNDEBUG;-w")
  foreach(f vm gc map mpz runtime obj objfun)      # PY129: what every step of a script goes through, for speed
    set_property(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/mpy129/py/${f}.c" APPEND PROPERTY COMPILE_OPTIONS -O2)
  endforeach()
endif()
# A small build loads faster and leaves the heap more (up to 0x370000 bytes of code the loader copies it to RAM, a larger one runs from flash). Measured (V101GEOM3, V110G3D) on all of CG100+ at -Os: the passes switched off here
# cost code on the SH-4, renaming registers saves some, and link-time optimisation saves 30 KB more (-flto=auto: 9 s a
# build) and has all the text deflated (105 KB more). The flags must be the same in every file, or nothing is inlined
# from one to another. Left as they were: what draws or inflates against the clock (3D Graph's picture, My files'
# pictures, the theme's rows, the power-off effects), and from link-time optimisation the --wrap'd calls above (theme, elog, boot, keywait),
# what runs before the text is unpacked (main, coldstr, inflate) and rigcfg (its id is patched in the file).
# V110AUDITGRAPH: and x_formula (24 KB of text), left as it is: unpacking it made the start 5 to 10 ms longer
# V110FMPURE: and x_solve, for the same reason (the Further types' text: 25 ms)
# V110FMMECH: and x_eqx and catalog, the forms' and the search's text (80 KB, 50 KB more in the file): with 25 more types a key
# pressed at once after a long off was heard 20 ms later (v200snaptest)
# 23 Dec: and the sciences (sci*.c), x_mech and x_alg: unpacked text is static RAM, and with theirs it went 84 KB past the 512 KiB the loader
# maps (tests/v101tlbtest.py); a file whose text is large belongs here, not in the unpacked part
# V200KINBIG: and x_statnotes: the optimiser put it in the part gint's start is in, whose text has to stay unpacked (lib/coldlink.py),
# 9 KB of sentences with it. On its own its text is packed like the other COLD files' (4.5 KB smaller)
# V110PYTHON: not the interpreter (mpy/): it keeps its own flags, and its stack switch is no code to move about
set(CGOS_OWN ${CGOS_SOURCES})
list(REMOVE_ITEM CGOS_OWN ${CGOS_MPY} ${CGOS_MPY129} "${CMAKE_CURRENT_SOURCE_DIR}/mpy/switch.S")
foreach(f ${CGOS_OWN})
  get_filename_component(n "${f}" NAME_WE)
  if(NOT n MATCHES "^(g3d_draw|cudb_img|fxdraw|theme|inflate|keywait|boot)$")
    set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -fno-move-loop-invariants -fno-tree-loop-im -fno-tree-dominator-opts -fno-caller-saves -fmerge-all-constants -fno-tree-sra -fno-reorder-blocks -fno-tree-pre -frename-registers -fno-tree-forwprop -fno-optimize-sibling-calls)
    if(NOT n MATCHES "^(boot|main|coldstr|inflate|theme|elog|keywait|rigcfg|x_formula|x_solve|x_eqx|catalog|x_mech|x_alg|sci|sci_chem|sci_bio|sci_phys|sci_mr|x_statnotes|x_basen|cs|cs_bool|cs_prog|cs_algo|cs_data|cs_theory|cs_net|cs_facts)$")
      set_property(SOURCE "${f}" APPEND PROPERTY COMPILE_OPTIONS -flto)
    endif()
  endif()
endforeach()
# 23 Dec: the forms' and tools' small helpers are called, not copied into each caller: 16 KB less in x_solve alone. Not in what
# draws or reads keys, where a call costs something
foreach(n x_solve x_eqx x_formula x_mech x_alg sci sci_mr sci_chem sci_bio sci_phys)
  set_property(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/${n}.c" APPEND PROPERTY COMPILE_OPTIONS -fno-inline-small-functions)
endforeach()
target_link_options(cgos PRIVATE -Wl,-O2 -flto=auto)       # (-O2: strings that end alike are one)
# Every build links two or three times (lib/coldlink.py): a part whose code is the same is not compiled again, in those and in
# the next build of this folder. The file is the same byte for byte (23 Dec)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/lto")
target_link_options(cgos PRIVATE "-flto-incremental=${CMAKE_CURRENT_BINARY_DIR}/lto")
