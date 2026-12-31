cmake_minimum_required(VERSION 3.20)

# ============================================================================
# Test Drive Overdrive (race) - Static Recompilation
#
# Copy this template to your game project root and customize:
#   1. Change the project name below
#   2. Set XBOXRECOMP_DIR to where you cloned xboxrecomp
#   3. Adjust source file lists as you add game-specific code
#   4. Add any game-specific compile definitions or link libraries
# ============================================================================

project(tdgame_recomp C)

# What the processor really runs, from recorded play (docs/PORT.md, "Recorded
# play"): the compiler lays the code out by it. TD_PGO=generate builds the
# recording program. Without the file the build is the same but slower.
set(TD_PGO "" CACHE STRING "generate: record a profile")
set(TD_PROFILE ${CMAKE_CURRENT_SOURCE_DIR}/config/play.profdata)
if(TD_PGO STREQUAL "generate")
    add_compile_options(-fprofile-generate)
    add_link_options(-fprofile-generate)
    add_compile_definitions(TD_PGO_RECORD)
elseif(EXISTS ${TD_PROFILE})
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${TD_PROFILE})
    add_compile_options(-fprofile-use=${TD_PROFILE}
                        "SHELL:-mllvm -static-func-full-module-prefix=0"
                        -Wno-profile-instr-out-of-date -Wno-profile-instr-unprofiled
                        -Wno-backend-plugin)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Common definitions
add_compile_definitions(
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

# ── xboxrecomp toolkit ──────────────────────────────────────────
#
# Option A: xboxrecomp as a subdirectory (simplest)
#   Place xboxrecomp/ next to your game project and use a relative path.
#
# Option B: find_package (if you install xboxrecomp system-wide)
#   find_package(xboxrecomp REQUIRED)
#
# Adjust this path to point to your xboxrecomp clone:
set(XBOXRECOMP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../xboxrecomp" CACHE PATH
    "Path to the xboxrecomp toolkit root directory")

# Off Windows, xbox_kernel links OpenSSL::Crypto PUBLIC but finds it inside its
# own subdirectory, where the imported target stays invisible to this
# executable ("target not found" for OpenSSL::Crypto). Finding it here first
# puts it in scope for both.
if(NOT WIN32)
    find_package(OpenSSL REQUIRED)
endif()

# The toolkit's enhancements layer (render scale, present filter,
# fullscreen, pacing, the in-game menu, mods; config/config.toml over
# config.default.toml beside the executable). ON for every game, every key
# stock by default; set before add_subdirectory, whose option() would
# otherwise default it OFF. Not FORCE, so -DXBOXRECOMP_ENHANCE=OFF builds a
# layer-free binary for A/B.
set(XBOXRECOMP_ENHANCE ON CACHE BOOL
    "Build the enhancements layer (config.toml, RECOMP_RENDER_SCALE, ...)")

# Test Drive Overdrive's PC port: the window, audio and input go through
# SDL3 on Windows too (XBOXRECOMP_WIN_SDL3, the toolkit's SDL host). SDL3
# comes from third_party/SDL3, built from source by scripts/build_sdl3.ps1
# with the same llvm-mingw toolchain; SDL3.dll is copied beside the exe.
if(WIN32)
    set(XBOXRECOMP_WIN_SDL3 ON CACHE BOOL
        "Windows: window, audio and input through SDL3")
    # The frontend's workbench builds SDL3 (../td2002/scripts/build_sdl3.ps1);
    # the race image links the same build.
    if(XBOXRECOMP_WIN_SDL3 AND NOT SDL3_DIR
       AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/../td2002/third_party/SDL3/lib/cmake/SDL3)
        set(SDL3_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../td2002/third_party/SDL3/lib/cmake/SDL3
            CACHE PATH "SDL3's CMake package")
    endif()
    # Found here, before the toolkit's own find_package, so the imported
    # targets are visible to this directory too (the DLL copy below).
    if(XBOXRECOMP_WIN_SDL3)
        find_package(SDL3 3.2 CONFIG REQUIRED)
    endif()
endif()

# The DSP emulator stays out: running the console's effect programs on it lost
# every sound the game sends through a submix (engines, tyres, 3D sounds). The
# toolkit's own C mix plays them all. A normal variable, over any cached value.
set(XBOXRECOMP_APU_DSP OFF)

# Add xboxrecomp as a subdirectory -- this builds all 6 runtime libraries
# and provides the 'xboxrecomp' umbrella target to link against.
# The Vulkan renderer's headers: the ones SDL3's sources carry.
if(UNIX AND NOT APPLE)
    # The same Vulkan renderer on Linux (the Steam Deck build).
    set(XBOXRECOMP_VK_POSIX ON CACHE BOOL "Linux: build the Vulkan backend")
endif()
if(WIN32 OR XBOXRECOMP_VK_POSIX)
    set(XBOXRECOMP_VULKAN_HEADERS
        ${CMAKE_CURRENT_SOURCE_DIR}/../td2002/third_party/SDL3-src/src/video/khronos
        CACHE PATH "Directory holding vulkan/vulkan.h")
endif()
add_subdirectory(${XBOXRECOMP_DIR} ${CMAKE_BINARY_DIR}/xboxrecomp)

# ── Recompiled game executable ──────────────────────────────────

# Collect generated recompiled code.
# The recomp pipeline outputs files into src/recomp/gen/.
# With --split 1000, you get gen_0000.c, gen_0001.c, etc.
# CONFIGURE_DEPENDS so re-running the recompiler picks up added/removed files
# without a manual re-configure. A plain GLOB is evaluated once at configure
# time, so a newly generated file (an extra chunk, recomp_stubs_unresolved.c)
# is silently left out of the build and shows up as unresolved externals.
file(GLOB RECOMP_GEN_SOURCES CONFIGURE_DEPENDS "src/recomp/gen/*.c")

# Core game sources
set(GAME_SOURCES
    src/main.c
    src/recomp_manual.c
    src/td_hud.c
    ../td2002/src/td_controls.c
    ../td2002/src/td_cars.c
    ../td2002/src/td_music.c
    # Add game-specific sources here, e.g.:
    # src/asset_loader.c
    # src/custom_renderer.c
)

# The recomp pipeline also generates a dispatch header and function declarations.
# These are included by the generated .c files:
#   src/recomp/gen/recomp_funcs.h    - extern declarations for all recompiled functions
#   src/recomp/recomp_dispatch.h     - binary search dispatch table
#   src/recomp/recomp_types.h        - register model, ICALL macros, MEM helpers

# WIN32 selects the GUI subsystem on Windows and is ignored elsewhere, so the
# macOS build is a plain console executable.
add_executable(${PROJECT_NAME} WIN32
    ${GAME_SOURCES}
    ${RECOMP_GEN_SOURCES}
)

# Link against the xboxrecomp umbrella target (all 6 runtime libraries)
target_link_libraries(${PROJECT_NAME} PRIVATE xboxrecomp)

# The enhancements layer, while XBOXRECOMP_ENHANCE is on (above): main.c's
# host_enhance_init then loads it, recomp_manual.c's mod frame runs the mods,
# and without it both build as before.
if(TARGET xbox_enhance)
    target_link_libraries(${PROJECT_NAME} PRIVATE xbox_enhance)
endif()

# The option defaults the layer reads beside the executable, once the game
# has a packaging/config.default.toml (the template ships none). Copied at
# build time, as a file that depends on packaging/config.default.toml, so a
# developer build has the defaults layer and an edit of the file refreshes
# it; a bundle stages the file itself (xbr package).
if(EXISTS ${CMAKE_SOURCE_DIR}/packaging/config.default.toml)
    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/config.default.toml
        COMMAND ${CMAKE_COMMAND} -E copy
                ${CMAKE_SOURCE_DIR}/packaging/config.default.toml
                ${CMAKE_CURRENT_BINARY_DIR}/config.default.toml
        DEPENDS ${CMAKE_SOURCE_DIR}/packaging/config.default.toml
        COMMENT "config.default.toml beside ${PROJECT_NAME}")
    add_custom_target(${PROJECT_NAME}_config_default ALL
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/config.default.toml)
    add_dependencies(${PROJECT_NAME} ${PROJECT_NAME}_config_default)
