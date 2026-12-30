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

    static constexpr f32 GAME_SCENE_PHASE_START_TIME_S = 3.0f;

    // the door swings into the room, on its own quad in front of the doorway
    // the frames are drawn in perspective for this spot, in tiles, so they don't line up anywhere else
    static constexpr f32 GAME_SCENE_INTRO_DOOR_QUAD_COL    = 0.5f;
    static constexpr f32 GAME_SCENE_INTRO_DOOR_QUAD_ROW    = 3.1f;
    static constexpr f32 GAME_SCENE_INTRO_DOOR_QUAD_WIDTH  = 1.0f;
    static constexpr f32 GAME_SCENE_INTRO_DOOR_QUAD_HEIGHT = 1.5f;
    static constexpr f32 GAME_SCENE_INTRO_DOOR_FRAME_S     = 0.06f;

    // frame 0 is closed, that one is just the wall's sprite, and the last frame is all the way open
    static constexpr u32 GAME_SCENE_INTRO_DOOR_FRAME_CLOSED = 0;
    static constexpr u32 GAME_SCENE_INTRO_DOOR_FRAME_OPEN   = 6;
    static const cchar* GAME_SCENE_INTRO_DOOR_SPRITES[GAME_SCENE_INTRO_DOOR_FRAME_OPEN] = {
        "INTRO-DOOR-SWING-0-AI-TMP",
        "INTRO-DOOR-SWING-1-AI-TMP",
        "INTRO-DOOR-SWING-2-AI-TMP",
        "INTRO-DOOR-SWING-3-AI-TMP",
        "INTRO-DOOR-SWING-4-AI-TMP",
        "INTRO-DOOR-SWING-5-AI-TMP"
    };

    // connor appears against the wall, where the open door hides all of him, and walks to the center of the room
    static constexpr f32 GAME_SCENE_INTRO_ENTER_PAUSE_S     = 0.35f; // the door stays open this long before he appears
    static constexpr f32 GAME_SCENE_INTRO_ENTER_COL         = 0.37f;
    static constexpr f32 GAME_SCENE_INTRO_ENTER_ROW         = 2.5f;
    static constexpr f32 GAME_SCENE_INTRO_ENTER_COL_CLEAR   = 1.5f;  // he's out of the door's way, so it closes behind him
    static constexpr f32 GAME_SCENE_INTRO_ENTER_COL_COAST   = 2.17f; // he stops pushing here, and slows to a stop near 2.5
    static constexpr f32 GAME_SCENE_INTRO_ENTER_WALK_FORCE  = 2.75f; // about 1.5 tiles a second, the player walks with 10

    enum game_scene_intro_block_e {
        game_scene_intro_block_e_desk  = 0,
        game_scene_intro_block_e_bed   = 1,
        game_scene_intro_block_e_chair = 2,
        game_scene_intro_block_e_count = 3
    };

    IFB_U32(game_scene_intro_phase_u32)
    enum game_scene_intro_phase_e {
        game_scene_intro_phase_e_free_play           = 0, // the player can freely move about 
        game_scene_intro_phase_e_start               = 1, // the empty room fades in 
        game_scene_intro_phase_e_connor_enters       = 2,
        game_scene_intro_phase_e_door_knock          = 3,
        game_scene_intro_phase_e_connor_answers_door = 4,
        game_scene_intro_phase_e_connor_carries_box  = 5,
        game_scene_intro_phase_e_box_bounces         = 6,
        game_scene_intro_phase_e_jig_enters          = 7,
        game_scene_intro_phase_e_jig_talks           = 8
    };

    static const game_block_entity_def GAME_SCENE_INTRO_BLOCKS[game_scene_intro_block_e_count] = {
        { "INTRO-DESK",  "INTRO-DESK-SOLID",  "INTRO-DESK-AI-TMP",  0.08f, 100.0f / GAME_SCENE_INTRO_TILE_PX, 0.00f, 0.62f, 82.0f / GAME_SCENE_INTRO_TILE_PX },
        { "INTRO-BED",   "INTRO-BED-SOLID",   "INTRO-BED-AI-TMP",   2.98f, 128.0f / GAME_SCENE_INTRO_TILE_PX, 0.00f, 0.95f, 58.0f / GAME_SCENE_INTRO_TILE_PX },
        { "INTRO-CHAIR", "INTRO-CHAIR-SOLID", "INTRO-CHAIR-AI-TMP", 0.31f,  40.0f / GAME_SCENE_INTRO_TILE_PX, 0.62f, 1.12f, 58.0f / GAME_SCENE_INTRO_TILE_PX }
    };

    // the steps of connor's entrance, in order
    IFB_U32(game_scene_intro_step_u32)
    enum game_scene_intro_step_e {
        game_scene_intro_step_e_open_door = 0,
        game_scene_intro_step_e_walk      = 1,
        game_scene_intro_step_e_stop      = 2
    };

    struct game_scene_intro_door {
        entity_id id;
        u32       frame;   // closed, open, or in between
        f32       timer_s; // since the last frame change
        bool      is_open; // the way it's swinging, or has swung
    };

    struct game_scene_intro {
        hnd_scene                  h_scene;
        game_player_rig            rig;
        game_map                   map;
        game_scene_intro_phase_u32 phase;
        game_scene_intro_step_u32  enter_step;    // only used in connor_enters
        f32                        phase_timer_s;
        f32                        dt_s;
        game_scene_intro_door      door;
        game_block_entity          blocks[game_scene_intro_block_e_count];
    } static * _scene_intro;

    // the grid is the engine's, so it's put back when the scene exits
    static bool _scene_intro_was_grid_visible;

    inline void game_scene_intro_build_room            (game_map* map);
    inline bool game_scene_intro_place_wall            (const hnd_map h_map, const u32 row, const u32 col, const map_wall_orientation_e orientation, const cchar* sprite);
    inline bool game_scene_intro_door_spawn            (game_scene_intro_door* door, const hnd_map h_map);
    inline void game_scene_intro_door_update           (game_scene_intro_door* door, const hnd_map h_map, const f32 dt_s);
    inline void game_scene_intro_phase_execute         (void);
    inline void game_scene_intro_phase_0_free_play     (void);
    inline void game_scene_intro_phase_1_start         (void);
    inline void game_scene_intro_phase_2_connor_enters (void);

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
        intro->phase    = game_scene_intro_phase_e_start; 
        intro->phase_timer_s = 0.0f; // scene memory isn't cleared
        intro->enter_step    = game_scene_intro_step_e_open_door;
        ctx->player_rig = &intro->rig;
        ctx->map        = &intro->map;

        _scene_intro_was_grid_visible = eng_renderer_is_grid_visible();
        eng_renderer_set_grid_visible(false);

        // the map goes first, everything else is placed on it
        game_scene_intro_build_room(&intro->map);

        bool did_spawn = true;
        for (u32 i_block = 0; i_block < game_scene_intro_block_e_count; ++i_block) {
            did_spawn &= game_entity_spawn_block(
                intro->blocks[i_block],
                GAME_SCENE_INTRO_BLOCKS[i_block],
                GAME_SCENE_INTRO_ATLAS, 
                intro->map.eng_hnd
            );
        }
        did_spawn &= game_scene_intro_door_spawn(&intro->door, intro->map.eng_hnd);
        assert(did_spawn);
        (void)did_spawn;

        const game_scene_arrival spawn = {
            GAME_SCENE_INTRO_SPAWN_CHUNK,
            GAME_SCENE_INTRO_SPAWN_X,
            GAME_SCENE_INTRO_SPAWN_Y
        };
        const game_scene_arrival arrival = game_scene_get_arrival(spawn);

        // connor hasn't met jig yet, he's in the present that gets delivered
        const bool connor_has_jig = false;
        const bool spawn_connor   = false;
        game_player_rig_init(
            &intro->rig,
            connor_has_jig,
            spawn_connor
        );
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

        _scene_intro->dt_s = eng_system_get_delta_time_s();

        const hnd_scene h_scene = _scene_intro->h_scene;
        if (!eng_scene_is_updating(h_scene) &&
            !eng_scene_is_rendering(h_scene)) {
            return;
        }

        game_scene_intro_phase_execute();
        game_scene_intro_door_update(&_scene_intro->door, _scene_intro->map.eng_hnd, _scene_intro->dt_s);

        // the game context updates the player rig
        (void)eng_map_render(_scene_intro->map.eng_hnd);
        for (u32 i_block = 0; i_block < game_scene_intro_block_e_count; ++i_block) {
            (void)eng_entity_render(_scene_intro->blocks[i_block].id_face);
        }
        if (_scene_intro->door.frame != GAME_SCENE_INTRO_DOOR_FRAME_CLOSED) {
            (void)eng_entity_render(_scene_intro->door.id);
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

    // the door starts closed, and isn't drawn until it opens
    inline bool
    game_scene_intro_door_spawn(
        game_scene_intro_door* door,
        const hnd_map          h_map) {

        const f32 tile = config::map_tile_unit_size;

        door->frame   = GAME_SCENE_INTRO_DOOR_FRAME_CLOSED;
        door->timer_s = 0.0f;
        door->is_open = false;
        door->id      = eng_entity_create("INTRO-DOOR");
        if (door->id == ENTITY_ID_INVALID) return(false);

        atype_sprite sprite = {0};
        sprite.map_coords.h_map = h_map;
        sprite.map_coords.col_x = GAME_SCENE_INTRO_DOOR_QUAD_COL;
        sprite.map_coords.lvl_y = 0.0f;
        sprite.map_coords.row_z = GAME_SCENE_INTRO_DOOR_QUAD_ROW;
        sprite.color.hex        = 0xFFFFFFFF;
        sprite.quad.width       = GAME_SCENE_INTRO_DOOR_QUAD_WIDTH  * tile;
        sprite.quad.height      = GAME_SCENE_INTRO_DOOR_QUAD_HEIGHT * tile;
        if (!eng_map_get_pos_from_coords(sprite.map_coords, sprite.position)) return(false);

        // quads are centered on their position, lift by half the height so it sits on the floor
        sprite.position.y += sprite.quad.height * 0.5f;

        // it would collide as a box around its quad, so it's masked off from everything
        cmpnt_collider collider;
        collider.proc               = NULL;
        collider.mask_category      = 0;
        collider.mask_collides_with = 0;
        collider.is_trigger         = false;
        collider.restitution        = 0.0f;

        bool did_spawn = true;
        did_spawn &= eng_entity_add_components (door->id, ARCHETYPE_SPRITE | cmpnt_type_e_collider);
        did_spawn &= eng_atype_update_sprite   (door->id, sprite);
        did_spawn &= eng_entity_set_sprite     (door->id, GAME_SCENE_INTRO_ATLAS, GAME_SCENE_INTRO_DOOR_SPRITES[0]);
        did_spawn &= eng_cmpnt_update_collider (door->id, collider);
        return(did_spawn);
    }

    // swings the door a frame at a time towards open or closed
    inline void
    game_scene_intro_door_update(
        game_scene_intro_door* door,
        const hnd_map          h_map,
        const f32              dt_s) {

        const u32 frame_end = door->is_open ? GAME_SCENE_INTRO_DOOR_FRAME_OPEN : GAME_SCENE_INTRO_DOOR_FRAME_CLOSED;
        if (door->frame == frame_end) {
            door->timer_s = 0.0f;
            return;
        }

        door->timer_s += dt_s;
        if (door->timer_s < GAME_SCENE_INTRO_DOOR_FRAME_S) return;
        door->timer_s -= GAME_SCENE_INTRO_DOOR_FRAME_S;

        const bool was_closed = (door->frame == GAME_SCENE_INTRO_DOOR_FRAME_CLOSED);
        door->frame = door->is_open ? (door->frame + 1) : (door->frame - 1);
        const bool is_closed  = (door->frame == GAME_SCENE_INTRO_DOOR_FRAME_CLOSED);

        // the wall is an empty doorway while the door is on its own quad
        bool did_set = true;
        if (was_closed != is_closed) {
            const cchar* sprite_wall = is_closed ? "INTRO-WALL-DOOR-AI-TMP" : "INTRO-WALL-DOOR-OPEN-AI-TMP";
            did_set &= eng_map_wall_set_sprite(h_map, GAME_SCENE_INTRO_DOOR_ROW, 0, map_wall_orientation_e_column, GAME_SCENE_INTRO_ATLAS, sprite_wall);
        }
        if (!is_closed) {
            did_set &= eng_entity_set_sprite(door->id, GAME_SCENE_INTRO_ATLAS, GAME_SCENE_INTRO_DOOR_SPRITES[door->frame - 1]);
        }
        assert(did_set);
        (void)did_set;
    }
    
    inline void
    game_scene_intro_phase_execute(
        void) {

        // the time spent in the current phase, up to the end of this step
        _scene_intro->phase_timer_s += _scene_intro->dt_s;

        switch(_scene_intro->phase.val) {
            case (game_scene_intro_phase_e_free_play):     game_scene_intro_phase_0_free_play     (); break;
            case (game_scene_intro_phase_e_start):         game_scene_intro_phase_1_start         (); break;
            case (game_scene_intro_phase_e_connor_enters): game_scene_intro_phase_2_connor_enters (); break;
            default:                                       game_scene_intro_phase_0_free_play     (); break;
        }
    }
    
    inline void
    game_scene_intro_phase_0_free_play(
        void) {

        //TODO(SLD): connor and jig should play as normal
    }
    
    inline void
    game_scene_intro_phase_1_start(
        void) {

        // the first phase of the scene is just a 3 second pause
        // before connor opens the door and walks in
        if (_scene_intro->phase_timer_s >= GAME_SCENE_PHASE_START_TIME_S) {
            _scene_intro->phase         = game_scene_intro_phase_e_connor_enters;
            _scene_intro->phase_timer_s = 0.0f;
        }
    }
    
    inline void
    game_scene_intro_phase_2_connor_enters(
        void) {

        game_scene_intro* intro  = _scene_intro;
        game_connor*      connor = &intro->rig.connor;

        // the door opens, and connor appears behind it
        if (intro->enter_step == game_scene_intro_step_e_open_door) {

            intro->door.is_open = true;

            const f32 time_appear_s = (GAME_SCENE_INTRO_DOOR_FRAME_S * (f32)GAME_SCENE_INTRO_DOOR_FRAME_OPEN) + GAME_SCENE_INTRO_ENTER_PAUSE_S;
            if (intro->phase_timer_s < time_appear_s) return;

            cmpnt_map_coords coords;
            coords.h_map = intro->map.eng_hnd;
            coords.col_x = GAME_SCENE_INTRO_ENTER_COL;
            coords.lvl_y = 0.0f;
            coords.row_z = GAME_SCENE_INTRO_ENTER_ROW;
            const bool did_spawn = game_connor_spawn(connor, coords);
            assert(did_spawn);
            (void)did_spawn;

            connor->direction = game_character_direction_e_right;
            intro->enter_step = game_scene_intro_step_e_walk;
        }

        cmpnt_map_coords coords;
        const bool did_get_coords = eng_map_get_entity_coords(intro->map.eng_hnd, connor->id, coords);
        assert(did_get_coords);
        (void)did_get_coords;

        // the door closes behind him
        if (coords.col_x >= GAME_SCENE_INTRO_ENTER_COL_CLEAR) {
            intro->door.is_open = false;
        }

        if (intro->enter_step == game_scene_intro_step_e_walk) {
            if (coords.col_x < GAME_SCENE_INTRO_ENTER_COL_COAST) {
                const vec3 force = { GAME_SCENE_INTRO_ENTER_WALK_FORCE, 0.0f, 0.0f };
                (void)eng_entity_add_force(connor->id, force);
            }
            else {
                intro->enter_step = game_scene_intro_step_e_stop;
            }
        }

        // the rig doesn't have him yet, so he's updated here, and the player's keys don't move him
        const bool is_input_locked = true;
        game_connor_update_and_render(connor, is_input_locked, intro->dt_s);

        // once he's standing still and the door is closed, the rig takes over
        const bool is_done = (
            intro->enter_step == game_scene_intro_step_e_stop &&
            intro->door.frame == GAME_SCENE_INTRO_DOOR_FRAME_CLOSED &&
            !eng_entity_is_moving(connor->id)
        );
        if (is_done) {
            intro->rig.has_connor = true;
            intro->phase          = game_scene_intro_phase_e_door_knock;
            intro->phase_timer_s  = 0.0f;
        }
    }
};
