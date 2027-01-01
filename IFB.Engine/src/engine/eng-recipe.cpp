#pragma once

#include "ifb-config.hpp"
#include "ifb-engine.hpp"
#include "ifb.hpp"
#include "eng-asset.cpp"
#include "sprite-atlas.cpp"
#include "sprite-atlas-builder.cpp"
#include "sprite-list.cpp"
#include "eng-asset.hpp"
#include "eng-file.hpp"
#include "eng-font.hpp"
#include "eng-json.hpp"
#include "eng-memory.hpp"
#include "eng-sprite.hpp"

namespace ifb {

    //--------------------------------------------------------------------
    // RECIPES
    //--------------------------------------------------------------------
    // sprite atlases and font atlases are made from other files, so only the recipes for
    // them are committed. a recipe sits next to the file it makes, with .json on the end
    //
    // - sprites/core-sprites.ifbatlas.json
    //   - sprites         | the image assets in the atlas, by name, in the order they're packed
    //
    // - fonts/PressStart2P/press-start-16.ifbfont.json
    //   - ttf             | the font file, relative to the recipe
    //   - pixel_height    | the rest is the font_config it's baked with
    //   - first_codepoint |
    //   - glyph_count     |
    //   - oversample_x    |
    //   - oversample_y    |
    //--------------------------------------------------------------------

    //--------------------------------------------------------------------
    // DEFINITIONS
    //--------------------------------------------------------------------

    static constexpr cchar ENG_RECIPE_EXTENSION[] = ".json";

    // where the atlas builder gets its images when there's no runtime database
    // only one image is loaded at a time, the next one replaces it
    struct eng_recipe_images {
        const asset_dictionary* dict;
        const cchar*            dir;     // the image paths are relative to it
        hnd_arena               h_arena; // only has the loaded image
        asset_image             img;
        asset_name              name;
    };

    //--------------------------------------------------------------------
    // INLINE METHOD DECLARATIONS
    //--------------------------------------------------------------------

    IFB_INLINE bool                              eng_recipe_get_path    (const cchar* path_asset, cchar* path_recipe);
    IFB_INLINE bool                              eng_recipe_load        (const cchar* path_recipe, const hnd_arena h_arena, const json_obj*& root);
    IFB_INLINE bool                              eng_recipe_save        (const cchar* path_recipe, const cchar* json, const u32 length);
    IFB_INLINE bool                              eng_recipe_make_atlas  (const asset_dictionary* dict, const cchar* dir, const cchar* name, const cchar* path_atlas, const json_obj* recipe, const hnd_arena h_arena);
    IFB_INLINE bool                              eng_recipe_make_font   (const cchar* name, const cchar* path_font, const json_obj* recipe, const hnd_arena h_arena);
    IFB_INLINE const asset_dictionary_file_node* eng_recipe_find_image  (const asset_dictionary* dict, const hnd_asset h_asset);
    IFB_INLINE const asset_image*                eng_recipe_image_get   (void* ctx, const hnd_asset h_asset);
    IFB_INLINE const asset_name*                 eng_recipe_image_name  (void* ctx, const hnd_asset h_asset);

    //--------------------------------------------------------------------
    // API METHOD DEFINITIONS
    //--------------------------------------------------------------------

