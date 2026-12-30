#pragma once

#include "ifb-engine.hpp"
#include "ifb-game.hpp"
#include "ifb.hpp"

#include "game-player-rig.cpp"
#include <cassert>
#include <stdio.h>

namespace ifb {

    // connor's studio apartment, in tiles
    static constexpr u32 GAME_SCENE_INTRO_ROOM_ROWS   = 4;
    static constexpr u32 GAME_SCENE_INTRO_ROOM_COLS   = 5;
    static constexpr f32 GAME_SCENE_INTRO_WALL_HEIGHT = 2.0f;

    // the door is on the left wall, and the window is over the bed, across 2 tiles of the back wall
    static constexpr u32 GAME_SCENE_INTRO_DOOR_ROW    = 2;
    static constexpr u32 GAME_SCENE_INTRO_WINDOW_COL  = 3;

    // everything in the room is drawn from the same atlas as connor, the renderer only draws from one at a time
    // the art is a placeholder, so its names end in AI-TMP
    static const cchar* GAME_SCENE_INTRO_ATLAS = "CORE-SPRITES";

    // the art is drawn at this many pixels to a tile
    static constexpr f32 GAME_SCENE_INTRO_TILE_PX = 64.0f;

    // connor starts in the center of the room
    static constexpr u32 GAME_SCENE_INTRO_SPAWN_CHUNK = 0;
    static constexpr u32 GAME_SCENE_INTRO_SPAWN_X     = 2;
    static constexpr u32 GAME_SCENE_INTRO_SPAWN_Y     = 2;

    // a piece of furniture, in tiles
    // the width and height are the size of its sprite, so its pixels stay square
    struct game_scene_intro_block_def {
        const cchar* cstr_name_face;
        const cchar* cstr_name_solid;
        const cchar* cstr_sprite;
        f32          col;       // the left edge
        f32          cols;
        f32          row_back;  // its footprint on the floor, the sprite stands on the front edge
        f32          row_front;
        f32          height;
    };

    enum game_scene_intro_block_e {
        game_scene_intro_block_e_desk  = 0,
        game_scene_intro_block_e_bed   = 1,
        game_scene_intro_block_e_chair = 2,
        game_scene_intro_block_e_count = 3
    };

    static const game_scene_intro_block_def GAME_SCENE_INTRO_BLOCKS[game_scene_intro_block_e_count] = {
        { "INTRO-DESK",  "INTRO-DESK-SOLID",  "INTRO-DESK-AI-TMP",  0.08f, 100.0f / GAME_SCENE_INTRO_TILE_PX, 0.00f, 0.62f, 82.0f / GAME_SCENE_INTRO_TILE_PX },
        { "INTRO-BED",   "INTRO-BED-SOLID",   "INTRO-BED-AI-TMP",   2.98f, 128.0f / GAME_SCENE_INTRO_TILE_PX, 0.00f, 0.95f, 58.0f / GAME_SCENE_INTRO_TILE_PX },
        { "INTRO-CHAIR", "INTRO-CHAIR-SOLID", "INTRO-CHAIR-AI-TMP", 0.31f,  40.0f / GAME_SCENE_INTRO_TILE_PX, 0.62f, 1.12f, 58.0f / GAME_SCENE_INTRO_TILE_PX }
    };

    // quads only have a front, so a block is a face on its front edge that's drawn,
    // and an invisible box over its whole footprint that connor bumps into
    struct game_scene_intro_block {
        entity_id face;
        entity_id solid;
    };

    struct game_scene_intro {
        hnd_scene              h_scene;
        game_player_rig        rig;
        game_map               map;
        game_scene_intro_block blocks[game_scene_intro_block_e_count];
    } static * _scene_intro;

    // the grid is the engine's, so it's put back when the scene exits
    static bool _scene_intro_was_grid_visible;

    inline void game_scene_intro_build_room  (game_map* map);
    inline bool game_scene_intro_place_wall  (const hnd_map h_map, const u32 row, const u32 col, const map_wall_orientation_e orientation, const cchar* sprite);
    inline bool game_scene_intro_spawn_block (game_scene_intro_block& block, const game_scene_intro_block_def& def, const hnd_map h_map);

