#pragma once

#include "ifb-game.hpp"
#include "ifb-engine.hpp"
#include "ifb.hpp"
#include <cassert>
#include <math.h>

namespace ifb {
 
    // jig follows behind connor, this far to his left or his right
    // when connor moves towards jig, jig's anchor holds its ground and connor walks past it,
    // which leaves jig behind him on the other side
    static constexpr f32 GAME_JIG_OFFSET_X     = 0.175f;
    // on the way across, the anchor swings out this far towards the camera
    // so jig arcs around connor instead of passing through him
    static constexpr f32 GAME_JIG_ARC_DEPTH    = 0.3f;

    // how fast the anchor settles on the nearest side when connor stops part way
    static constexpr f32 GAME_JIG_SETTLE_SPEED = 0.25f;

    // jig is always flying, so his anchor bobs up and down
    static constexpr f32 GAME_JIG_BOB_HEIGHT   = 0.02f;
    static constexpr f32 GAME_JIG_BOB_PERIOD_S = 1.6f;

    // jig faces connor, and only turns around once connor is this far past him
    // so he doesn't flicker between sprites while they're level
    static constexpr f32 GAME_JIG_TURN_DEADZONE = 0.02f;

    // jig leaves a trail of sparks behind him
    static constexpr u32 GAME_JIG_TRAIL_COUNT          = 48;
    static constexpr f32 GAME_JIG_TRAIL_LIFESPAN_MS    = 600.0f;
    static constexpr f32 GAME_JIG_TRAIL_SPAWN_DELAY_MS = 12.5f;

    // the trail thins out as jig slows down
    // the spawn delay above is for when he is at full speed, this one is for when he is still
    static constexpr f32 GAME_JIG_TRAIL_SPAWN_DELAY_IDLE_MS = 100.0f;
    static constexpr f32 GAME_JIG_TRAIL_FULL_SPEED          = 1.0f;
    static constexpr f32 GAME_JIG_TRAIL_SPAWN_RADIUS   = 0.05f;
    static constexpr f32 GAME_JIG_TRAIL_SIZE           = 0.008f;
    static constexpr f32 GAME_JIG_TRAIL_SPEED          = 0.12f;
    
    // how long each frame of jig's flying cycle is shown, in seconds
    // he flaps faster while he follows connor and slows down when he's idle
    static constexpr f32 GAME_JIG_FLY_TIME_MOVING = 0.01f;
    static constexpr f32 GAME_JIG_FLY_TIME_IDLE   = 0.05f;

    // how fast jig has to be going to flap at the moving pace
    static constexpr f32 GAME_JIG_FLY_FULL_SPEED  = 0.5f;

    // how quickly the flap pace catches up to his speed, higher is snappier
    // it closes about 63% of the gap every 1 / this many seconds
    static constexpr f32 GAME_JIG_FLY_EASE_RATE   = 2.0f;

    // jig's sprites are laid out as 4 frames facing left, then 4 frames facing right
    static constexpr u32 GAME_JIG_FLY_FRAME_COUNT = 4;
    
    static constexpr u32 GAME_JIG_TRAIL_COLOR_PRIMARY   = 0x83A598FF;
    static constexpr u32 GAME_JIG_TRAIL_COLOR_SECONDARY = 0x45858800;

    inline void         game_jig_update_anchor   (game_jig* jig, const cmpnt_position& pos_connor_curr, const cmpnt_position& pos_connor_prev, const f32 dt_s);
    inline void         game_jig_update_sprite   (game_jig* jig, const cmpnt_position& pos_jig, const cmpnt_position& pos_connor, const cmpnt_velocity& jig_fly_velocity, const f32 dt_s);
    inline void         game_jig_update_trail    (game_jig* jig, const cmpnt_velocity& vel_jig);
    inline const cchar* game_jig_get_sprite_name (const game_jig* jig);

