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

    // jig follows behind connor, this far to his left or his right
    // when connor moves towards jig, jig's anchor holds its ground and connor walks past it,
    // which leaves jig behind him on the other side
    static constexpr f32 GAME_PLAYER_RIG_JIG_OFFSET_X     = 0.175f;

    // on the way across, the anchor swings out this far towards the camera
    // so jig arcs around connor instead of passing through him
    static constexpr f32 GAME_PLAYER_RIG_JIG_ARC_DEPTH    = 0.3f;

    // how fast the anchor settles on the nearest side when connor stops part way
    static constexpr f32 GAME_PLAYER_RIG_JIG_SETTLE_SPEED = 0.25f;

    // jig is always flying, so his anchor bobs up and down
    static constexpr f32 GAME_PLAYER_RIG_JIG_BOB_HEIGHT   = 0.02f;
    static constexpr f32 GAME_PLAYER_RIG_JIG_BOB_PERIOD_S = 1.6f;

    // jig faces connor, and only turns around once connor is this far past him
    // so he doesn't flicker between sprites while they're level
    static constexpr f32 GAME_PLAYER_RIG_JIG_TURN_DEADZONE = 0.02f;

    // jig leaves a trail of sparks behind him
    static constexpr u32 GAME_PLAYER_RIG_JIG_TRAIL_COUNT          = 48;
    static constexpr f32 GAME_PLAYER_RIG_JIG_TRAIL_LIFESPAN_MS    = 600.0f;
    static constexpr f32 GAME_PLAYER_RIG_JIG_TRAIL_SPAWN_DELAY_MS = 12.5f;

    // the trail thins out as jig slows down
    // the spawn delay above is for when he is at full speed, this one is for when he is still
    static constexpr f32 GAME_PLAYER_RIG_JIG_TRAIL_SPAWN_DELAY_IDLE_MS = 100.0f;
    static constexpr f32 GAME_PLAYER_RIG_JIG_TRAIL_FULL_SPEED          = 1.0f;
    static constexpr f32 GAME_PLAYER_RIG_JIG_TRAIL_SPAWN_RADIUS   = 0.05f;
    static constexpr f32 GAME_PLAYER_RIG_JIG_TRAIL_SIZE           = 0.008f;
    static constexpr f32 GAME_PLAYER_RIG_JIG_TRAIL_SPEED          = 0.12f;

    static constexpr f32 GAME_PLAYER_RIG_WALK_TIME = 0.1f;

    // how long each frame of jig's flying cycle is shown, in seconds
    // he flaps faster while he follows connor and slows down when he's idle
    static constexpr f32 GAME_PLAYER_RIG_JIG_FLY_TIME_MOVING = 0.01f;
    static constexpr f32 GAME_PLAYER_RIG_JIG_FLY_TIME_IDLE   = 0.05f;

    // how fast jig has to be going to flap at the moving pace
    static constexpr f32 GAME_PLAYER_RIG_JIG_FLY_FULL_SPEED  = 0.5f;

    // how quickly the flap pace catches up to his speed, higher is snappier
    // it closes about 63% of the gap every 1 / this many seconds
    static constexpr f32 GAME_PLAYER_RIG_JIG_FLY_EASE_RATE   = 2.0f;

    // jig's states are laid out as 4 frames facing left, then 4 frames facing right
    static constexpr u32 GAME_PLAYER_RIG_JIG_FLY_FRAME_COUNT = 4;

    inline f32          game_player_rig_clamp_camera_focus  (const f32 coord,const f32 bounds_min,const f32 bounds_max,const f32 margin);
    inline const cchar* game_player_rig_get_connor_sprite   (const game_player_rig* player_rig);
    inline const cchar* game_player_rig_get_jig_sprite      (const game_player_rig* player_rig);
    inline void         game_player_rig_update_timers       (game_player_rig* player_rig, const f32 dt_s);
    inline void         game_player_rig_accumulate_forces   (game_player_rig* player_rig);
    inline void         game_player_rig_update_connor_state (game_player_rig* player_rig);
    inline void         game_player_rig_update_jig_anchor   (game_player_rig* player_rig, cmpnt_position& pos_anchor, cmpnt_position& pos_connor, const f32 dt_s);
    inline void         game_player_rig_update_jig_state    (game_player_rig* player_rig, cmpnt_position& pos_jig, const cmpnt_position& pos_connor, const cmpnt_velocity& jig_fly_velocity, const f32 dt_s);
    inline void         game_player_rig_update_jig_trail    (game_player_rig* player_rig, const cmpnt_velocity& vel_jig);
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
        player_rig->jig.id        = eng_entity_create("JIG");
        player_rig->jig.anchor_id = eng_entity_create("JIG-ANCHOR");

        assert(player_rig->connor_id     != ENTITY_ID_INVALID);
        assert(player_rig->jig.id        != ENTITY_ID_INVALID);
        assert(player_rig->jig.anchor_id != ENTITY_ID_INVALID);

        // the rig isn't on a map until it's placed, game_player_rig_place puts it on one
        player_rig->current_map_hnd = {INVALID_HANDLE};

        // jig starts on connor's left
        player_rig->jig.offset_x   = -GAME_PLAYER_RIG_JIG_OFFSET_X;
        player_rig->jig.bob_time_s = 0.0f;
        player_rig->connor_prev_x  = 0.0f;

        // the positions are set when the rig is placed
        atype_sprite quad_connor  = {0};
        quad_connor.color.hex   = 0xFFFFFFFF;
        quad_connor.quad.width  = 0.2;
        quad_connor.quad.height = 0.2;

        atype_sprite quad_jig  = {0};
        quad_jig.color.hex   =  0xFFFFFFFF;
        quad_jig.quad.width  =  0.2;
        quad_jig.quad.height =  0.2;

        cmpnt_term_velocity tv;
        tv.x = 1.00f;
        tv.y = 1.00f;
        tv.z = 1.00f;
      
        cmpnt_spring jig_spring;
        jig_spring.id          = player_rig->jig.id;
        jig_spring.anchor      = player_rig->jig.anchor_id;
        jig_spring.stiffness   = 40.0f;
        jig_spring.damping     = 5.0f; 
        jig_spring.rest_length = 0.001f;

        cmpnt_position anchor_pos = {0};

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

        eng_entity_add_components      (player_rig->jig.id, ARCHETYPE_PHYSICS_SPRITE);
        eng_entity_add_components      (player_rig->jig.id, cmpnt_type_e_spring);
        eng_entity_add_components      (player_rig->jig.id, cmpnt_type_e_sprite);
        eng_cmpnt_update_quad          (player_rig->jig.id, quad_jig);
        eng_cmpnt_update_inv_mass      (player_rig->jig.id, inv_mass);
        eng_cmpnt_update_drag          (player_rig->jig.id, drag); 
        eng_cmpnt_update_term_velocity (player_rig->jig.id, tv);
        eng_cmpnt_update_spring        (player_rig->jig.id, jig_spring);

        // add the sprites
        bool did_add_sprites = true;
        did_add_sprites &= eng_entity_set_sprite(player_rig->connor_id, "CORE-SPRITES", "CONNOR-RIGHT");
        did_add_sprites &= eng_entity_set_sprite(player_rig->jig.id,    "CORE-SPRITES", "JIG-FLY-RIGHT-0");
        assert(did_add_sprites);

        // the emitter spawns in every direction until it is stopped,
        // and the component keeps it on jig as he moves
        particle_radial_props jig_trail_props;
        jig_trail_props.speed         = GAME_PLAYER_RIG_JIG_TRAIL_SPEED;
        jig_trail_props.is_continuous = true;

        cmpnt_particle_emitter jig_trail;
        jig_trail.hnd = eng_particle_emitter_create_radial(
            "JIG-TRAIL",
            GAME_PLAYER_RIG_JIG_TRAIL_COUNT,
            GAME_PLAYER_RIG_JIG_TRAIL_LIFESPAN_MS,
            GAME_PLAYER_RIG_JIG_TRAIL_SPAWN_DELAY_MS,
            GAME_PLAYER_RIG_JIG_TRAIL_SPAWN_RADIUS,
            GAME_PLAYER_RIG_JIG_TRAIL_SIZE,
            GAME_PLAYER_RIG_JIG_TRAIL_SIZE,
            0x83A598FF,
            0x45858800,
            jig_trail_props
        );
        assert(jig_trail.hnd != INVALID_HANDLE);

        eng_entity_add_components         (player_rig->jig.id, cmpnt_type_e_particle_emitter);
        eng_cmpnt_update_particle_emitter (player_rig->jig.id, jig_trail);
        eng_particle_emitter_start        (jig_trail.hnd, quad_jig.position);

        eng_entity_add_components      (player_rig->jig.anchor_id, cmpnt_type_e_position);
        eng_cmpnt_update_position      (player_rig->jig.anchor_id, anchor_pos);
    
        player_rig->walk_timer       = 0.0f;
        player_rig->connor_state     = game_character_state_e_idle_right;
        player_rig->connor_direction = game_character_direction_e_right;

        player_rig->jig.fly_progress  = 0.0f;
        player_rig->jig.fly_blend     = 0.0f;
        player_rig->jig.state         = game_jig_state_e_right_0;
        player_rig->jig.direction     = game_character_direction_e_right;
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

        // jig goes back to connor's left, so he doesn't swing across from wherever he was
        player_rig->jig.offset_x  = -GAME_PLAYER_RIG_JIG_OFFSET_X;
        player_rig->connor_prev_x = spawn_pos.x;
        const f32 jig_offset_x    = player_rig->jig.offset_x;

        cmpnt_position pos_connor;
        pos_connor.x = spawn_pos.x;
        pos_connor.y = spawn_pos.y + 0.1f;
        pos_connor.z = spawn_pos.z;

        cmpnt_position pos_jig;
        pos_jig.x = spawn_pos.x + jig_offset_x;
        pos_jig.y = spawn_pos.y + 0.2f;
        pos_jig.z = spawn_pos.z;

        cmpnt_position pos_anchor;
        pos_anchor.x = spawn_pos.x + jig_offset_x;
        pos_anchor.y = spawn_pos.y + 0.1f;
        pos_anchor.z = spawn_pos.z;

        // they arrive standing still, not carrying their speed from before
        const cmpnt_velocity vel_zero = {0};

        bool did_place = true;
        did_place &= eng_cmpnt_update_map_coords (player_rig->connor_id,     spawn_coords);
        did_place &= eng_cmpnt_update_position   (player_rig->connor_id,     pos_connor);
        did_place &= eng_cmpnt_update_velocity   (player_rig->connor_id,     vel_zero);
        did_place &= eng_cmpnt_update_position   (player_rig->jig.id,        pos_jig);
        did_place &= eng_cmpnt_update_velocity   (player_rig->jig.id,        vel_zero);
        did_place &= eng_cmpnt_update_position   (player_rig->jig.anchor_id, pos_anchor);

        // drawn where they landed, not sliding there from where they were
        did_place &= eng_cmpnt_snap_position     (player_rig->connor_id);
        did_place &= eng_cmpnt_snap_position     (player_rig->jig.id);
        did_place &= eng_cmpnt_snap_position     (player_rig->jig.anchor_id);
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
        cmpnt_position pos_anchor;
        cmpnt_position pos_connor;
        cmpnt_position pos_jig;
        cmpnt_velocity vel_jig;
        const bool did_lookup_anchor  = eng_cmpnt_lookup_position(player_rig->jig.anchor_id, pos_anchor);
        const bool did_lookup_connor  = eng_cmpnt_lookup_position(player_rig->connor_id,     pos_connor);
        const bool did_lookup_jig_pos = eng_cmpnt_lookup_position(player_rig->jig.id,        pos_jig); 
        const bool did_lookup_jig_vel = eng_cmpnt_lookup_velocity(player_rig->jig.id,        vel_jig);
        assert(did_lookup_anchor);
        assert(did_lookup_connor);
        assert(did_lookup_jig_pos);
        assert(did_lookup_jig_vel);
        
        // update the rig 
        game_player_rig_update_timers       (player_rig, dt_s);
        game_player_rig_accumulate_forces   (player_rig);
        game_player_rig_update_connor_state (player_rig);
        game_player_rig_update_jig_anchor   (player_rig, pos_anchor, pos_connor, dt_s);
        game_player_rig_update_jig_state    (player_rig, pos_jig,    pos_connor, vel_jig, dt_s);
        game_player_rig_update_jig_trail    (player_rig, vel_jig);
        game_player_rig_update_sprites      (player_rig);
        game_player_rig_render              (player_rig);
        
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
    game_player_rig_update_jig_anchor(
        game_player_rig* player_rig,
        cmpnt_position&  pos_anchor,
        cmpnt_position&  pos_connor,
        const f32        dt_s) {

        // move jig's anchor point to follow connor

        // the anchor holds its ground while connor moves,
        // so it slides across to whichever side is behind him
        const f32 connor_delta_x   = pos_connor.x - player_rig->connor_prev_x;
        player_rig->connor_prev_x  = pos_connor.x;
        player_rig->jig.offset_x  -= connor_delta_x;

        // settle on the nearest side
        const f32 settle_step = GAME_PLAYER_RIG_JIG_SETTLE_SPEED * dt_s;
        if (player_rig->jig.offset_x < 0.0f) player_rig->jig.offset_x -= settle_step;
        else                                 player_rig->jig.offset_x += settle_step;

        // the anchor never gets further away than either side
        if (player_rig->jig.offset_x < -GAME_PLAYER_RIG_JIG_OFFSET_X) player_rig->jig.offset_x = -GAME_PLAYER_RIG_JIG_OFFSET_X;
        if (player_rig->jig.offset_x >  GAME_PLAYER_RIG_JIG_OFFSET_X) player_rig->jig.offset_x =  GAME_PLAYER_RIG_JIG_OFFSET_X;

        // swing the anchor out along an arc on the way across
        // it is furthest out when it is level with connor and back in line at either side
        const f32 arc_x     = player_rig->jig.offset_x / GAME_PLAYER_RIG_JIG_OFFSET_X;
        const f32 arc_depth = sqrtf(1.0f - (arc_x * arc_x)) * GAME_PLAYER_RIG_JIG_ARC_DEPTH;

        // bob the anchor up and down, the spring carries jig along with it
        // the time wraps every period so it stays small
        player_rig->jig.bob_time_s = fmodf(player_rig->jig.bob_time_s + dt_s, GAME_PLAYER_RIG_JIG_BOB_PERIOD_S);
        const f32 bob_angle        = (player_rig->jig.bob_time_s / GAME_PLAYER_RIG_JIG_BOB_PERIOD_S) * 6.28318531f;
        const f32 bob_height       = sinf(bob_angle) * GAME_PLAYER_RIG_JIG_BOB_HEIGHT;

        pos_anchor.x = pos_connor.x + player_rig->jig.offset_x;
        pos_anchor.y = pos_connor.y + 0.100f + bob_height;
        pos_anchor.z = pos_connor.z + arc_depth;
        const bool did_update_anchor = eng_cmpnt_update_position(player_rig->jig.anchor_id, pos_anchor);
        assert(did_update_anchor);
    }

    inline void
    game_player_rig_update_jig_state(
        game_player_rig*      player_rig,
        cmpnt_position&       pos_jig, 
        const cmpnt_position& pos_connor,
        const cmpnt_velocity& jig_fly_velocity,
        const f32             dt_s) {

        // jig faces connor, connor being to his right is a positive difference
        // he only turns around once connor passes him
        const f32  jig_to_connor_x = pos_connor.x - pos_jig.x;
        const bool connor_is_right = (jig_to_connor_x >  GAME_PLAYER_RIG_JIG_TURN_DEADZONE);
        const bool connor_is_left  = (jig_to_connor_x < -GAME_PLAYER_RIG_JIG_TURN_DEADZONE);

        if      (connor_is_right) player_rig->jig.direction = game_character_direction_e_right;
        else if (connor_is_left)  player_rig->jig.direction = game_character_direction_e_left;

        // jig flaps faster the faster he goes, 0 is idle and 1 is following connor
        f32 jig_fly_target = 0.0f;
        const f32 jig_fly_speed = sqrtf(
            (jig_fly_velocity.x * jig_fly_velocity.x) +
            (jig_fly_velocity.y * jig_fly_velocity.y) +
            (jig_fly_velocity.z * jig_fly_velocity.z)
        );
        jig_fly_target = jig_fly_speed / GAME_PLAYER_RIG_JIG_FLY_FULL_SPEED;
        if (jig_fly_target > 1.0f) jig_fly_target = 1.0f;

        // ease towards the target, so he winds up and settles down smoothly
        // this is frame rate independent
        const f32 jig_fly_ease = 1.0f - expf(-GAME_PLAYER_RIG_JIG_FLY_EASE_RATE * dt_s);
        player_rig->jig.fly_blend += (jig_fly_target - player_rig->jig.fly_blend) * jig_fly_ease;

        // blend the frame rate rather than the frame time, so the pace changes evenly
        const f32 jig_fly_rate_idle   = 1.0f / GAME_PLAYER_RIG_JIG_FLY_TIME_IDLE;
        const f32 jig_fly_rate_moving = 1.0f / GAME_PLAYER_RIG_JIG_FLY_TIME_MOVING;
        const f32 jig_fly_rate        = jig_fly_rate_idle + ((jig_fly_rate_moving - jig_fly_rate_idle) * player_rig->jig.fly_blend);

        // jig is always flying, so his cycle never stops
        // progress is counted in frames, so a change of pace never skips or repeats one
        u32 jig_frame = player_rig->jig.state.val % GAME_PLAYER_RIG_JIG_FLY_FRAME_COUNT;
        player_rig->jig.fly_progress += dt_s * jig_fly_rate;
        while (player_rig->jig.fly_progress >= 1.0f) {
            player_rig->jig.fly_progress -= 1.0f;
            jig_frame = (jig_frame + 1) % GAME_PLAYER_RIG_JIG_FLY_FRAME_COUNT;
        }

        // when he turns around he stays on the same frame, so his wings don't skip
        const u32 jig_direction_first_state = (player_rig->jig.direction == game_character_direction_e_left)
            ? game_jig_state_e_left_0
            : game_jig_state_e_right_0;
        player_rig->jig.state = jig_direction_first_state + jig_frame;

    }

    inline void
    game_player_rig_update_jig_trail(
        game_player_rig*      player_rig,
        const cmpnt_velocity& vel_jig) {

        // spawn more of jig's trail the faster he moves
        // the spawn rate is what ramps, so the trail thickens evenly as he speeds up
        cmpnt_particle_emitter jig_trail;
        particle_emitter_info  jig_trail_info;
        const bool has_jig_trail = (
            eng_cmpnt_lookup_particle_emitter (player_rig->jig.id, jig_trail)    &&
            eng_particle_emitter_get_info     (jig_trail.hnd,      jig_trail_info)
        );
        if (has_jig_trail) {

            const f32 jig_speed = sqrtf(
                (vel_jig.x * vel_jig.x) +
                (vel_jig.y * vel_jig.y) +
                (vel_jig.z * vel_jig.z)
            );
            f32 jig_speed_normal = jig_speed / GAME_PLAYER_RIG_JIG_TRAIL_FULL_SPEED;
            if (jig_speed_normal > 1.0f) jig_speed_normal = 1.0f;

            const f32 spawn_rate_idle = 1.0f / GAME_PLAYER_RIG_JIG_TRAIL_SPAWN_DELAY_IDLE_MS;
            const f32 spawn_rate_full = 1.0f / GAME_PLAYER_RIG_JIG_TRAIL_SPAWN_DELAY_MS;
            const f32 spawn_rate      = spawn_rate_idle + ((spawn_rate_full - spawn_rate_idle) * jig_speed_normal);

            jig_trail_info.spawn_delay_ms = 1.0f / spawn_rate;
            eng_particle_emitter_update(jig_trail.hnd, jig_trail_info);
        }
    }

    inline void
    game_player_rig_update_sprites(
        game_player_rig* player_rig) {

        const cchar* connor_sprite = game_player_rig_get_connor_sprite(player_rig); 
        const cchar* jig_sprite    = game_player_rig_get_jig_sprite(player_rig);
        eng_entity_set_sprite(player_rig->connor_id, "CORE-SPRITES", connor_sprite);
        eng_entity_set_sprite(player_rig->jig.id,    "CORE-SPRITES", jig_sprite);
    }
    
    inline void
    game_player_rig_render(
        game_player_rig* player_rig) {

        // render quads
        eng_entity_render(player_rig->connor_id);
        eng_entity_render(player_rig->jig.id);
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
    
    inline const cchar*
    game_player_rig_get_jig_sprite(
        const game_player_rig* player_rig) {

        switch (player_rig->jig.state.val) {
            case (game_jig_state_e_left_0):  return("JIG-FLY-LEFT-0");
            case (game_jig_state_e_left_1):  return("JIG-FLY-LEFT-1");
            case (game_jig_state_e_left_2):  return("JIG-FLY-LEFT-2");
            case (game_jig_state_e_left_3):  return("JIG-FLY-LEFT-3");
            case (game_jig_state_e_right_0): return("JIG-FLY-RIGHT-0");
            case (game_jig_state_e_right_1): return("JIG-FLY-RIGHT-1");
            case (game_jig_state_e_right_2): return("JIG-FLY-RIGHT-2");
            case (game_jig_state_e_right_3): return("JIG-FLY-RIGHT-3");
            default:                         return("JIG-FLY-RIGHT-0");
        }
    }
};