    IFB_GAME void
    game_scene_intro_enter(
        game_context*   ctx,
        const hnd_scene h_scene) {

        assert(ctx);
        assert(h_scene != INVALID_HANDLE);
        assert(_scene_intro == NULL);

        auto intro = (game_scene_intro*)eng_scene_alloc(h_scene, sizeof(game_scene_intro));
        assert(intro != NULL);

        _scene_intro    = intro;
        intro->h_scene  = h_scene;
        ctx->player_rig = &intro->rig;
        ctx->map        = &intro->map;

        _scene_intro_was_grid_visible = eng_renderer_is_grid_visible();
        eng_renderer_set_grid_visible(false);

        // the map goes first, everything else is placed on it
        game_scene_intro_build_room(&intro->map);

        bool did_spawn = true;
        for (u32 i_block = 0; i_block < game_scene_intro_block_e_count; ++i_block) {
            did_spawn &= game_scene_intro_spawn_block(intro->blocks[i_block], GAME_SCENE_INTRO_BLOCKS[i_block], intro->map.eng_hnd);
        }
        assert(did_spawn);
        (void)did_spawn;

        const game_scene_arrival spawn = {
            GAME_SCENE_INTRO_SPAWN_CHUNK,
            GAME_SCENE_INTRO_SPAWN_X,
            GAME_SCENE_INTRO_SPAWN_Y
        };
        const game_scene_arrival arrival = game_scene_get_arrival(spawn);

        // connor hasn't met jig yet, he's in the present that gets delivered
        game_player_rig_init(&intro->rig, false);
        const bool did_place_rig = game_player_rig_place(
            &intro->rig,
            intro->map.eng_hnd,
            arrival.chunk_index,
            arrival.chunk_x,
            arrival.chunk_y
        );
        assert(did_place_rig);
        (void)did_place_rig;

        // the last scene's music fades out as this starts
        game_audio_set_music  (ctx, "INTRO-LOOP-AI-TMP");
        game_audio_play_music (ctx);
    }

    IFB_GAME void
    game_scene_intro_update_and_render(
        game_context* ctx) {

        assert(ctx);
        assert(_scene_intro);

        const hnd_scene h_scene = _scene_intro->h_scene;
        if (!eng_scene_is_updating(h_scene) &&
            !eng_scene_is_rendering(h_scene)) {
            return;
        }

        // the game context updates the player rig
        (void)eng_map_render(_scene_intro->map.eng_hnd);
        for (u32 i_block = 0; i_block < game_scene_intro_block_e_count; ++i_block) {
            (void)eng_entity_render(_scene_intro->blocks[i_block].face);
        }
    }

    IFB_GAME void
    game_scene_intro_exit(
        game_context* ctx) {

        assert(ctx);
        _scene_intro = NULL;

        eng_renderer_set_grid_visible(_scene_intro_was_grid_visible);
        game_audio_pause_music(ctx);
    }

    //--------------------------------------------------------------------
    // INTERNAL
    //--------------------------------------------------------------------

    // the floor and three walls, the front is open to the camera
    // the scene is bound, so it owns the map
    inline void
    game_scene_intro_build_room(
        game_map* map) {

        const u32 rows = GAME_SCENE_INTRO_ROOM_ROWS;
        const u32 cols = GAME_SCENE_INTRO_ROOM_COLS;

        const hnd_map h_map = eng_map_create("INTRO-ROOM", rows, cols);
        assert(h_map != INVALID_HANDLE);
        map->eng_hnd = h_map;

        const u32 chunk_index = eng_map_chunk_create(h_map, rows, cols, 0, 0, map_color_e_none); // no color, so the sprites aren't tinted
        assert(chunk_index != INVALID_INDEX);
        (void)chunk_index;

        // the floor is one picture cut into tiles, since the rug and the planks run across them
        bool did_build = eng_map_set_wall_height(h_map, GAME_SCENE_INTRO_WALL_HEIGHT);
        for (u32 row = 0; row < rows; ++row) {
            for (u32 col = 0; col < cols; ++col) {
                cchar sprite[IFB_CONFIG_ASSET_NAME_SIZE];
                (void)snprintf(sprite, sizeof(sprite), "INTRO-FLOOR-%u-%u-AI-TMP", row, col);
                did_build &= eng_map_set_tile_sprite(h_map, row, col, GAME_SCENE_INTRO_ATLAS, sprite);
            }
        }

        for (u32 col = 0; col < cols; ++col) {
            const cchar* sprite = "INTRO-WALL-BACK-AI-TMP";
            if (col == GAME_SCENE_INTRO_WINDOW_COL)     sprite = "INTRO-WALL-WINDOW-LEFT-AI-TMP";
            if (col == GAME_SCENE_INTRO_WINDOW_COL + 1) sprite = "INTRO-WALL-WINDOW-RIGHT-AI-TMP";
            did_build &= game_scene_intro_place_wall(h_map, 0, col, map_wall_orientation_e_row, sprite);
        }
        for (u32 row = 0; row < rows; ++row) {
            const cchar* sprite_left = (row == GAME_SCENE_INTRO_DOOR_ROW) ? "INTRO-WALL-DOOR-AI-TMP" : "INTRO-WALL-LEFT-AI-TMP";
            did_build &= game_scene_intro_place_wall(h_map, row, 0,    map_wall_orientation_e_column, sprite_left);
            did_build &= game_scene_intro_place_wall(h_map, row, cols, map_wall_orientation_e_column, "INTRO-WALL-RIGHT-AI-TMP");
        }
        assert(did_build);
        (void)did_build;
    }