    IFB_GAME void
    game_jig_init(
        game_jig* jig) {

        assert(jig);

        jig->id           = eng_entity_create("JIG");
        jig->anchor_id    = eng_entity_create("JIG-ANCHOR");
        jig->offset_x     = -GAME_JIG_OFFSET_X;
        jig->bob_time_s   = 0.0f;
        jig->hover_pos    = {0};
        jig->is_following = true;
        jig->is_facing    = true;

        assert(jig->id        != ENTITY_ID_INVALID);
        assert(jig->anchor_id != ENTITY_ID_INVALID);
        
        atype_sprite quad_jig  = {0};
        quad_jig.color.hex   =  0xFFFFFFFF;
        quad_jig.quad.width  =  0.2;
        quad_jig.quad.height =  0.2;
        
        cmpnt_term_velocity tv;
        tv.x = 1.00f;
        tv.y = 1.00f;
        tv.z = 1.00f;
        
        cmpnt_spring jig_spring;
        jig_spring.id          = jig->id;
        jig_spring.anchor      = jig->anchor_id;
        jig_spring.stiffness   = 40.0f;
        jig_spring.damping     = 5.0f; 
        jig_spring.rest_length = 0.001f;
        
        cmpnt_position anchor_pos = {0};
        const f32 inv_mass = 0.50f;
        const f32 drag     = 0.01f;
        
        eng_entity_add_components      (jig->id, ARCHETYPE_PHYSICS_SPRITE);
        eng_entity_add_components      (jig->id, cmpnt_type_e_spring);
        eng_entity_add_components      (jig->id, cmpnt_type_e_sprite);
        eng_cmpnt_update_quad          (jig->id, quad_jig);
        eng_cmpnt_update_inv_mass      (jig->id, inv_mass);
        eng_cmpnt_update_drag          (jig->id, drag); 
        eng_cmpnt_update_term_velocity (jig->id, tv);
        eng_cmpnt_update_spring        (jig->id, jig_spring);
        
        const bool did_add_sprite = eng_entity_set_sprite(jig->id, "CORE-SPRITES", "JIG-FLY-RIGHT-0");
        assert(did_add_sprite);

        // the emitter spawns in every direction until it is stopped,
        // and the component keeps it on jig as he moves
        particle_radial_props jig_trail_props;
        jig_trail_props.speed         = GAME_JIG_TRAIL_SPEED;
        jig_trail_props.is_continuous = true;

        cmpnt_particle_emitter jig_trail;
        jig_trail.hnd = eng_particle_emitter_create_radial(
            "JIG-TRAIL",
            GAME_JIG_TRAIL_COUNT,
            GAME_JIG_TRAIL_LIFESPAN_MS,
            GAME_JIG_TRAIL_SPAWN_DELAY_MS,
            GAME_JIG_TRAIL_SPAWN_RADIUS,
            GAME_JIG_TRAIL_SIZE,
            GAME_JIG_TRAIL_SIZE,
            GAME_JIG_TRAIL_COLOR_PRIMARY, 
            GAME_JIG_TRAIL_COLOR_SECONDARY,
            jig_trail_props
        );
        assert(jig_trail.hnd != INVALID_HANDLE);

        eng_entity_add_components         (jig->id, cmpnt_type_e_particle_emitter);
        eng_cmpnt_update_particle_emitter (jig->id, jig_trail);
        eng_particle_emitter_start        (jig_trail.hnd, quad_jig.position);

        eng_entity_add_components      (jig->anchor_id, cmpnt_type_e_position);
        eng_cmpnt_update_position      (jig->anchor_id, anchor_pos);
        
        jig->fly_progress  = 0.0f;
        jig->fly_blend     = 0.0f;
        jig->sprite        = game_jig_sprite_e_right_0;
        jig->direction     = game_character_direction_e_right;
    }
    
    IFB_GAME bool 
    game_jig_spawn(
        game_jig*               jig,
        const cmpnt_map_coords& map_coords) {

        assert(jig);
       
        // get the initial position from the map coordinates
        cmpnt_position spawn_pos;
        const bool did_get_spawn = eng_map_get_pos_from_coords(map_coords, spawn_pos);
        if (!did_get_spawn) return(false);

        jig->offset_x  = -GAME_JIG_OFFSET_X;
       
        // jig position
        cmpnt_position pos_jig;
        pos_jig.x = spawn_pos.x + jig->offset_x;
        pos_jig.y = spawn_pos.y + 0.2f;
        pos_jig.z = spawn_pos.z;

        // if he isn't following, this is where he hovers
        jig->hover_pos = pos_jig;

        // spring anchor position
        cmpnt_position pos_anchor;
        pos_anchor.x = spawn_pos.x + jig->offset_x;
        pos_anchor.y = spawn_pos.y + 0.1f;
        pos_anchor.z = spawn_pos.z;
      
        // ensure jig spawns standing still
        const cmpnt_velocity vel_zero = {0};
       
        // update components
        bool did_spawn = true;
        did_spawn &= eng_cmpnt_update_position (jig->id,        pos_jig);
        did_spawn &= eng_cmpnt_update_velocity (jig->id,        vel_zero);
        did_spawn &= eng_cmpnt_update_position (jig->anchor_id, pos_anchor);
        did_spawn &= eng_cmpnt_snap_position   (jig->id);
        did_spawn &= eng_cmpnt_snap_position   (jig->anchor_id);
        
        return(did_spawn);
    }
    