endif()

# SDL3.dll beside the executable (XBOXRECOMP_WIN_SDL3).
if(WIN32 AND XBOXRECOMP_WIN_SDL3)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:SDL3::SDL3-shared> $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMENT "SDL3.dll beside ${PROJECT_NAME}")
endif()

# Include paths for generated recomp headers
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../td2002/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/recomp
    ${XBOXRECOMP_DIR}/include
)

# Windows SDK libraries needed at link time. Other hosts get graphics (SDL3,
# Metal), input and crypto through the xboxrecomp targets and need nothing
# extra here.
#
# The executable stays unstripped on every host: the fault handler names the
# generated function a crash happened in from the symbol table (dbghelp on
# Windows, dladdr elsewhere). macOS needs no -export_dynamic for that, only no
# strip -x / -Wl,-x.
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        d3d11
        dxgi
        dxguid
        $<IF:$<BOOL:${MINGW}>,xinput1_4,xinput>
        winmm
        # Lets the fault handler resolve the host RIP back to the generated
        # function's symbol, i.e. to the guest function that faulted.
        dbghelp
    )
endif()

# MSVC-specific: large address aware, increase section limit for big generated files
if(MSVC)
    target_link_options(${PROJECT_NAME} PRIVATE
        /LARGEADDRESSAWARE
    )
    # The generated code files can be very large. Increase object file section limit.
    target_compile_options(${PROJECT_NAME} PRIVATE /bigobj)
endif()

# The lifter writes compares as `if ((a == b))`, which Clang (Apple clang and
# llvm-mingw alike) flags as -Wparentheses-equality once per site: tens of
# thousands of warnings a full build, burying the real ones. Generated code
# only.
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    set_property(SOURCE ${RECOMP_GEN_SOURCES} APPEND PROPERTY
        COMPILE_OPTIONS -Wno-parentheses-equality)
endif()

# ── Game-specific additions ─────────────────────────────────────
#
# Add any game-specific libraries, loaders, or custom renderers below.
# Examples:
#
# # Custom texture loader for your game's format
# target_sources(${PROJECT_NAME} PRIVATE src/texture_loader.c)
#
# # If your game uses RenderWare, you may need a RW bridge layer
# target_sources(${PROJECT_NAME} PRIVATE src/rw_bridge.c)
#
# # Additional compile definitions for debugging
# target_compile_definitions(${PROJECT_NAME} PRIVATE
#     ENABLE_ICALL_TRACE=1
#     VERBOSE_KERNEL_LOG=1
# )
