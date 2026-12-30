#pragma once

#include "ifb-config.hpp"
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

    // how high above the ground jig hovers when he navigates somewhere
    // it's the same height he flies at when he follows connor
    static constexpr f32 GAME_JIG_NAVIGATE_HEIGHT = 0.2f;

    // the fastest jig goes along each axis, a maneuver can raise it while it runs
    static constexpr f32 GAME_JIG_TERM_VELOCITY = 1.0f;

    // jig has arrived once he's this close to where he's navigating to
    // it has to be more than the bob height, he's still bobbing when he gets there
    static constexpr f32 GAME_JIG_NAVIGATE_ARRIVE_DISTANCE = 0.05f;

    // jig's quad is this wide and this tall
    static constexpr f32 GAME_JIG_SIZE = 0.2f;

    // jig's zoomies start and end off screen, the edges of the screen are at 1
    // he's bigger on screen the closer he is to the camera, so this goes out a step at a time until none of him is showing
    static constexpr f32 GAME_JIG_ZOOMIES_EDGE_MIN  = 1.1f;
    static constexpr f32 GAME_JIG_ZOOMIES_EDGE_MAX  = 4.0f;
    static constexpr f32 GAME_JIG_ZOOMIES_EDGE_STEP = 0.1f;

    // a little extra around his quad, so he's all the way out even while he bobs
    static constexpr f32 GAME_JIG_OFF_SCREEN_PADDING = 0.03f;

    // each one leaves up to this far from the opposite side, in radians, so he always crosses the screen
    static constexpr f32 GAME_JIG_ZOOMIES_SPREAD     = 0.785398163f;

    // the camera moves with connor, so jig may still be on screen at the end of the path
    // he keeps going until he isn't, up to this many times the distance
    static constexpr f32 GAME_JIG_ZOOMIES_DISTANCE_MAX = 3.0f;

    // how far ahead of jig his anchor is when he's flying at a steady speed, in seconds
    // it comes from his spring, mass, and drag, and lets him start off screen already at full speed
    static constexpr f32 GAME_JIG_ANCHOR_LEAD_S = 0.355f;

    // jig speeds up into his somersaults and slows down out of them over this much of the loop, in radians
    // at the very ends he's going this much of his full speed, so he doesn't get stuck
    static constexpr f32 GAME_JIG_SOMERSAULT_EASE_ANGLE = 1.57079633f;
    static constexpr f32 GAME_JIG_SOMERSAULT_SPEED_MIN  = 0.2f;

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

    inline void         game_jig_set_term_velocity        (game_jig* jig, const f32 term_velocity);
    inline void         game_jig_begin_maneuver           (game_jig* jig, const game_jig_maneuver_type_e type);
    inline void         game_jig_end_maneuver             (game_jig* jig);
    inline bool         game_jig_get_navigate_destination (const cmpnt_map_coords& map_coords, cmpnt_position& pos_destination);
    inline void         game_jig_update_maneuver_navigate (game_jig* jig, const cmpnt_position& pos_jig, const f32 dt_s);
    inline void         game_jig_update_maneuver_zoomies  (game_jig* jig, const cmpnt_position& pos_jig, const f32 dt_s);
    inline void         game_jig_update_maneuver_somersault (game_jig* jig, const f32 dt_s);
    inline void         game_jig_set_rotation             (game_jig* jig, const f32 rotation);
    inline cmpnt_position game_jig_get_home               (const game_jig* jig);
    inline void         game_jig_set_maneuver_speed       (game_jig* jig, const u32 speed);
    inline f32          game_jig_get_maneuver_speed_units (const game_jig* jig);
    inline bool         game_jig_fly_to                   (game_jig* jig, const cmpnt_position& pos_jig, const cmpnt_position& pos_destination, const f32 dt_s);
    inline void         game_jig_turn_towards             (game_jig* jig, const f32 direction_x);
    inline void         game_jig_zoomies_set_path         (game_jig* jig, const cmpnt_position& pos_start, const cmpnt_position& pos_end);
    inline bool         game_jig_zoomies_get_point        (const game_jig* jig, const f32 angle, cmpnt_position& pos);
    inline bool         game_jig_is_off_screen            (const cmpnt_position& pos_jig);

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
        quad_jig.quad.width  =  GAME_JIG_SIZE;
        quad_jig.quad.height =  GAME_JIG_SIZE;
        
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
        eng_cmpnt_update_spring        (jig->id, jig_spring);
        
        jig->navigate_request.is_requested   = false;
        jig->zoomies_request.is_requested    = false;
        jig->somersault_request.is_requested = false;

        // this also sets his terminal velocity
        jig->maneuver.type = game_jig_maneuver_e_none;
        game_jig_end_maneuver(jig);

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

        // whatever maneuver he was executing, he isn't anymore
        jig->navigate_request.is_requested   = false;
        jig->zoomies_request.is_requested    = false;
        jig->somersault_request.is_requested = false;
        game_jig_end_maneuver(jig);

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

        // the gui asked him to execute a maneuver
        if (jig->navigate_request.is_requested) {
            jig->navigate_request.is_requested = false;
            game_jig_execute_maneuver_navigate(jig, jig->navigate_request.map_coords, jig->navigate_request.speed);
        }
        if (jig->zoomies_request.is_requested) {
            jig->zoomies_request.is_requested = false;
            game_jig_execute_maneuver_zoomies(jig, jig->zoomies_request.count, jig->zoomies_request.speed);
        }
        if (jig->somersault_request.is_requested) {
            jig->somersault_request.is_requested = false;
            game_jig_execute_maneuver_somersault(jig, jig->somersault_request.count, jig->somersault_request.speed, jig->somersault_request.radius);
        }

        // the maneuver moves where jig hovers, so it goes before the anchor
        switch (jig->maneuver.type.val) {
            case (game_jig_maneuver_e_navigate_to): game_jig_update_maneuver_navigate(jig, pos_jig, dt_s); break;
            case (game_jig_maneuver_e_zoomies):     game_jig_update_maneuver_zoomies (jig, pos_jig, dt_s); break;
            case (game_jig_maneuver_e_somersault):  game_jig_update_maneuver_somersault(jig, dt_s);        break;
            default: break;
        }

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

        // the end of a maneuver doesn't undo this
        jig->maneuver.was_following = false;
    }

    IFB_GAME void
    game_jig_set_facing(
        game_jig*  jig,
        const bool facing) {

        assert(jig);
        jig->is_facing = facing;

        // the end of a maneuver doesn't undo this
        jig->maneuver.was_facing = false;
    }

    // jig flies in a straight line to the map coordinates and hovers over them
    // the speed is in tiles per second
    // he stops following and facing connor, and doesn't start again when he arrives,
    // the caller turns those back on with game_jig_set_following and game_jig_set_facing
    // executing it again on the way changes where he's going
    IFB_GAME void
    game_jig_execute_maneuver_navigate(
        game_jig*               jig,
        const cmpnt_map_coords& map_coords,
        const u32               speed) {

        assert(jig);
        assert(speed > 0); // he'd never get there

        cmpnt_position pos_jig;
        cmpnt_position pos_destination;
        bool can_navigate = (speed > 0);
        can_navigate &= eng_cmpnt_lookup_position         (jig->id,    pos_jig);
        can_navigate &= game_jig_get_navigate_destination (map_coords, pos_destination);
        assert(can_navigate);
        if (!can_navigate) return;

        game_jig_begin_maneuver(jig, game_jig_maneuver_e_navigate_to);
        jig->maneuver.data.navigate.map_coords = map_coords;

        // he looks where he's going, unless it's straight up or down the map
        game_jig_turn_towards       (jig, pos_destination.x - pos_jig.x);
        game_jig_set_maneuver_speed (jig, speed);

        // he may have been upside down
        game_jig_set_rotation(jig, 0.0f);
    }

    // jig takes off in a random direction until he's off screen, crosses the screen count times,
    // each time between two random points off screen, then flies back to where he was hovering
    // the speed is in tiles per second
    // he stops following and facing connor until he's done, then goes back to whichever he was doing before
    // executing it again starts the count over, and he still settles back where he first started
    IFB_GAME void
    game_jig_execute_maneuver_zoomies(
        game_jig* jig,
        const u32 count,
        const u32 speed) {

        assert(jig);
        assert(speed > 0); // he'd never leave
        if (speed == 0) return;

        cmpnt_position pos_jig;
        const bool did_lookup = eng_cmpnt_lookup_position(jig->id, pos_jig);
        assert(did_lookup);

        const cmpnt_position pos_home = game_jig_get_home(jig);
        auto& zoomies    = jig->maneuver.data.zoomies;
        zoomies.pos_home = pos_home;
        zoomies.count    = count;

        game_jig_begin_maneuver     (jig, game_jig_maneuver_e_zoomies);
        game_jig_set_maneuver_speed (jig, speed);
        game_jig_set_rotation       (jig, 0.0f); // he may have been upside down

        cmpnt_position pos_end;
        const f32 angle = eng_random_f32_range(0.0f, 6.28318531f);
        if (!game_jig_zoomies_get_point(jig, angle, pos_end)) {
            jig->hover_pos = zoomies.pos_home;
            game_jig_end_maneuver(jig);
            return;
        }
        game_jig_zoomies_set_path(jig, pos_jig, pos_end);
        jig->hover_pos = pos_jig;
    }

    // jig flies backwards around a loop count times, turning with it, and ends where he started
    // he starts at the bottom of the loop, so he goes up from where he is and never into the floor
    // the speed is in tiles per second, and the radius of the loop is in tiles
    // he stops following and facing connor until he's done, then goes back to whichever he was doing before
    // executing it again part way starts the count over from where he is in the loop, and keeps the loop's radius
    IFB_GAME void
    game_jig_execute_maneuver_somersault(
        game_jig* jig,
        const u32 count,
        const u32 speed,
        const f32 radius) {

        assert(jig);
        assert(count > 0 && speed > 0 && radius > 0.0f);
        if (count == 0 || speed == 0 || !(radius > 0.0f)) return;

        const cmpnt_position pos_home = game_jig_get_home(jig);
        auto& somersault = jig->maneuver.data.somersault;

        if (jig->maneuver.type.val == game_jig_maneuver_e_somersault) {
            somersault.angle = fmodf(somersault.angle, 6.28318531f);
        }
        else {

            cmpnt_position pos_jig;
            const bool did_lookup = eng_cmpnt_lookup_position(jig->id, pos_jig);
            assert(did_lookup);

            somersault.pos_start = pos_jig;
            somersault.pos_home  = pos_home;
            somersault.radius    = radius * config::map_tile_unit_size;
            somersault.angle     = 0.0f;
            somersault.spin      = (jig->direction == game_character_direction_e_left) ? -1.0f : 1.0f;
        }
        somersault.count = count;

        game_jig_begin_maneuver     (jig, game_jig_maneuver_e_somersault);
        game_jig_set_maneuver_speed (jig, speed);
    }

    IFB_GAME bool
    game_jig_is_executing_maneuver(
        game_jig* jig) {

        assert(jig);
        return(jig->maneuver.type.val != game_jig_maneuver_e_none);
    }

    inline void
    game_jig_set_term_velocity(
        game_jig* jig,
        const f32 term_velocity) {

        cmpnt_term_velocity tv;
        tv.x = term_velocity;
        tv.y = term_velocity;
        tv.z = term_velocity;
        const bool did_update = eng_cmpnt_update_term_velocity(jig->id, tv);
        assert(did_update);
    }

    // his usual terminal velocity would hold him back at higher speeds, so this raises it
    inline void
    game_jig_set_maneuver_speed(
        game_jig* jig,
        const u32 speed) {

        jig->maneuver.speed   = speed;
        const f32 speed_units = game_jig_get_maneuver_speed_units(jig);
        game_jig_set_term_velocity(jig, (speed_units > GAME_JIG_TERM_VELOCITY) ? speed_units : GAME_JIG_TERM_VELOCITY);
    }

    // the maneuver's speed in world units per second, instead of tiles
    inline f32
    game_jig_get_maneuver_speed_units(
        const game_jig* jig) {

        return((f32)jig->maneuver.speed * config::map_tile_unit_size);
    }

    // jig keeps the direction he has if it's too close to straight up or down
    inline void
    game_jig_turn_towards(
        game_jig* jig,
        const f32 direction_x) {

        if      (direction_x >  GAME_JIG_TURN_DEADZONE) jig->direction = game_character_direction_e_right;
        else if (direction_x < -GAME_JIG_TURN_DEADZONE) jig->direction = game_character_direction_e_left;
    }

    // jig stops following and facing connor, and remembers whether he was
    // a maneuver that interrupts another one remembers what he was doing before the first
    // navigate is the exception, he stays where he was sent until the caller turns those back on
    inline void
    game_jig_begin_maneuver(
        game_jig*                      jig,
        const game_jig_maneuver_type_e type) {

        const bool is_interrupting = game_jig_is_executing_maneuver(jig);
        const bool was_following   = jig->is_following || (is_interrupting && jig->maneuver.was_following);
        const bool was_facing      = jig->is_facing    || (is_interrupting && jig->maneuver.was_facing);
        const bool will_restore    = (type != game_jig_maneuver_e_navigate_to);

        jig->maneuver.type          = type;
        jig->maneuver.accum         = 0;
        jig->maneuver.was_following = (will_restore && was_following);
        jig->maneuver.was_facing    = (will_restore && was_facing);
        jig->is_following           = false;
        jig->is_facing              = false;
    }

    // goes back to following and facing connor if he was before the maneuver
    // if they were turned on while it was executing, they stay on
    inline void
    game_jig_end_maneuver(
        game_jig* jig) {

        if (game_jig_is_executing_maneuver(jig)) {
            jig->is_following |= jig->maneuver.was_following;
            jig->is_facing    |= jig->maneuver.was_facing;
        }

        jig->maneuver.type          = game_jig_maneuver_e_none;
        jig->maneuver.accum         = 0;
        jig->maneuver.speed         = 0;
        jig->maneuver.was_following = false;
        jig->maneuver.was_facing    = false;
        game_jig_set_term_velocity (jig, GAME_JIG_TERM_VELOCITY);
        game_jig_set_rotation      (jig, 0.0f);
    }

    inline void
    game_jig_set_rotation(
        game_jig* jig,
        const f32 rotation) {

        const bool did_update = eng_cmpnt_update_quad_rotation(jig->id, rotation);
        assert(did_update);
    }

    // where jig goes back to after his maneuver
    // a new maneuver that interrupts one goes back to the same place
    inline cmpnt_position
    game_jig_get_home(
        const game_jig* jig) {

        switch (jig->maneuver.type.val) {
            case (game_jig_maneuver_e_zoomies):    return(jig->maneuver.data.zoomies.pos_home);
            case (game_jig_maneuver_e_somersault): return(jig->maneuver.data.somersault.pos_home);
            default:                               return(jig->hover_pos);
        }
    }

    // jig is put on the loop directly, his spring would lag behind and cut the corner
    inline void
    game_jig_update_maneuver_somersault(
        game_jig* jig,
        const f32 dt_s) {

        auto& somersault = jig->maneuver.data.somersault;

        // ease in from the start and out to the end
        const f32 angle_total = (f32)somersault.count * 6.28318531f;
        const f32 angle_left  = angle_total - somersault.angle;
        const f32 angle_ease  = (somersault.angle < angle_left) ? somersault.angle : angle_left;
        f32       ease        = 1.0f;
        if (angle_ease < GAME_JIG_SOMERSAULT_EASE_ANGLE) {
            ease = sqrtf((angle_ease > 0.0f) ? (angle_ease / GAME_JIG_SOMERSAULT_EASE_ANGLE) : 0.0f);
            if (ease < GAME_JIG_SOMERSAULT_SPEED_MIN) ease = GAME_JIG_SOMERSAULT_SPEED_MIN;
        }

        const f32 speed_units = game_jig_get_maneuver_speed_units(jig) * ease;
        somersault.angle     += (speed_units / somersault.radius) * dt_s;
        jig->maneuver.accum   = (u32)(somersault.angle / 6.28318531f);

        cmpnt_position pos = somersault.pos_start;
        cmpnt_velocity vel = {0};
        const bool is_done = (somersault.angle >= angle_total);
        if (!is_done) {

            // forwards at the bottom, then up, and backwards over the top
            const f32 cos_angle = cosf(somersault.angle);
            const f32 sin_angle = sinf(somersault.angle);
            pos.x += somersault.radius * sin_angle * somersault.spin;
            pos.y += somersault.radius * (1.0f - cos_angle);
            vel.x  = speed_units * cos_angle * somersault.spin;
            vel.y  = speed_units * sin_angle;
        }

        // his anchor stays with him, so the spring doesn't pull him off of the loop
        jig->hover_pos = pos;
        bool did_move = true;
        did_move &= eng_cmpnt_update_position (jig->id, pos);
        did_move &= eng_cmpnt_update_velocity (jig->id, vel);
        assert(did_move);

        if (is_done) {
            jig->hover_pos = somersault.pos_home;
            game_jig_end_maneuver(jig);
            return;
        }

        // the top of his head always points at the center of the loop
        game_jig_set_rotation(jig, fmodf(somersault.angle, 6.28318531f) * somersault.spin);
    }

    // where jig hovers when he's over the map coordinates
    inline bool
    game_jig_get_navigate_destination(
        const cmpnt_map_coords& map_coords,
        cmpnt_position&         pos_destination) {

        if (!eng_map_get_pos_from_coords(map_coords, pos_destination)) return(false);
        pos_destination.y += GAME_JIG_NAVIGATE_HEIGHT;
        return(true);
    }

    inline void
    game_jig_update_maneuver_navigate(
        game_jig*             jig,
        const cmpnt_position& pos_jig,
        const f32             dt_s) {

        cmpnt_position pos_destination;
        const bool did_get_destination = game_jig_get_navigate_destination(
            jig->maneuver.data.navigate.map_coords,
            pos_destination
        );

        // the map is gone, so there's nowhere to go
        if (!did_get_destination) {
            game_jig_end_maneuver(jig);
            return;
        }

        if (game_jig_fly_to(jig, pos_jig, pos_destination, dt_s)) game_jig_end_maneuver(jig);
    }

    // moves where jig hovers towards the destination at the maneuver's speed
    // the spring carries him along behind it, so he eases in and out
    // true once jig himself is there
    inline bool
    game_jig_fly_to(
        game_jig*             jig,
        const cmpnt_position& pos_jig,
        const cmpnt_position& pos_destination,
        const f32             dt_s) {

        const f32 hover_dx       = pos_destination.x - jig->hover_pos.x;
        const f32 hover_dy       = pos_destination.y - jig->hover_pos.y;
        const f32 hover_dz       = pos_destination.z - jig->hover_pos.z;
        const f32 hover_distance = sqrtf((hover_dx * hover_dx) + (hover_dy * hover_dy) + (hover_dz * hover_dz));
        const f32 hover_step     = game_jig_get_maneuver_speed_units(jig) * dt_s;

        if (hover_distance > hover_step) {
            const f32 hover_scale = hover_step / hover_distance;
            jig->hover_pos.x += hover_dx * hover_scale;
            jig->hover_pos.y += hover_dy * hover_scale;
            jig->hover_pos.z += hover_dz * hover_scale;
            return(false);
        }
        jig->hover_pos = pos_destination;

        // he isn't there until he catches up
        const f32 jig_dx       = pos_destination.x - pos_jig.x;
        const f32 jig_dy       = pos_destination.y - pos_jig.y;
        const f32 jig_dz       = pos_destination.z - pos_jig.z;
        const f32 jig_distance = sqrtf((jig_dx * jig_dx) + (jig_dy * jig_dy) + (jig_dz * jig_dz));
        return(jig_distance <= GAME_JIG_NAVIGATE_ARRIVE_DISTANCE);
    }

    inline void
    game_jig_update_maneuver_zoomies(
        game_jig*             jig,
        const cmpnt_position& pos_jig,
        const f32             dt_s) {

        auto& zoomies = jig->maneuver.data.zoomies;

        // he's done crossing the screen, all that's left is the way back
        if (jig->maneuver.accum > zoomies.count) {
            if (game_jig_fly_to(jig, pos_jig, zoomies.pos_home, dt_s)) game_jig_end_maneuver(jig);
            return;
        }

        // the anchor doesn't stop at the end of the path, so he's still at full speed when he leaves the screen
        const f32 step = game_jig_get_maneuver_speed_units(jig) * dt_s;
        jig->hover_pos.x += zoomies.direction.x * step;
        jig->hover_pos.y += zoomies.direction.y * step;
        jig->hover_pos.z += zoomies.direction.z * step;

        const f32 travelled = (
            ((pos_jig.x - zoomies.pos_start.x) * zoomies.direction.x) +
            ((pos_jig.y - zoomies.pos_start.y) * zoomies.direction.y) +
            ((pos_jig.z - zoomies.pos_start.z) * zoomies.direction.z)
        );
        if (travelled < zoomies.distance) return;
        const bool is_too_far = (travelled > zoomies.distance * GAME_JIG_ZOOMIES_DISTANCE_MAX);
        if (!is_too_far && !game_jig_is_off_screen(pos_jig)) return;

        // he can't be seen, so he comes back in from somewhere else
        ++jig->maneuver.accum;
        const bool is_going_home = (jig->maneuver.accum > zoomies.count);
        const f32  angle_start   = eng_random_f32_range(0.0f, 6.28318531f);
        const f32  angle_end     = angle_start + 3.14159265f + eng_random_f32_range(-GAME_JIG_ZOOMIES_SPREAD, GAME_JIG_ZOOMIES_SPREAD);

        cmpnt_position pos_start;
        cmpnt_position pos_end = zoomies.pos_home;
        bool did_get_path = game_jig_zoomies_get_point(jig, angle_start, pos_start);
        if (!is_going_home) did_get_path &= game_jig_zoomies_get_point(jig, angle_end, pos_end);

        // the camera isn't looking at anywhere he can fly, he just goes home
        if (!did_get_path) {
            jig->maneuver.accum = zoomies.count + 1;
            return;
        }
        game_jig_zoomies_set_path(jig, pos_start, pos_end);

        // put him at the start, already moving, with his anchor as far ahead as it would be by now
        const f32 speed_units = game_jig_get_maneuver_speed_units(jig);
        f32       lead        = speed_units * GAME_JIG_ANCHOR_LEAD_S;
        if (lead > zoomies.distance) lead = zoomies.distance;

        cmpnt_velocity vel_start;
        vel_start.x = zoomies.direction.x * speed_units;
        vel_start.y = zoomies.direction.y * speed_units;
        vel_start.z = zoomies.direction.z * speed_units;

        jig->hover_pos.x = pos_start.x + (zoomies.direction.x * lead);
        jig->hover_pos.y = pos_start.y + (zoomies.direction.y * lead);
        jig->hover_pos.z = pos_start.z + (zoomies.direction.z * lead);

        // he's drawn where he landed, not sliding there from where he was
        bool did_move = true;
        did_move &= eng_cmpnt_update_position (jig->id, pos_start);
        did_move &= eng_cmpnt_update_velocity (jig->id, vel_start);
        did_move &= eng_cmpnt_snap_position   (jig->id);
        assert(did_move);
    }

    inline void
    game_jig_zoomies_set_path(
        game_jig*             jig,
        const cmpnt_position& pos_start,
        const cmpnt_position& pos_end) {

        auto& zoomies = jig->maneuver.data.zoomies;

        const f32 dx       = pos_end.x - pos_start.x;
        const f32 dy       = pos_end.y - pos_start.y;
        const f32 dz       = pos_end.z - pos_start.z;
        const f32 distance = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        assert(distance > 0.0f); // one end is always off screen

        zoomies.pos_start   = pos_start;
        zoomies.distance    = distance;
        zoomies.direction.x = dx / distance;
        zoomies.direction.y = dy / distance;
        zoomies.direction.z = dz / distance;

        game_jig_turn_towards(jig, dx);
    }

    // a point just off screen, at an angle around the center of the screen
    // false if the camera is turned so far that there isn't one
    inline bool
    game_jig_zoomies_get_point(
        const game_jig* jig,
        const f32       angle,
        cmpnt_position& pos) {

        // the direction from the center, scaled so it's on the edge of the screen
        const f32 cos_angle = cosf(angle);
        const f32 sin_angle = sinf(angle);
        const f32 abs_cos   = fabsf(cos_angle);
        const f32 abs_sin   = fabsf(sin_angle);
        const f32 scale     = 1.0f / ((abs_cos > abs_sin) ? abs_cos : abs_sin);
        const f32 edge_x    = cos_angle * scale;
        const f32 edge_y    = sin_angle * scale;

        mat4 view_proj;
        eng_camera_get_view_proj(view_proj);

        // the point is as far back as jig's home, straight up from it
        // if that's too low he'd be under the floor, so it's level with his home and closer to the camera
        // a straight line between any two of these stays above the floor
        // if his home is up at the camera's height, nothing level with it is off the bottom of the screen,
        // so it's never higher than he usually flies
        const cmpnt_position& pos_home   = jig->maneuver.data.zoomies.pos_home;
        const f32             level_y     = (pos_home.y < GAME_JIG_NAVIGATE_HEIGHT) ? pos_home.y : GAME_JIG_NAVIGATE_HEIGHT;
        const plane           plane_back  = { { 0.0f, 0.0f, 1.0f }, pos_home.z };
        const plane           plane_level = { { 0.0f, 1.0f, 0.0f }, level_y };

        for (
            f32 edge = GAME_JIG_ZOOMIES_EDGE_MIN;
                edge < GAME_JIG_ZOOMIES_EDGE_MAX;
                edge += GAME_JIG_ZOOMIES_EDGE_STEP) {

            const vec2 ndc = { edge_x * edge, edge_y * edge };

            vec3 hit;
            bool did_hit = xform_ndc_to_plane(view_proj, ndc, plane_back, hit);
            if (!did_hit || hit.y < level_y) {
                did_hit = xform_ndc_to_plane(view_proj, ndc, plane_level, hit);
            }
            if (!did_hit) return(false);

            pos = hit;
            if (game_jig_is_off_screen(pos)) return(true);
        }
        return(false);
    }

    // true if none of jig's quad is on the screen
    inline bool
    game_jig_is_off_screen(
        const cmpnt_position& pos_jig) {

        mat4 view_proj;
        eng_camera_get_view_proj(view_proj);

        // he's off screen if all of his corners are past the same edge
        bool is_past_left   = true;
        bool is_past_right  = true;
        bool is_past_bottom = true;
        bool is_past_top    = true;

        static constexpr f32 half_size = (GAME_JIG_SIZE * 0.5f) + GAME_JIG_OFF_SCREEN_PADDING;
        for (u32 corner = 0; corner < 4; ++corner) {

            vec3 pos_corner = pos_jig;
            pos_corner.x += (corner & 1) ? half_size : -half_size;
            pos_corner.y += (corner & 2) ? half_size : -half_size;

            // he's at the camera or behind it
            vec3 ndc;
            if (!xform_clip_to_ndc(xform_point_to_clip(view_proj, pos_corner), ndc)) return(true);

            is_past_left   &= (ndc.x < -1.0f);
            is_past_right  &= (ndc.x >  1.0f);
            is_past_bottom &= (ndc.y < -1.0f);
            is_past_top    &= (ndc.y >  1.0f);
        }
        return(is_past_left || is_past_right || is_past_bottom || is_past_top);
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

        // a maneuver decides where he hovers until it's over, even if following is turned back on
        const bool is_following = (jig->is_following && !game_jig_is_executing_maneuver(jig));
        
        if (is_following) {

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

        if (is_following) {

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