    IFB_GAME void
    game_jig_update_and_render(
        game_jig*             jig,
        const cmpnt_position& pos_connor_curr,
        const cmpnt_position& pos_connor_prev,
        const f32             dt_s) {

        assert(jig);
        assert(jig->id        != ENTITY_ID_INVALID);
        assert(jig->anchor_id != ENTITY_ID_INVALID);
        
        cmpnt_position pos_jig;
        cmpnt_velocity vel_jig;
       
        bool did_lookup_cmpnts = true;
        did_lookup_cmpnts &= eng_cmpnt_lookup_position(jig->id, pos_jig); 
        did_lookup_cmpnts &= eng_cmpnt_lookup_velocity(jig->id, vel_jig);
        assert(did_lookup_cmpnts);

        game_jig_update_anchor (jig, pos_connor_curr, pos_connor_prev, dt_s);
        game_jig_update_sprite (jig, pos_jig, pos_connor_curr, vel_jig, dt_s);
        game_jig_update_trail  (jig, vel_jig);

        const cchar* jig_sprite = game_jig_get_sprite_name(jig);
        eng_entity_set_sprite(jig->id, "CORE-SPRITES", jig_sprite);
        eng_entity_render(jig->id);
    }
    
    IFB_GAME void
    game_jig_set_following(
        game_jig*  jig,
        const bool following) {

        assert(jig);
        jig->is_following = following;
    }
    
    inline void
    game_jig_update_anchor(
        game_jig*             jig,
        const cmpnt_position& pos_connor_curr,
        const cmpnt_position& pos_connor_prev,
        const f32             dt_s) {
       
        cmpnt_position pos_anchor;

        const bool did_lookup = eng_cmpnt_lookup_position(jig->anchor_id, pos_anchor);
        assert(did_lookup);
        
        if (jig->is_following) {

            // the anchor holds its ground while connor moves,
            // so it slides across to whichever side is behind him
            const f32 connor_delta_x = pos_connor_curr.x - pos_connor_prev.x;
            jig->offset_x -= connor_delta_x;

            // settle on the nearest side
            const f32 settle_step = GAME_JIG_SETTLE_SPEED * dt_s;
            if (jig->offset_x < 0.0f) jig->offset_x -= settle_step;
            else                      jig->offset_x += settle_step;
        }
        else {

            // keep track of which side of connor he's on,
            // so he comes back to that side when he starts following again
            jig->offset_x = jig->hover_pos.x - pos_connor_curr.x;
        }

        // the anchor never gets further away than either side
        if (jig->offset_x < -GAME_JIG_OFFSET_X) jig->offset_x = -GAME_JIG_OFFSET_X;
        if (jig->offset_x >  GAME_JIG_OFFSET_X) jig->offset_x =  GAME_JIG_OFFSET_X;

        if (jig->is_following) {

            // swing the anchor out along an arc on the way across
            // it is furthest out when it is level with connor and back in line at either side
            const f32 arc_x     = jig->offset_x / GAME_JIG_OFFSET_X;
            const f32 arc_depth = sqrtf(1.0f - (arc_x * arc_x)) * GAME_JIG_ARC_DEPTH;

            jig->hover_pos.x = pos_connor_curr.x + jig->offset_x;
            jig->hover_pos.y = pos_connor_curr.y + 0.100f;
            jig->hover_pos.z = pos_connor_curr.z + arc_depth;
        }

        // bob the anchor up and down, the spring carries jig along with it
        // the time wraps every period so it stays small
        jig->bob_time_s = fmodf(jig->bob_time_s + dt_s, GAME_JIG_BOB_PERIOD_S);
        const f32 bob_angle  = (jig->bob_time_s / GAME_JIG_BOB_PERIOD_S) * 6.28318531f;
        const f32 bob_height = sinf(bob_angle) * GAME_JIG_BOB_HEIGHT;

        pos_anchor.x = jig->hover_pos.x;
        pos_anchor.y = jig->hover_pos.y + bob_height;
        pos_anchor.z = jig->hover_pos.z;
        const bool did_update_anchor = eng_cmpnt_update_position(jig->anchor_id, pos_anchor);
        assert(did_update_anchor);
    }

