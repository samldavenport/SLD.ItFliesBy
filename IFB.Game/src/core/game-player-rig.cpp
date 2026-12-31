#pragma once

#include "ifb-engine.hpp"
#include "ifb-game.hpp"
#include "ifb.hpp"
#include <cassert>
#include <math.h>

namespace ifb {

    // how close connor can get to the edge of the map, in tiles,
    // before the camera stops following him
    static constexpr f32 GAME_PLAYER_RIG_CAMERA_MARGIN_COLS = 2.5f;
    static constexpr f32 GAME_PLAYER_RIG_CAMERA_MARGIN_ROWS = 2.0f;

    inline f32 game_player_rig_clamp_camera_focus (const f32 coord, const f32 bounds_min, const f32 bounds_max, const f32 margin);

    IFB_GAME void
    game_player_rig_validate(
        game_player_rig* player_rig) {

        assert(player_rig);
        assert(player_rig->connor.id != ENTITY_ID_INVALID);
        assert(!player_rig->has_jig || player_rig->jig.id != ENTITY_ID_INVALID);
    }

    // without jig, the rig is just connor and the camera
    IFB_GAME void 
    game_player_rig_init(
        game_player_rig* player_rig,
        const bool       has_jig,
        const bool       has_connor) {

        assert(player_rig); 

        game_connor_init (&player_rig->connor);

        player_rig->has_connor    = has_connor;
        player_rig->has_jig       = has_jig;
        player_rig->jig.id        = ENTITY_ID_INVALID;
        player_rig->jig.anchor_id = ENTITY_ID_INVALID;
        if (has_jig)    game_jig_init    (&player_rig->jig);

        // the rig isn't on a map until it's placed, game_player_rig_place puts it on one
        player_rig->current_map_hnd = {INVALID_HANDLE};

        player_rig->is_input_locked = false;
        player_rig->is_scene_locked = false;
    }

    // puts connor in the center of a tile in one of the map's chunks, with jig beside him if the rig has him
    // the same tile addressing as the npcs and the static sprites
    // it can be called again to move the rig, onto the same map or another one
    // false if the chunk or the tile isn't on the map, and the rig stays where it was
    IFB_GAME bool
    game_player_rig_place(
        game_player_rig* player_rig,
        const hnd_map    h_map,
        const u32        chunk_index,
        const u32        chunk_x,
        const u32        chunk_y) {

        game_player_rig_validate(player_rig);

        map_chunk_dims chunk_dims;
        const bool did_get_chunk = eng_map_chunk_get_dimensions(
            h_map,
            chunk_index,
            chunk_dims
        );
        if (!did_get_chunk) return(false);

        const bool is_in_chunk = (chunk_x < chunk_dims.count_cols && chunk_y < chunk_dims.count_rows);
        if (!is_in_chunk) return(false);

        cmpnt_map_coords spawn_coords;
        spawn_coords.h_map = h_map;
        spawn_coords.col_x = (f32)(chunk_dims.origin_col + chunk_x) + 0.5f;
        spawn_coords.lvl_y = 0.0f;
        spawn_coords.row_z = (f32)(chunk_dims.origin_row + chunk_y) + 0.5f;

        // connor goes first, if the tile isn't on the map then nothing moves
        if (player_rig->has_connor) {
            const bool did_spawn_connor = game_connor_spawn(&player_rig->connor, spawn_coords);
            assert(did_spawn_connor);
        }

        // jig goes back to connor's left
        if (player_rig->has_jig) {
            const bool did_spawn_jig = game_jig_spawn(&player_rig->jig, spawn_coords);
            assert(did_spawn_jig);
        }

        player_rig->current_map_hnd = h_map;
        return(true);
    }

