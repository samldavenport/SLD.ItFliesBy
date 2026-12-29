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

    static constexpr f32 GAME_PLAYER_RIG_WALK_TIME = 0.1f;

    inline f32          game_player_rig_clamp_camera_focus  (const f32 coord,const f32 bounds_min,const f32 bounds_max,const f32 margin);
    inline const cchar* game_player_rig_get_connor_sprite   (const game_player_rig* player_rig);
    inline void         game_player_rig_update_timers       (game_player_rig* player_rig, const f32 dt_s);
    inline void         game_player_rig_accumulate_forces   (game_player_rig* player_rig);
    inline void         game_player_rig_update_connor_state (game_player_rig* player_rig);
    inline void         game_player_rig_update_sprites      (game_player_rig* player_rig);
    inline void         game_player_rig_render              (game_player_rig* player_rig);

    IFB_GAME void
    game_player_rig_validate(
        game_player_rig* player_rig) {

        assert(player_rig);
        assert(player_rig->connor_id != ENTITY_ID_INVALID);
        assert(player_rig->jig.id    != ENTITY_ID_INVALID);
    }

    IFB_GAME void 
    game_player_rig_init(
        game_player_rig* player_rig) {

        assert(player_rig); 
    
        player_rig->connor_id     = eng_entity_create("CONNOR");

        game_jig_init(&player_rig->jig);

        assert(player_rig->connor_id     != ENTITY_ID_INVALID);

        // the rig isn't on a map until it's placed, game_player_rig_place puts it on one
        player_rig->current_map_hnd = {INVALID_HANDLE};

        player_rig->connor_prev_pos = {0};

        // the positions are set when the rig is placed
        atype_sprite quad_connor  = {0};
        quad_connor.color.hex   = 0xFFFFFFFF;
        quad_connor.quad.width  = 0.2;
        quad_connor.quad.height = 0.2;

        cmpnt_term_velocity tv;
        tv.x = 1.00f;
        tv.y = 1.00f;
        tv.z = 1.00f;

        const f32 inv_mass = 0.50f;
        const f32 drag     = 0.01f;

        // connor's sprite doesn't fill its quad, so he collides with just the part that's drawn
        const cmpnt_bounds bounds_connor = game_entity_character_bounds(quad_connor.quad.width);

        // connor belongs to the map, so he can't walk off of it
        eng_entity_add_components      (player_rig->connor_id, ARCHETYPE_PHYSICS_SPRITE);
        eng_entity_add_components      (player_rig->connor_id, cmpnt_type_e_map_coords);
        eng_entity_add_components      (player_rig->connor_id, cmpnt_type_e_sprite);
        eng_entity_add_components      (player_rig->connor_id, cmpnt_type_e_bounds);
        eng_cmpnt_update_quad          (player_rig->connor_id, quad_connor);
        eng_cmpnt_update_bounds        (player_rig->connor_id, bounds_connor);
        eng_cmpnt_update_inv_mass      (player_rig->connor_id, inv_mass);
        eng_cmpnt_update_drag          (player_rig->connor_id, drag); 
        eng_cmpnt_update_term_velocity (player_rig->connor_id, tv);

        // add the sprites
        bool did_add_sprites = true;
        did_add_sprites &= eng_entity_set_sprite(player_rig->connor_id, "CORE-SPRITES", "CONNOR-RIGHT");
        assert(did_add_sprites);

        player_rig->walk_timer        = 0.0f;
        player_rig->connor_state      = game_character_state_e_idle_right;
        player_rig->connor_direction  = game_character_direction_e_right;
        player_rig->walk_cycle_change = false;
        player_rig->is_input_locked   = false;
    }

    // puts connor in the center of a tile in one of the map's chunks, with jig beside him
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

        cmpnt_position spawn_pos;
        const bool did_get_spawn = eng_map_get_pos_from_coords(spawn_coords, spawn_pos);
        if (!did_get_spawn) return(false);

        cmpnt_position pos_connor;
        pos_connor.x = spawn_pos.x;
        pos_connor.y = spawn_pos.y + 0.1f;
        pos_connor.z = spawn_pos.z;

        // connor didn't walk here, so jig doesn't swing across from wherever he was
        player_rig->connor_prev_pos = pos_connor;

        // they arrive standing still, not carrying their speed from before
        const cmpnt_velocity vel_zero = {0};

        bool did_place = true;
        did_place &= eng_cmpnt_update_map_coords (player_rig->connor_id,     spawn_coords);
        did_place &= eng_cmpnt_update_position   (player_rig->connor_id,     pos_connor);
        did_place &= eng_cmpnt_update_velocity   (player_rig->connor_id,     vel_zero);

        // drawn where they landed, not sliding there from where they were
        did_place &= eng_cmpnt_snap_position     (player_rig->connor_id);

        // jig goes back to connor's left
        did_place &= game_jig_spawn              (&player_rig->jig, spawn_coords);
        assert(did_place);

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

        // lookup the components
        cmpnt_position pos_connor;
        const bool did_lookup_connor  = eng_cmpnt_lookup_position(player_rig->connor_id,     pos_connor);
        assert(did_lookup_connor);
        
        // update the rig 
        game_player_rig_update_timers       (player_rig, dt_s);
        game_player_rig_accumulate_forces   (player_rig);
        game_player_rig_update_connor_state (player_rig);
        game_player_rig_update_sprites      (player_rig);
        game_player_rig_render              (player_rig);

        // jig follows connor, and is drawn over him
        game_jig_update_and_render(&player_rig->jig, pos_connor, player_rig->connor_prev_pos, dt_s);
        player_rig->connor_prev_pos = pos_connor;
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
            player_rig->connor_id,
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
    
    inline void
    game_player_rig_update_timers(
        game_player_rig* player_rig,
        const f32        dt_s) {

        player_rig->walk_timer += dt_s;

        if (player_rig->walk_timer >= GAME_PLAYER_RIG_WALK_TIME) {
            player_rig->walk_timer         = 0.0f;
            player_rig->walk_cycle_change  = true;
        }
    }
    
    inline void
    game_player_rig_accumulate_forces(
        game_player_rig* player_rig) {

        // get player input, while it's locked connor gets no new forces and slows to a stop
        const bool is_unlocked = !player_rig->is_input_locked;
        const bool move_left   = is_unlocked && eng_input_is_key_down (input_keycode_e_a);
        const bool move_right  = is_unlocked && eng_input_is_key_down (input_keycode_e_d);
        const bool move_up     = is_unlocked && eng_input_is_key_down (input_keycode_e_w);
        const bool move_down   = is_unlocked && eng_input_is_key_down (input_keycode_e_s);

        // add movement forces to connor
        vec3 connor_force = {0};
        if (move_left) {
            connor_force.x -= 10.0f;
            player_rig->connor_direction = game_character_direction_e_left;
        } 
        if (move_right) {
            connor_force.x += 10.0f;
            player_rig->connor_direction = game_character_direction_e_right;
        }
        if (move_up){
            connor_force.z -= 10.0f;
        }    
        if (move_down){
            connor_force.z += 10.0f;
        }  
        eng_entity_add_force (player_rig->connor_id, connor_force);
    }
    
    inline void
    game_player_rig_update_connor_state(
        game_player_rig* player_rig) {

        const bool is_connor_moving = eng_entity_is_moving(player_rig->connor_id);
        const bool is_facing_left   = player_rig->connor_direction == game_character_direction_e_left;
        const bool is_facing_right  = player_rig->connor_direction == game_character_direction_e_right;
        const bool is_moving_left   = is_connor_moving  && is_facing_left;
        const bool is_moving_right  = is_connor_moving  && is_facing_right;
        const bool is_idle_left     = !is_connor_moving && is_facing_left; 
        const bool is_idle_right    = !is_connor_moving && is_facing_right; 

        if      (is_idle_left)  player_rig->connor_state = game_character_state_e_idle_left;
        else if (is_idle_right) player_rig->connor_state = game_character_state_e_idle_right;

        if (is_moving_left && player_rig->walk_cycle_change) {
            switch (player_rig->connor_state.val) {
                case (game_character_state_e_walk_left_1):  player_rig->connor_state = game_character_state_e_walk_left_2; break;
                case (game_character_state_e_walk_left_2):  player_rig->connor_state = game_character_state_e_walk_left_3; break;
                case (game_character_state_e_walk_left_3):  player_rig->connor_state = game_character_state_e_walk_left_4; break;
                default:                                 player_rig->connor_state = game_character_state_e_walk_left_1; break; 
            }
            player_rig->walk_cycle_change = false;
        }
        else if (is_moving_right && player_rig->walk_cycle_change) {
        
            switch (player_rig->connor_state.val) {
                case (game_character_state_e_walk_right_1): player_rig->connor_state = game_character_state_e_walk_right_2; break;
                case (game_character_state_e_walk_right_2): player_rig->connor_state = game_character_state_e_walk_right_3; break;
                case (game_character_state_e_walk_right_3): player_rig->connor_state = game_character_state_e_walk_right_4; break;
                default:                                 player_rig->connor_state = game_character_state_e_walk_right_1; break; 
            }
            player_rig->walk_cycle_change = false;
        }
    }
    
    inline void
    game_player_rig_update_sprites(
        game_player_rig* player_rig) {

        const cchar* connor_sprite = game_player_rig_get_connor_sprite(player_rig); 
        eng_entity_set_sprite(player_rig->connor_id, "CORE-SPRITES", connor_sprite);
    }
    
    inline void
    game_player_rig_render(
        game_player_rig* player_rig) {

        // render quads
        eng_entity_render(player_rig->connor_id);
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
    
    inline const cchar*
    game_player_rig_get_connor_sprite(
        const game_player_rig* player_rig) {

        switch (player_rig->connor_state.val) {
            case (game_character_state_e_idle_left):    return("CONNOR-LEFT"); 
            case (game_character_state_e_idle_right):   return("CONNOR-RIGHT");
            case (game_character_state_e_walk_left_1):  return("CNNR-WLK-0");  
            case (game_character_state_e_walk_left_2):  return("CNNR-WLK-1");  
            case (game_character_state_e_walk_left_3):  return("CNNR-WLK-2");  
            case (game_character_state_e_walk_left_4):  return("CNNR-WLK-3");  
            case (game_character_state_e_walk_right_1): return("CNNR-WLK-4");  
            case (game_character_state_e_walk_right_2): return("CNNR-WLK-5");  
            case (game_character_state_e_walk_right_3): return("CNNR-WLK-6");  
            case (game_character_state_e_walk_right_4): return("CNNR-WLK-7");  
            default:                                 return("CONNOR-RIGHT");
        }
    }
};
