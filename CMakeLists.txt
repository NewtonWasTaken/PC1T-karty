# CMakeList.txt: Projekt CMake pro PC1T-karty, sem přidejte logiku zdrojového
# kódu a definic specifickou pro projekt.
#
cmake_minimum_required (VERSION 3.10)

# Pokud je to podporováno, povolte Opětovné načítání za provozu pro kompilátory MSVC.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("PC1T-karty")

# Přidejte zdrojový kód ke spustitelnému souboru tohoto projektu.
add_executable (PC1T-karty
  "src/PC1T-karty.cpp" "src/PC1T-karty.h"
  "src/Card.h"
  "src/Deck.cpp"       "src/Deck.h"
  "src/Player.cpp"     "src/Player.h"
  "src/Table.cpp"      "src/Table.h"
    "src/Stats.cpp"      "src/Stats.h"
)

target_include_directories(PC1T-karty PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

if (MSVC)
  target_compile_options(PC1T-karty PRIVATE /utf-8)
endif()

set_property(TARGET PC1T-karty PROPERTY CXX_STANDARD 20)
set_property(TARGET PC1T-karty PROPERTY CXX_STANDARD_REQUIRED ON)

# TODO: V případě potřeby přidejte testy a cíle instalace.