    IFB_GAME void
    game_player_rig_update_and_render(
        game_player_rig* player_rig) {

        game_player_rig_validate(player_rig);
        assert(player_rig->current_map_hnd != INVALID_HANDLE); // it has to be placed first

        // the first frame doesn't have a usable delta time
        f32 dt_s = eng_system_get_delta_time_s();
        if (!(dt_s >= 0.0f && dt_s < 1.0f)) dt_s = 0.0f;

        // where connor is before this update's forces
        cmpnt_position pos_connor;
        const bool did_lookup_connor = eng_cmpnt_lookup_position(player_rig->connor.id, pos_connor);
        assert(did_lookup_connor);

        if (player_rig->has_connor) {
            game_connor_update_and_render (&player_rig->connor, player_rig->is_input_locked, dt_s);
        }
        // jig follows connor, and is drawn over him
        if (player_rig->has_jig) {
            game_jig_update_and_render(&player_rig->jig, pos_connor, player_rig->connor.prev_pos, dt_s);
        }
        player_rig->connor.prev_pos = pos_connor;
    }

    // camera_focus is where the camera is framed now, it's moved to where it's framed after
    // it's the game context's, not the rig's, since the engine camera outlives the scenes
    // a new rig in a new scene picks up from wherever the last one left the camera
    IFB_GAME void
    game_player_rig_update_camera(
        game_player_rig* player_rig,
        vec3&            camera_focus) {

        game_player_rig_validate(player_rig);

        // find connor on the map
        cmpnt_map_coords focus_coords;
        const bool did_get_coords = eng_map_get_entity_coords(
            player_rig->current_map_hnd,
            player_rig->connor.id,
            focus_coords
        );

        // the edges of the map are the edges of the area its chunks cover
        u32 map_row_min = 0;
        u32 map_col_min = 0;
        u32 map_row_max = 0;
        u32 map_col_max = 0;
        const bool did_get_bounds = eng_map_get_navigable_bounds(
            player_rig->current_map_hnd,
            map_row_min,
            map_col_min,
            map_row_max,
            map_col_max
        );

        if (!did_get_coords || !did_get_bounds) return;

        // the camera focuses on connor until he gets close to an edge of the map,
        // then the focus stays put and he moves around on screen
        focus_coords.col_x = game_player_rig_clamp_camera_focus(focus_coords.col_x, (f32)map_col_min, (f32)map_col_max, GAME_PLAYER_RIG_CAMERA_MARGIN_COLS);
        focus_coords.row_z = game_player_rig_clamp_camera_focus(focus_coords.row_z, (f32)map_row_min, (f32)map_row_max, GAME_PLAYER_RIG_CAMERA_MARGIN_ROWS);

        cmpnt_position focus_pos;
        if (!eng_map_get_pos_from_coords(focus_coords, focus_pos)) return;

        // move the camera as far as the focus moved
        // the origin and target move together, so the view angle doesn't change
        const f32   focus_delta_x     = focus_pos.x - camera_focus.x;
        const f32   focus_delta_z     = focus_pos.z - camera_focus.z;
        const vec3& camera_origin     = eng_camera_get_origin();
        const vec3& camera_target     = eng_camera_get_target();
        vec3        camera_origin_new = camera_origin;
        vec3        camera_target_new = camera_target;
        camera_origin_new.x += focus_delta_x;
        camera_origin_new.z += focus_delta_z;
        camera_target_new.x += focus_delta_x;
        camera_target_new.z += focus_delta_z;
        eng_camera_set_origin(camera_origin_new);
        eng_camera_set_target(camera_target_new);

        camera_focus.x = focus_pos.x;
        camera_focus.z = focus_pos.z;
    }
    
    // keeps the movement keys locked until the scene unlocks them
    // is_scene_locked, since the game context works out is_input_locked again every update
    IFB_GAME void
    game_player_rig_input_lock(
        game_player_rig* player_rig) {

        game_player_rig_validate(player_rig);
        player_rig->is_scene_locked = true;
    }


    IFB_GAME void
    game_player_rig_input_unlock(
        game_player_rig* player_rig) {

        game_player_rig_validate(player_rig);
        player_rig->is_scene_locked = false;
    }
    
    inline f32
    game_player_rig_clamp_camera_focus(
        const f32 coord,
        const f32 bounds_min,
        const f32 bounds_max,
        const f32 margin) {

        const f32 coord_min = bounds_min + margin;
        const f32 coord_max = bounds_max - margin;

        // the map is too small to follow anything, stay on the center
        if (coord_min > coord_max) return((bounds_min + bounds_max) * 0.5f);

        if (coord < coord_min) return(coord_min);
        if (coord > coord_max) return(coord_max);
        return(coord);
    }
};