    // makes every sprite atlas and font atlas in the dictionary that has a recipe
    // one without a recipe is left as it is, but it has to exist
    // the images come straight from the dictionary's files, so the runtime database isn't needed
    IFB_ENGINE_API bool
    eng_asset_recipes_build(
        const cchar* path_dictionary) {

        assert(path_dictionary);

        eng_asset_database_set_error("");

        cchar dir[ENG_ASSET_PATH_SIZE];
        if (!eng_asset_path_get_dir(path_dictionary, dir)) {
            eng_asset_database_set_error("The dictionary path %s isn't absolute", path_dictionary);
            return(false);
        }

        const hnd_arena h_arena = arena_large_alloc();
        if (h_arena == INVALID_HANDLE) {
            eng_asset_database_set_error("There is no memory for the dictionary");
            return(false);
        }

        const asset_dictionary* dict = asset_dictionary_load_from_json(path_dictionary, h_arena);
        if (!dict) {
            eng_asset_database_set_error("Failed to load the dictionary %s", path_dictionary);
            arena_free(h_arena);
            return(false);
        }

        const asset_dictionary_file_list* lists[2] = { &dict->sprite_atlas_files, &dict->font_atlas_files };

        bool did_build = true;
        for (
            u32 i_list = 0;
                i_list < 2 && did_build;
              ++i_list) {

            for (
                const asset_dictionary_file_node* node = lists[i_list]->first;
                node != NULL && did_build;
                node = node->next) {

                cchar path_asset  [ENG_ASSET_PATH_SIZE];
                cchar path_recipe [ENG_ASSET_PATH_SIZE];
                const bool is_path_valid = (
                    eng_asset_path_to_absolute (dir, node->path, path_asset) &&
                    eng_recipe_get_path        (path_asset, path_recipe)
                );
                if (!is_path_valid) {
                    eng_asset_database_set_error("%s has a path that doesn't fit: %s", node->name, node->path);
                    did_build = false;
                    break;
                }

                // no recipe is fine if the file is already there
                const hnd_file h_recipe = file_ro_open_existing(path_recipe);
                if (h_recipe == FILE_HANDLE_INVALID) {
                    const hnd_file h_asset_file = file_ro_open_existing(path_asset);
                    did_build = (h_asset_file != FILE_HANDLE_INVALID);
                    if (did_build) file_close(h_asset_file);
                    else           eng_asset_database_set_error("%s doesn't exist, and it has no recipe to make it from: %s", node->name, path_recipe);
                    continue;
                }
                file_close(h_recipe);

                // the recipe only stays on the arena while its file is made
                const u32       save   = arena_save(h_arena);
                const json_obj* recipe = NULL;
                did_build = eng_recipe_load(path_recipe, h_arena, recipe);
                if (!did_build) {
                    eng_asset_database_set_error("%s has a recipe that isn't valid json: %s", node->name, path_recipe);
                }
                else if (i_list == 0) {
                    did_build = eng_recipe_make_atlas(dict, dir, node->name, path_asset, recipe, h_arena);
                }
                else {
                    did_build = eng_recipe_make_font(node->name, path_asset, recipe, h_arena);
                }
                arena_revert(h_arena, save);
            }
        }

        arena_free(h_arena);
        return(did_build);
    }

    // writes the recipe for a font that was saved with eng_font_save
    // the settings come from the font itself, so they're always what it was baked with
    IFB_ENGINE_API bool
    eng_font_recipe_save(
        const font*  fnt,
        const cchar* path_font,
        const cchar* path_ttf) {

        assert(fnt);
        assert(path_font);
        assert(path_ttf);

        // the ttf is relative to the recipe, or absolute if it can't be, like on another drive
        cchar dir         [ENG_ASSET_PATH_SIZE];
        cchar path_abs    [ENG_ASSET_PATH_SIZE];
        cchar path_rel    [ENG_ASSET_PATH_SIZE];
        cchar path_recipe [ENG_ASSET_PATH_SIZE];
        const bool is_path_valid = (
            eng_recipe_get_path      (path_font, path_recipe) &&
            eng_asset_path_get_dir   (path_font, dir)         &&
            eng_asset_path_normalize (path_ttf,  path_abs)
        );
        if (!is_path_valid) return(false);
        const cchar* path = eng_asset_path_to_relative(dir, path_abs, path_rel) ? path_rel : path_abs;

        // normalized paths only have forward slashes, and windows doesn't allow quotes, so nothing needs to be escaped
        cchar json[ENG_ASSET_PATH_SIZE + 256];
        const s32 length = snprintf(
            json,
            sizeof(json),
            "{\n"
            "    \"ttf\": \"%s\",\n"
            "    \"pixel_height\": %g,\n"
            "    \"first_codepoint\": %u,\n"
            "    \"glyph_count\": %u,\n"
            "    \"oversample_x\": %u,\n"
            "    \"oversample_y\": %u\n"
            "}\n",
            path,
            fnt->pixel_height,
            fnt->first_codepoint,
            fnt->glyph_count,
            fnt->oversample_x,
            fnt->oversample_y
        );
        if (length <= 0 || length >= (s32)sizeof(json)) return(false);

        return(eng_recipe_save(path_recipe, json, (u32)length));
    }