    inline void
    game_jig_update_sprite(
        game_jig*             jig,
        const cmpnt_position& pos_jig,
        const cmpnt_position& pos_connor,
        const cmpnt_velocity& jig_fly_velocity,
        const f32             dt_s) {

        // when jig isn't facing connor, he keeps whatever direction he has
        if (jig->is_facing) {

            // connor being to his right is a positive difference
            // he only turns around once connor passes him
            const f32  jig_to_connor_x = pos_connor.x - pos_jig.x;
            const bool connor_is_right = (jig_to_connor_x >  GAME_JIG_TURN_DEADZONE);
            const bool connor_is_left  = (jig_to_connor_x < -GAME_JIG_TURN_DEADZONE);

            if      (connor_is_right) jig->direction = game_character_direction_e_right;
            else if (connor_is_left)  jig->direction = game_character_direction_e_left;
        }

        // jig flaps faster the faster he goes, 0 is idle and 1 is following connor
        f32 jig_fly_target = 0.0f;
        const f32 jig_fly_speed = sqrtf(
            (jig_fly_velocity.x * jig_fly_velocity.x) +
            (jig_fly_velocity.y * jig_fly_velocity.y) +
            (jig_fly_velocity.z * jig_fly_velocity.z)
        );
        jig_fly_target = jig_fly_speed / GAME_JIG_FLY_FULL_SPEED;
        if (jig_fly_target > 1.0f) jig_fly_target = 1.0f;

        // ease towards the target, so he winds up and settles down smoothly
        // this is frame rate independent
        const f32 jig_fly_ease = 1.0f - expf(-GAME_JIG_FLY_EASE_RATE * dt_s);
        jig->fly_blend += (jig_fly_target - jig->fly_blend) * jig_fly_ease;

        // blend the frame rate rather than the frame time, so the pace changes evenly
        const f32 jig_fly_rate_idle   = 1.0f / GAME_JIG_FLY_TIME_IDLE;
        const f32 jig_fly_rate_moving = 1.0f / GAME_JIG_FLY_TIME_MOVING;
        const f32 jig_fly_rate        = jig_fly_rate_idle + ((jig_fly_rate_moving - jig_fly_rate_idle) * jig->fly_blend);

        // jig is always flying, so his cycle never stops
        // progress is counted in frames, so a change of pace never skips or repeats one
        u32 jig_frame = jig->sprite.val % GAME_JIG_FLY_FRAME_COUNT;
        jig->fly_progress += dt_s * jig_fly_rate;
        while (jig->fly_progress >= 1.0f) {
            jig->fly_progress -= 1.0f;
            jig_frame = (jig_frame + 1) % GAME_JIG_FLY_FRAME_COUNT;
        }

        // when he turns around he stays on the same frame, so his wings don't skip
        const u32 jig_direction_first_sprite = (jig->direction == game_character_direction_e_left)
            ? game_jig_sprite_e_left_0
            : game_jig_sprite_e_right_0;
        jig->sprite = jig_direction_first_sprite + jig_frame;
    }

    inline void
    game_jig_update_trail(
        game_jig*             jig,
        const cmpnt_velocity& vel_jig) {

        // spawn more of jig's trail the faster he moves
        // the spawn rate is what ramps, so the trail thickens evenly as he speeds up
        cmpnt_particle_emitter jig_trail;
        particle_emitter_info  jig_trail_info;
        const bool has_jig_trail = (
            eng_cmpnt_lookup_particle_emitter (jig->id,       jig_trail)      &&
            eng_particle_emitter_get_info     (jig_trail.hnd, jig_trail_info)
        );
        if (has_jig_trail) {

            const f32 jig_speed = sqrtf(
                (vel_jig.x * vel_jig.x) +
                (vel_jig.y * vel_jig.y) +
                (vel_jig.z * vel_jig.z)
            );
            f32 jig_speed_normal = jig_speed / GAME_JIG_TRAIL_FULL_SPEED;
            if (jig_speed_normal > 1.0f) jig_speed_normal = 1.0f;

            const f32 spawn_rate_idle = 1.0f / GAME_JIG_TRAIL_SPAWN_DELAY_IDLE_MS;
            const f32 spawn_rate_full = 1.0f / GAME_JIG_TRAIL_SPAWN_DELAY_MS;
            const f32 spawn_rate      = spawn_rate_idle + ((spawn_rate_full - spawn_rate_idle) * jig_speed_normal);

            jig_trail_info.spawn_delay_ms = 1.0f / spawn_rate;
            eng_particle_emitter_update(jig_trail.hnd, jig_trail_info);
        }
    }

    inline const cchar*
    game_jig_get_sprite_name(
        const game_jig* jig) {

        switch (jig->sprite.val) {
            case (game_jig_sprite_e_left_0):  return("JIG-FLY-LEFT-0");
            case (game_jig_sprite_e_left_1):  return("JIG-FLY-LEFT-1");
            case (game_jig_sprite_e_left_2):  return("JIG-FLY-LEFT-2");
            case (game_jig_sprite_e_left_3):  return("JIG-FLY-LEFT-3");
            case (game_jig_sprite_e_right_0): return("JIG-FLY-RIGHT-0");
            case (game_jig_sprite_e_right_1): return("JIG-FLY-RIGHT-1");
            case (game_jig_sprite_e_right_2): return("JIG-FLY-RIGHT-2");
            case (game_jig_sprite_e_right_3): return("JIG-FLY-RIGHT-3");
            default:                          return("JIG-FLY-RIGHT-0");
        }
    }
};
