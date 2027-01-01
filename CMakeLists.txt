cmake_minimum_required(VERSION 3.21)

project(ItFliesBy VERSION 0.1.0 LANGUAGES CXX)

# exceptions are disabled, so drop the /EHsc that cmake adds by default
if(MSVC)
    string(REPLACE "/EHsc" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
endif()

#--------------------------------------------------------------------
# DEPENDENCIES
#--------------------------------------------------------------------

# the sld libraries are submodules
# SLD.Core goes first so the others use it instead of their own copies
add_subdirectory(SLD.Core)
add_subdirectory(SLD.Strings)
add_subdirectory(SLD.OpenGL)
add_subdirectory(SLD.Math)

# everything else comes from vcpkg (see vcpkg.json)
find_package(imgui     CONFIG REQUIRED)
find_package(implot    CONFIG REQUIRED)
find_package(RapidJSON CONFIG REQUIRED)
find_package(Stb       REQUIRED)

# tracy profiler client, connect to the running game with tracy-profiler.exe
# turn it off to compile the IFB_PROFILE_* macros away
option(IFB_ENABLE_PROFILING "Build with the Tracy profiler client" ON)
if(IFB_ENABLE_PROFILING)
    find_package(Tracy CONFIG REQUIRED)
endif()

#--------------------------------------------------------------------
# CORE
#--------------------------------------------------------------------

# common structures shared by the engine and the game (header only)
file(GLOB IFB_CORE_HEADERS CONFIGURE_DEPENDS IFB.Core/include/*.hpp)

add_library(ifb_core INTERFACE)
add_library(IFB::Core ALIAS ifb_core)

target_sources(ifb_core INTERFACE ${IFB_CORE_HEADERS})

# ifb.hpp includes the sld, imgui, implot, and stb headers, so consumers need them too
target_include_directories(ifb_core INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/IFB.Core/include
    ${Stb_INCLUDE_DIR}
)
target_link_libraries(ifb_core INTERFACE
    SLD::Core SLD::OpenGL SLD::Math SLD::Strings imgui::imgui implot::implot
)

# the engine, gui, and game all share the one TracyClient.dll
if(IFB_ENABLE_PROFILING)
    target_link_libraries(ifb_core INTERFACE Tracy::TracyClient)
    target_compile_definitions(ifb_core INTERFACE IFB_PROFILE_ENABLED)
endif()

#--------------------------------------------------------------------
# ENGINE
#--------------------------------------------------------------------

set(IFB_ENGINE_SOURCE_DIRS
    IFB.Engine/src/assets
    IFB.Engine/src/audio
    IFB.Engine/src/collections
    IFB.Engine/src/components
    IFB.Engine/src/engine
    IFB.Engine/src/entities
    IFB.Engine/src/events
    IFB.Engine/src/files
    IFB.Engine/src/fonts
    IFB.Engine/src/jobs
    IFB.Engine/src/json
    IFB.Engine/src/map
    IFB.Engine/src/memory
    IFB.Engine/src/particle
    IFB.Engine/src/physics
    IFB.Engine/src/quads
    IFB.Engine/src/random
    IFB.Engine/src/scenes
    IFB.Engine/src/renderer
    IFB.Engine/src/sprites
    IFB.Engine/src/tiled
    IFB.Engine/src/wav
    IFB.Engine/src/win32
)

# unity build: eng.cpp includes the other source files
set(IFB_ENGINE_UNITY_GLOBS "")
foreach(DIR ${IFB_ENGINE_SOURCE_DIRS})
    list(APPEND IFB_ENGINE_UNITY_GLOBS ${DIR}/*.cpp)
endforeach()
file(GLOB IFB_ENGINE_UNITY_SOURCES CONFIGURE_DEPENDS ${IFB_ENGINE_UNITY_GLOBS})
list(REMOVE_ITEM IFB_ENGINE_UNITY_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/IFB.Engine/src/engine/eng.cpp
)

# engine-only headers, kept out of IFB.Core so consumers don't see them
file(GLOB IFB_ENGINE_HEADERS CONFIGURE_DEPENDS IFB.Engine/include/*.hpp)

add_library(ifb_engine SHARED)
add_library(IFB::Engine ALIAS ifb_engine)

target_sources(ifb_engine PRIVATE
    IFB.Engine/src/engine/eng.cpp
    ${IFB_ENGINE_UNITY_SOURCES}
    ${IFB_ENGINE_HEADERS}
)
set_source_files_properties(${IFB_ENGINE_UNITY_SOURCES} PROPERTIES HEADER_FILE_ONLY ON)

target_include_directories(ifb_engine PRIVATE
    IFB.Engine/include
    ${IFB_ENGINE_SOURCE_DIRS}
    ${Stb_INCLUDE_DIR}
)

target_link_libraries(ifb_engine
    PUBLIC  IFB::Core
    PRIVATE rapidjson user32 gdi32 ole32
)

#--------------------------------------------------------------------
# GUI
#--------------------------------------------------------------------

# unity build: gui.cpp includes the other source files
file(GLOB IFB_GUI_UNITY_SOURCES CONFIGURE_DEPENDS IFB.GUI/src/*.cpp)
list(REMOVE_ITEM IFB_GUI_UNITY_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/IFB.GUI/src/gui.cpp
)

add_library(ifb_gui STATIC)
add_library(IFB::GUI ALIAS ifb_gui)

target_sources(ifb_gui PRIVATE
    IFB.GUI/src/gui.cpp
    ${IFB_GUI_UNITY_SOURCES}
)
set_source_files_properties(${IFB_GUI_UNITY_SOURCES} PROPERTIES HEADER_FILE_ONLY ON)

target_include_directories(ifb_gui PRIVATE
    IFB.GUI/src
    ${Stb_INCLUDE_DIR}
)

target_link_libraries(ifb_gui PUBLIC IFB::Engine)

# engine > tools > profiler opens the tracy viewer from the vcpkg tools
if(IFB_ENABLE_PROFILING)
    get_filename_component(IFB_TRACY_PROFILER_EXE
        "${Tracy_DIR}/../../tools/tracy/tracy-profiler.exe" ABSOLUTE)
    if(EXISTS "${IFB_TRACY_PROFILER_EXE}")
        target_compile_definitions(ifb_gui PRIVATE
            IFB_TRACY_PROFILER_EXE="${IFB_TRACY_PROFILER_EXE}")
    else()
        message(STATUS "tracy-profiler.exe not found, the profiler menu item is disabled (install tracy with the gui-tools feature)")
    endif()
endif()

#--------------------------------------------------------------------
# GAME
#--------------------------------------------------------------------

# core is the game's systems, scenes is the real game scenes, tests is the test scenes
set(IFB_GAME_SOURCE_DIRS
    IFB.Game/src/core
    IFB.Game/src/scenes
    IFB.Game/src/tests
)

# unity build: game-win32-main.cpp includes the other source files
set(IFB_GAME_UNITY_GLOBS "")
foreach(DIR ${IFB_GAME_SOURCE_DIRS})
    list(APPEND IFB_GAME_UNITY_GLOBS ${DIR}/*.cpp)
endforeach()
file(GLOB IFB_GAME_UNITY_SOURCES CONFIGURE_DEPENDS ${IFB_GAME_UNITY_GLOBS})
list(REMOVE_ITEM IFB_GAME_UNITY_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/IFB.Game/src/core/game-win32-main.cpp
)

add_executable(ifb WIN32)

target_sources(ifb PRIVATE
    IFB.Game/src/core/game-win32-main.cpp
    ${IFB_GAME_UNITY_SOURCES}
)
set_source_files_properties(${IFB_GAME_UNITY_SOURCES} PROPERTIES HEADER_FILE_ONLY ON)

target_include_directories(ifb PRIVATE
    ${IFB_GAME_SOURCE_DIRS}
    ${Stb_INCLUDE_DIR}
)

target_link_libraries(ifb PRIVATE IFB::Engine IFB::GUI user32 kernel32)

#--------------------------------------------------------------------
# ASSET BUILDER
#--------------------------------------------------------------------

# command line tool that builds the asset database, it runs as part of the build (see ASSETS)
add_executable(ifb_asset_builder)

target_sources(ifb_asset_builder PRIVATE
    IFB.AssetBuilder/src/asset-builder-main.cpp
)
target_include_directories(ifb_asset_builder PRIVATE ${Stb_INCLUDE_DIR})
target_link_libraries(ifb_asset_builder PRIVATE IFB::Engine kernel32)

#--------------------------------------------------------------------
# COMMON
#--------------------------------------------------------------------

set_target_properties(ifb_engine PROPERTIES OUTPUT_NAME "ItFliesBy.Engine")
set_target_properties(ifb_gui    PROPERTIES OUTPUT_NAME "ItFliesBy.GUI")
set_target_properties(ifb        PROPERTIES OUTPUT_NAME "ItFliesBy")
set_target_properties(ifb_asset_builder PROPERTIES OUTPUT_NAME "ItFliesBy.AssetBuilder")

foreach(TARGET ifb_engine ifb_gui ifb ifb_asset_builder)
    target_compile_features(${TARGET} PUBLIC cxx_std_17)
    set_target_properties(${TARGET} PROPERTIES
        CXX_EXTENSIONS           OFF
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    )

    target_compile_definitions(${TARGET} PRIVATE _HAS_EXCEPTIONS=0)

    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options(${TARGET} PRIVATE /EHs-)
    endif()
endforeach()

#--------------------------------------------------------------------
# ASSETS
#--------------------------------------------------------------------

# the engine loads shaders and json from the working directory, so they sit next to the exe
file(GLOB IFB_ASSETS CONFIGURE_DEPENDS
    assets/shaders/*.glsl
    assets/json/*.json
)

set(IFB_ASSETS_OUT "")
foreach(ASSET ${IFB_ASSETS})
    get_filename_component(ASSET_NAME ${ASSET} NAME)
    set(ASSET_OUT "${CMAKE_BINARY_DIR}/bin/${ASSET_NAME}")
    add_custom_command(
        OUTPUT  ${ASSET_OUT}
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ASSET} ${ASSET_OUT}
        DEPENDS ${ASSET}
        COMMENT "Copying ${ASSET_NAME}"
    )
    list(APPEND IFB_ASSETS_OUT ${ASSET_OUT})
endforeach()

add_custom_target(ifb_assets ALL DEPENDS ${IFB_ASSETS_OUT})
add_dependencies(ifb ifb_assets)

# the asset database isn't committed, it's built from everything in the asset dictionary
# the sprite atlases and fonts aren't either, they're made from the recipes next to them (*.ifbatlas.json, *.ifbfont.json)
file(GLOB_RECURSE IFB_DATABASE_SOURCES CONFIGURE_DEPENDS
    assets/fonts/*.json
    assets/fonts/*.ttf
    assets/images/*
    assets/maps/*.json
    assets/sounds/*.wav
    assets/sprites/*.json
)

# a change to the code that writes the files rebuilds them too, but the rest of the engine doesn't
set(IFB_DATABASE_CODE
    IFB.AssetBuilder/src/asset-builder-main.cpp
    IFB.Core/include/ifb-config.hpp
    IFB.Engine/src/assets/asset-database.cpp
    IFB.Engine/src/assets/asset-dictionary.cpp
    IFB.Engine/src/engine/eng-image.cpp
    IFB.Engine/src/engine/eng-recipe.cpp
    IFB.Engine/src/fonts/font.cpp
    IFB.Engine/src/sprites/sprite-atlas-builder.cpp
    IFB.Engine/src/sprites/sprite-atlas.cpp
    IFB.Engine/src/wav/wav.cpp
)

set(IFB_DATABASE_OUT "${CMAKE_BINARY_DIR}/bin/asset-database.ifbdb")
set(IFB_BANK_OUT     "${CMAKE_BINARY_DIR}/bin/asset-database.ifbsnd")
add_custom_command(
    OUTPUT  ${IFB_DATABASE_OUT} ${IFB_BANK_OUT}
    COMMAND ifb_asset_builder ${CMAKE_CURRENT_SOURCE_DIR}/assets/asset-dictionary.json ${IFB_DATABASE_OUT}
    DEPENDS assets/asset-dictionary.json ${IFB_DATABASE_SOURCES} ${IFB_DATABASE_CODE}
    COMMENT "Building the asset database"
    VERBATIM
)

add_custom_target(ifb_asset_database ALL DEPENDS ${IFB_DATABASE_OUT} ${IFB_BANK_OUT})
add_dependencies(ifb_asset_database ifb_asset_builder)
add_dependencies(ifb ifb_asset_database)
