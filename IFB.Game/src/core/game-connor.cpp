#pragma once

#include "ifb-game.hpp"
#include "ifb-engine.hpp"
#include "ifb.hpp"
#include <cassert>

namespace ifb {

    // how long each frame of connor's walk cycle is shown, in seconds
    static constexpr f32 GAME_CONNOR_WALK_TIME = 0.1f;

    inline void         game_connor_update_timers     (game_connor* connor, const f32 dt_s);
    inline void         game_connor_accumulate_forces (game_connor* connor, const bool is_input_locked);
    inline void         game_connor_update_state      (game_connor* connor);
    inline const cchar* game_connor_get_sprite_name   (const game_connor* connor);

    IFB_GAME void
    game_connor_init(
        game_connor* connor) {

        assert(connor);

        connor->id = eng_entity_create("CONNOR");
        assert(connor->id != ENTITY_ID_INVALID);

        // the positions are set when he spawns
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
        eng_entity_add_components      (connor->id, ARCHETYPE_PHYSICS_SPRITE);
        eng_entity_add_components      (connor->id, cmpnt_type_e_map_coords);
        eng_entity_add_components      (connor->id, cmpnt_type_e_sprite);
        eng_entity_add_components      (connor->id, cmpnt_type_e_bounds);
        eng_cmpnt_update_quad          (connor->id, quad_connor);
        eng_cmpnt_update_bounds        (connor->id, bounds_connor);
        eng_cmpnt_update_inv_mass      (connor->id, inv_mass);
        eng_cmpnt_update_drag          (connor->id, drag); 
        eng_cmpnt_update_term_velocity (connor->id, tv);

        // add the sprites
        bool did_add_sprites = true;
        did_add_sprites &= eng_entity_set_sprite(connor->id, "CORE-SPRITES", "CONNOR-RIGHT");
        assert(did_add_sprites);

        connor->prev_pos          = {0};
        connor->walk_timer        = 0.0f;
        connor->state             = game_character_state_e_idle_right;
        connor->direction         = game_character_direction_e_right;
        connor->walk_cycle_change = false;
    }

    // false if the coordinates aren't on the map, and connor stays where he was
    IFB_GAME bool
    game_connor_spawn(
        game_connor*            connor,
        const cmpnt_map_coords& map_coords) {

        assert(connor);

        // get the initial position from the map coordinates
        cmpnt_position spawn_pos;
        const bool did_get_spawn = eng_map_get_pos_from_coords(map_coords, spawn_pos);
        if (!did_get_spawn) return(false);

        cmpnt_position pos_connor;
        pos_connor.x = spawn_pos.x;
        pos_connor.y = spawn_pos.y + 0.1f;
        pos_connor.z = spawn_pos.z;

        // connor didn't walk here, so jig doesn't swing across from wherever he was
        connor->prev_pos = pos_connor;

        // he arrives standing still, not carrying his speed from before
        const cmpnt_velocity vel_zero = {0};

        // he's drawn where he landed, not sliding there from where he was
        bool did_spawn = true;
        did_spawn &= eng_cmpnt_update_map_coords (connor->id, map_coords);
        did_spawn &= eng_cmpnt_update_position   (connor->id, pos_connor);
        did_spawn &= eng_cmpnt_update_velocity   (connor->id, vel_zero);
        did_spawn &= eng_cmpnt_snap_position     (connor->id);
        assert(did_spawn);

        return(true);
    }

    IFB_GAME void
    game_connor_update_and_render(
        game_connor* connor,
        const bool   is_input_locked,
        const f32    dt_s) {

        assert(connor);
        assert(connor->id != ENTITY_ID_INVALID);

        game_connor_update_timers     (connor, dt_s);
        game_connor_accumulate_forces (connor, is_input_locked);
        game_connor_update_state      (connor);

        const cchar* connor_sprite = game_connor_get_sprite_name(connor);
        eng_entity_set_sprite(connor->id, "CORE-SPRITES", connor_sprite);
        eng_entity_render(connor->id);
    }

    inline void
    game_connor_update_timers(
        game_connor* connor,
        const f32    dt_s) {

        connor->walk_timer += dt_s;

        if (connor->walk_timer >= GAME_CONNOR_WALK_TIME) {
            connor->walk_timer        = 0.0f;
            connor->walk_cycle_change = true;
        }
    }
    
    inline void
    game_connor_accumulate_forces(
        game_connor* connor,
        const bool   is_input_locked) {

        // get player input, while it's locked connor gets no new forces and slows to a stop
        const bool is_unlocked = !is_input_locked;
        const bool move_left   = is_unlocked && eng_input_is_key_down (input_keycode_e_a);
        const bool move_right  = is_unlocked && eng_input_is_key_down (input_keycode_e_d);
        const bool move_up     = is_unlocked && eng_input_is_key_down (input_keycode_e_w);
        const bool move_down   = is_unlocked && eng_input_is_key_down (input_keycode_e_s);

        // add movement forces to connor
        vec3 connor_force = {0};
        if (move_left) {
            connor_force.x -= 10.0f;
            connor->direction = game_character_direction_e_left;
        } 
        if (move_right) {
            connor_force.x += 10.0f;
            connor->direction = game_character_direction_e_right;
        }
        if (move_up){
            connor_force.z -= 10.0f;
        }    
        if (move_down){
            connor_force.z += 10.0f;
        }  
        eng_entity_add_force (connor->id, connor_force);
    }
    
    inline void
    game_connor_update_state(
        game_connor* connor) {

        const bool is_connor_moving = eng_entity_is_moving(connor->id);
        const bool is_facing_left   = connor->direction == game_character_direction_e_left;
        const bool is_facing_right  = connor->direction == game_character_direction_e_right;
        const bool is_moving_left   = is_connor_moving  && is_facing_left;
        const bool is_moving_right  = is_connor_moving  && is_facing_right;
        const bool is_idle_left     = !is_connor_moving && is_facing_left; 
        const bool is_idle_right    = !is_connor_moving && is_facing_right; 

        if      (is_idle_left)  connor->state = game_character_state_e_idle_left;
        else if (is_idle_right) connor->state = game_character_state_e_idle_right;

        if (is_moving_left && connor->walk_cycle_change) {
            switch (connor->state.val) {
                case (game_character_state_e_walk_left_1):  connor->state = game_character_state_e_walk_left_2; break;
                case (game_character_state_e_walk_left_2):  connor->state = game_character_state_e_walk_left_3; break;
                case (game_character_state_e_walk_left_3):  connor->state = game_character_state_e_walk_left_4; break;
                default:                                    connor->state = game_character_state_e_walk_left_1; break; 
            }
            connor->walk_cycle_change = false;
        }
        else if (is_moving_right && connor->walk_cycle_change) {
        
            switch (connor->state.val) {
                case (game_character_state_e_walk_right_1): connor->state = game_character_state_e_walk_right_2; break;
                case (game_character_state_e_walk_right_2): connor->state = game_character_state_e_walk_right_3; break;
                case (game_character_state_e_walk_right_3): connor->state = game_character_state_e_walk_right_4; break;
                default:                                    connor->state = game_character_state_e_walk_right_1; break; 
            }
            connor->walk_cycle_change = false;
        }
    }

    inline const cchar*
    game_connor_get_sprite_name(
        const game_connor* connor) {

        switch (connor->state.val) {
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
            default:                                    return("CONNOR-RIGHT");
        }
    }
};
