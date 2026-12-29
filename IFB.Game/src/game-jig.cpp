#pragma once

#include "ifb-game.hpp"
#include "ifb-engine.hpp"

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

    // jig's states are laid out as 4 frames facing left, then 4 frames facing right
    static constexpr u32 GAME_JIG_FLY_FRAME_COUNT = 4;
    
    static constexpr u32 GAME_JIG_TRAIL_COLOR_PRIMARY   = 0x83A598FF;
    static constexpr u32 GAME_JIG_TRAIL_COLOR_SECONDARY = 0x45858800;

    IFB_GAME void
    game_jig_init(
        game_jig* jig) {

        jig->id         = eng_entity_create("JIG");
        jig->anchor_id  = eng_entity_create("JIG-ANCHOR");
        jig->offset_x   = -GAME_JIG_OFFSET_X;
        jig->bob_time_s = 0.0f;
        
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
        jig->state         = game_jig_state_e_right_0;
        jig->direction     = game_character_direction_e_right;
    }
};
