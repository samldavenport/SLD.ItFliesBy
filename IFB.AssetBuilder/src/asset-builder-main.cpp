#include <Windows.h>
#include <crtdbg.h>
#include <cstdio>
#include <cstdlib>

#include "ifb.hpp"
#include "ifb-config.hpp"
#include "ifb-engine.hpp"

using namespace ifb;

//--------------------------------------------------------------------
// ASSET BUILDER
//--------------------------------------------------------------------
// makes the sprite atlases and font atlases from their recipes, then builds the
// asset database and its sound bank from the dictionary
//
// ItFliesBy.AssetBuilder.exe <asset-dictionary.json> <asset-database.ifbdb>
//
// cmake runs it as part of the build, see scripts/Build-Assets.ps1
//--------------------------------------------------------------------

static const u32 SIZE_STACK = size_kilobytes(64);

static byte _stack_mem[SIZE_STACK];

static void reserve       (memory& mem, const u32 size);
static bool get_full_path (const char* path, char* path_full);

int
main(
    int    arg_count,
    char** args) {

    // nobody is there to answer a dialog, so asserts print and exit with an error
    _set_error_mode      (_OUT_TO_STDERR);
    _set_abort_behavior  (0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
    _CrtSetReportMode    (_CRT_ASSERT, _CRTDBG_MODE_FILE);
    _CrtSetReportFile    (_CRT_ASSERT, _CRTDBG_FILE_STDERR);

    if (arg_count != 3) {
        fprintf(stderr, "usage: ItFliesBy.AssetBuilder <asset-dictionary.json> <asset-database.ifbdb>\n");
        return(1);
    }

    // the engine only takes absolute paths for the dictionary
    char path_dictionary [IFB_CONFIG_FILE_PATH_SIZE];
    char path_database   [IFB_CONFIG_FILE_PATH_SIZE];
    if (!get_full_path(args[1], path_dictionary) || !get_full_path(args[2], path_database)) {
        fprintf(stderr, "error: paths can be up to %u characters\n", IFB_CONFIG_FILE_PATH_SIZE - 1);
        return(1);
    }

    // static, the engine keeps a pointer to it
    static eng_mem_map mem_map;
    mem_map.stack.ptr  = _stack_mem;
    mem_map.stack.size = SIZE_STACK;
    reserve(mem_map.files,        IFB_CONFIG_MEMORY_RES_SIZE_FILES);
    reserve(mem_map.arenas,       IFB_CONFIG_MEMORY_RES_SIZE_ARENAS);
    reserve(mem_map.arenas_large, IFB_CONFIG_MEMORY_RES_SIZE_ARENAS_LARGE);
    reserve(mem_map.sprites,      IFB_CONFIG_MEMORY_RES_SIZE_SPRITES);
    eng_context_startup_headless(&mem_map);

    const bool did_build = (
        eng_asset_recipes_build  (path_dictionary) &&
        eng_asset_database_build (path_dictionary, path_database)
    );
    if (!did_build) {
        fprintf(stderr, "error: %s\n", eng_asset_database_get_error());
        return(1);
    }

    printf("Built %u assets to %s\n", eng_asset_database_get_count(), path_database);
    eng_asset_database_close();
    return(0);
}

static void
reserve(
    memory&   mem,
    const u32 size) {

    mem.size = size;
    mem.ptr  = VirtualAlloc(NULL, size, MEM_RESERVE, PAGE_READONLY);
    if (mem.ptr == NULL) {
        fprintf(stderr, "error: failed to reserve %u bytes\n", size);
        exit(1);
    }
}

static bool
get_full_path(
    const char* path,
    char*       path_full) {

    const DWORD length = GetFullPathNameA(path, IFB_CONFIG_FILE_PATH_SIZE, path_full, NULL);
    return(length != 0 && length < IFB_CONFIG_FILE_PATH_SIZE);
}