    //--------------------------------------------------------------------
    // INTERNAL METHOD DEFINITIONS
    //--------------------------------------------------------------------

    // writes the recipe for an atlas that was just saved
    IFB_INTERNAL bool
    eng_recipe_save_atlas(
        const sprite_atlas* atlas,
        const cchar*        path_atlas) {

        assert(atlas);
        assert(path_atlas);

        cchar path_recipe[ENG_ASSET_PATH_SIZE];
        if (!eng_recipe_get_path(path_atlas, path_recipe)) return(false);

        const hnd_arena h_arena = arena_alloc();
        if (h_arena == INVALID_HANDLE) return(false);

        // every character could be escaped, plus the indent, quotes, comma, and new line
        const u32 count     = sprite_atlas_get_sprite_count(atlas);
        const u32 size_line = (IFB_CONFIG_ASSET_NAME_SIZE * 2) + 16;
        auto      json      = (cchar*)arena_push(h_arena, (count * size_line) + 64);

        bool did_save = (json != NULL);
        if (did_save) {

            u32 length = asset_dictionary_json_write_cstr(json, 0, "{\n    \"sprites\": [\n");
            for (
                u32 index = 0;
                    index < count;
                  ++index) {

                sprite_atlas_sprite_info info;
                did_save &= sprite_atlas_get_sprite_info(atlas, index, info);
                if (!did_save) break;

                length = asset_dictionary_json_write_cstr (json, length, "        \"");
                length = asset_dictionary_json_write_path (json, length, info.name);
                length = asset_dictionary_json_write_cstr (json, length, (index + 1 < count) ? "\",\n" : "\"\n");
            }
            length = asset_dictionary_json_write_cstr(json, length, "    ]\n}\n");

            did_save = did_save && eng_recipe_save(path_recipe, json, length);
        }

        arena_free(h_arena);
        return(did_save);
    }

    //--------------------------------------------------------------------
    // INLINE METHOD DEFINITIONS
    //--------------------------------------------------------------------

    // false if it doesn't fit, both paths are ENG_ASSET_PATH_SIZE
    IFB_INLINE bool
    eng_recipe_get_path(
        const cchar* path_asset,
        cchar*       path_recipe) {

        const s32 length = snprintf(path_recipe, ENG_ASSET_PATH_SIZE, "%s%s", path_asset, ENG_RECIPE_EXTENSION);
        return(length > 0 && length < (s32)ENG_ASSET_PATH_SIZE);
    }

    // everything is left on the arena for the caller to revert
    IFB_INLINE bool
    eng_recipe_load(
        const cchar*     path_recipe,
        const hnd_arena  h_arena,
        const json_obj*& root) {

        const hnd_file h_file = file_ro_open_existing(path_recipe);
        if (h_file == FILE_HANDLE_INVALID) return(false);

        // the whole file goes on the arena, so it isn't limited by the file buffer
        const memory data = eng_file_read_to_arena(h_file, h_arena);
        file_close(h_file);
        if (data.ptr == NULL || data.size == 0) return(false);

        const json_doc* doc = json_doc_create(h_arena, data.size, (const cchar*)data.ptr);
        if (!doc) return(false);

        root = json_doc_get_root(doc);
        return(true);
    }

    IFB_INLINE bool
    eng_recipe_save(
        const cchar* path_recipe,
        const cchar* json,
        const u32    length) {

        const hnd_file h_file = file_wo_overwrite(path_recipe);
        if (h_file == FILE_HANDLE_INVALID) return(false);

        file_set_cursor(h_file, 0);
        const u32 bytes_written = file_write(h_file, length, (const byte*)json);
        file_close(h_file);

        return(bytes_written == length);
    }