    inline bool
    game_scene_intro_place_wall(
        const hnd_map                h_map,
        const u32                    row,
        const u32                    col,
        const map_wall_orientation_e orientation,
        const cchar*                 sprite) {

        bool did_place = true;
        did_place &= eng_map_wall_set        (h_map, row, col, orientation, map_color_e_none);
        did_place &= eng_map_wall_set_sprite (h_map, row, col, orientation, GAME_SCENE_INTRO_ATLAS, sprite);
        return(did_place);
    }

    inline bool
    game_scene_intro_spawn_block(
        game_scene_intro_block&           block,
        const game_scene_intro_block_def& def,
        const hnd_map                     h_map) {

        const f32 tile = config::map_tile_unit_size;

        block.face  = eng_entity_create(def.cstr_name_face);
        block.solid = eng_entity_create(def.cstr_name_solid);
        if (block.face == ENTITY_ID_INVALID || block.solid == ENTITY_ID_INVALID) return(false);

        atype_sprite face = {0};
        face.map_coords.h_map = h_map;
        face.map_coords.col_x = def.col + (def.cols * 0.5f);
        face.map_coords.lvl_y = 0.0f;
        face.map_coords.row_z = def.row_front;
        face.color.hex        = 0xFFFFFFFF;
        face.quad.width       = def.cols   * tile;
        face.quad.height      = def.height * tile;
        if (!eng_map_get_pos_from_coords(face.map_coords, face.position)) return(false);

        // quads are centered on their position, lift by half the height so it sits on the floor
        face.position.y += face.quad.height * 0.5f;

        const f32 solid_rows = def.row_front - def.row_back;

        cmpnt_position solid_pos = face.position;
        solid_pos.z -= solid_rows * tile * 0.5f;

        cmpnt_map_coords solid_coords = face.map_coords;
        solid_coords.row_z = def.row_back + (solid_rows * 0.5f);

        cmpnt_bounds bounds;
        bounds.x      = 0.0f;
        bounds.y      = 0.0f;
        bounds.width  = face.quad.width;
        bounds.height = face.quad.height;
        bounds.depth  = solid_rows * tile;

        // the face would collide as a box around its quad, so it's masked off from everything
        cmpnt_collider face_collider;
        face_collider.proc               = NULL;
        face_collider.mask_category      = 0;
        face_collider.mask_collides_with = 0;
        face_collider.is_trigger         = false;
        face_collider.restitution        = 0.0f;

        bool did_spawn = true;
        did_spawn &= eng_entity_add_components (block.face, ARCHETYPE_SPRITE | cmpnt_type_e_collider);
        did_spawn &= eng_atype_update_sprite   (block.face, face);
        did_spawn &= eng_entity_set_sprite     (block.face, GAME_SCENE_INTRO_ATLAS, def.cstr_sprite);
        did_spawn &= eng_cmpnt_update_collider (block.face, face_collider);

        // the position goes after the map coordinates, which put it on the floor
        did_spawn &= eng_entity_add_components(block.solid,
            cmpnt_type_e_position   |
            cmpnt_type_e_map_coords |
            cmpnt_type_e_bounds     |
            cmpnt_type_e_immovable
        );
        did_spawn &= eng_cmpnt_update_map_coords (block.solid, solid_coords);
        did_spawn &= eng_cmpnt_update_position   (block.solid, solid_pos);
        did_spawn &= eng_cmpnt_update_bounds     (block.solid, bounds);
        return(did_spawn);
    }
};