    // packs the atlas with the same builder the gui uses, so a recipe always makes the atlas it was saved with
    IFB_INLINE bool
    eng_recipe_make_atlas(
        const asset_dictionary* dict,
        const cchar*            dir,
        const cchar*            name,
        const cchar*            path_atlas,
        const json_obj*         recipe,
        const hnd_arena         h_arena) {

        const json_arr* sprites = json_obj_get_arr(recipe, "sprites");
        const u32       count   = sprites ? json_arr_get_count(sprites) : 0;
        if (count == 0) {
            eng_asset_database_set_error("%s has a recipe with no sprites", name);
            return(false);
        }

        eng_recipe_images images = {};
        images.dict    = dict;
        images.dir     = dir;
        images.h_arena = arena_large_alloc();
        if (images.h_arena == INVALID_HANDLE) {
            eng_asset_database_set_error("There is no memory to make %s", name);
            return(false);
        }

        sprite_image_source source;
        source.ctx       = &images;
        source.get_image = eng_recipe_image_get;
        source.get_name  = eng_recipe_image_name;

        // every image is checked before it's loaded, since loading asserts on a file it can't read
        sprite_list* list     = sprite_list_create(h_arena);
        bool         is_valid = (list != NULL);
        for (
            u32 index = 0;
                index < count && is_valid;
              ++index) {

            const cchar* sprite_name = NULL;
            is_valid = json_arr_try_get_cstr(sprites, index, sprite_name) && sprite_name[0] != 0;
            if (!is_valid) {
                eng_asset_database_set_error("%s has a recipe with a sprite that isn't a name", name);
                break;
            }

            const hnd_asset                   h_asset = asset_name_cstr_to_handle(sprite_name);
            const asset_dictionary_file_node* node    = eng_recipe_find_image(dict, h_asset);
            if (!node) {
                eng_asset_database_set_error("%s needs %s, which isn't an image in the dictionary", name, sprite_name);
                is_valid = false;
                break;
            }

            // the check changes the node's path, so it gets a copy
            arena_reset(images.h_arena);
            asset_dictionary_file_node node_check = *node;
            is_valid = eng_asset_database_check_file(&node_check, asset_type_e_image, dir, 0, images.h_arena);
            if (!is_valid) break;

            const asset_image* img = eng_recipe_image_get(&images, h_asset);
            is_valid = (img != NULL) && sprite_list_push(list, h_asset, img->width, img->height, h_arena);
            if (!is_valid) {
                eng_asset_database_set_error("Failed to load %s for %s", sprite_name, name);
            }
        }

        if (is_valid) {

            sprite_atlas_builder* builder = sprite_atlas_builder_create();
            sprite_atlas*         atlas   = sprite_atlas_create();

            is_valid = (builder != NULL && atlas != NULL);
            if (is_valid) {
                sprite_atlas_builder_set_source (builder, source);
                sprite_atlas_builder_set_list   (builder, list);
                is_valid = sprite_atlas_build(atlas, builder);
            }
            if (!is_valid) {
                eng_asset_database_set_error("Failed to pack %s, the sprites may not fit in the atlas or there's no memory for it", name);
            }
            else if (!sprite_atlas_save_to_file(atlas, path_atlas)) {
                eng_asset_database_set_error("Failed to write %s: %s", name, path_atlas);
                is_valid = false;
            }

            if (atlas)   sprite_atlas_destroy         (atlas);
            if (builder) sprite_atlas_builder_destroy (builder);
        }

        arena_free(images.h_arena);
        return(is_valid);
    }

    // bakes the font the same way the font viewer does
    IFB_INLINE bool
    eng_recipe_make_font(
        const cchar*    name,
        const cchar*    path_font,
        const json_obj* recipe,
        const hnd_arena h_arena) {

        // everything has to be there, so a recipe doesn't change if the defaults do
        font_config  cfg;
        const cchar* path_ttf = NULL;
        const bool   is_recipe_valid = (
            json_obj_try_get_cstr (recipe, "ttf",             path_ttf)            &&
            json_obj_try_get_f32  (recipe, "pixel_height",    cfg.pixel_height)    &&
            json_obj_try_get_u32  (recipe, "first_codepoint", cfg.first_codepoint) &&
            json_obj_try_get_u32  (recipe, "glyph_count",     cfg.glyph_count)     &&
            json_obj_try_get_u32  (recipe, "oversample_x",    cfg.oversample_x)    &&
            json_obj_try_get_u32  (recipe, "oversample_y",    cfg.oversample_y)
        );
        if (!is_recipe_valid) {
            eng_asset_database_set_error(
                "%s has a recipe that's missing a setting, it needs ttf, pixel_height, first_codepoint, glyph_count, oversample_x, and oversample_y",
                name
            );
            return(false);
        }

        cchar dir     [ENG_ASSET_PATH_SIZE];
        cchar path_abs[ENG_ASSET_PATH_SIZE];
        const bool is_path_valid = (
            eng_asset_path_get_dir     (path_font, dir) &&
            eng_asset_path_to_absolute (dir, path_ttf, path_abs)
        );
        const hnd_file h_ttf = is_path_valid ? file_ro_open_existing(path_abs) : hnd_file{FILE_HANDLE_INVALID};
        if (h_ttf == FILE_HANDLE_INVALID) {
            eng_asset_database_set_error("%s needs a font that can't be opened: %s", name, path_ttf);
            return(false);
        }

        const font* fnt = font_load_to_arena(h_ttf, h_arena, cfg);
        file_close(h_ttf);
        if (!fnt) {
            eng_asset_database_set_error("Failed to bake %s, check its settings, it may not fit in a %u x %u atlas", name, FONT_ATLAS_SIZE_MAX, FONT_ATLAS_SIZE_MAX);
            return(false);
        }

        if (!font_file_save(fnt, path_font)) {
            eng_asset_database_set_error("Failed to write %s: %s", name, path_font);
            return(false);
        }
        return(true);
    }

    // NULL if it isn't an image in the dictionary
    IFB_INLINE const asset_dictionary_file_node*
    eng_recipe_find_image(
        const asset_dictionary* dict,
        const hnd_asset         h_asset) {

        for (
            const asset_dictionary_file_node* node = dict->image_files.first;
            node != NULL;
            node = node->next) {

            if (asset_name_cstr_to_handle(node->name) == h_asset) return(node);
        }
        return(NULL);
    }

    // loaded from its file every time, the image is only good until the next one
    IFB_INLINE const asset_image*
    eng_recipe_image_get(
        void*           ctx,
        const hnd_asset h_asset) {

        auto images = (eng_recipe_images*)ctx;

        const asset_dictionary_file_node* node = eng_recipe_find_image(images->dict, h_asset);
        cchar path[ENG_ASSET_PATH_SIZE];
        if (!node || !eng_asset_path_to_absolute(images->dir, node->path, path)) return(NULL);

        const hnd_file h_file = file_ro_open_existing(path);
        if (h_file == FILE_HANDLE_INVALID) return(NULL);

        arena_reset(images->h_arena);
        const image* img = eng_image_load_to_arena(h_file, images->h_arena);
        file_close(h_file);
        if (!img) return(NULL);

        images->img.hnd    = h_asset;
        images->img.width  = img->pixel_width;
        images->img.height = img->pixel_height;
        images->img.pixels = img->data.pixels;
        return(&images->img);
    }

    IFB_INLINE const asset_name*
    eng_recipe_image_name(
        void*           ctx,
        const hnd_asset h_asset) {

        auto images = (eng_recipe_images*)ctx;

        const asset_dictionary_file_node* node = eng_recipe_find_image(images->dict, h_asset);
        if (!node) return(NULL);

        images->name.init(node->name);
        return(&images->name);
    }
};
