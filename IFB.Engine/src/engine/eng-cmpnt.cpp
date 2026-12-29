#pragma once

#include "eng-component.hpp"
#include "entity-lookup.cpp"
#include "entity-manager.cpp"
#include "entity.cpp"
#include "entity-component.cpp"
#include "ifb.hpp"
#include "physics-entity.cpp"
#include "quad.cpp"
#include "eng-renderer.hpp"
#include <cassert>
#include "eng-entity.hpp"
#include "eng-map.hpp"

namespace ifb {

    //--------------------------------------------------------------------
    // LOOKUP METHODS 
    //--------------------------------------------------------------------

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_position(
        const entity_id id,
        cmpnt_position&    pos) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_position);        
           
        if (result) {
            cmpnt_lookup_position(e.index_sparse, pos);
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_snap_position(
        const entity_id id) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result &= entity_lookup_by_id  (e, id);
        result &= entity_has_component (e, cmpnt_type_e_position);

        if (result) {
            cmpnt_position_snap(e.index_sparse);
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_velocity(
        const entity_id id,
        cmpnt_velocity&    vel) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_velocity);        
           
        if (result) {
            cmpnt_lookup_velocity(e.index_sparse, vel);
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_acceleration(
        const entity_id  id,
        cmpnt_acceleration& acc) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_acceleration);        
           
        if (result) {
            cmpnt_lookup_acceleration(e.index_sparse, acc);
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_term_velocity(
        const entity_id   id,
        cmpnt_term_velocity& tv) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_term_velocity);        
           
        if (result) {
            cmpnt_lookup_term_velocity(e.index_sparse, tv);
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_inv_mass(
        const entity_id id,
        f32&            im) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_term_velocity);        
           
        if (result) {
            cmpnt_inv_mass im_;
            cmpnt_lookup_inv_mass(e.index_sparse, im_);
            im = im_.normal_val;
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_mass(
        const entity_id id,
        f32&            mass) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_inv_mass);        
           
        if (result) {
            cmpnt_inv_mass im;
            cmpnt_lookup_inv_mass(e.index_sparse, im);
            mass = 1.0f / im.normal_val;
        }

        return(result);
    }
    
    IFB_ENGINE_API bool
    eng_cmpnt_lookup_drag(
        const entity_id id,
        f32&            d) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_drag);        
           
        if (result) {
            cmpnt_drag d_;
            cmpnt_lookup_drag(e.index_sparse, d_);
            d = d_.normal_val;
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_quad(
        const entity_id id,
        cmpnt_quad&     q) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_quad);        
           
        if (result) {
            cmpnt_drag d_;
            cmpnt_lookup_quad(e.index_sparse, q);
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_color(
        const entity_id id,
        color_rgba_u32& color) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_color);        
           
        if (result) {
            cmpnt_lookup_color(e.index_sparse, color);
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_spring(
        const entity_id id,
        cmpnt_spring&   spr) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_spring);        
           
        if (result) {
            cmpnt_lookup_spring(e.index_sparse, spr);
        }

        return(result);

    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_map_coords(
        const entity_id   id,
        cmpnt_map_coords& coords) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result  &= entity_lookup_by_id  (e, id);
        result  &= entity_has_component (e, cmpnt_type_e_map_coords);        
           
        if (result) {
            map_entity_lookup_coords(e, coords);
        }

        return(result);

    }
    
    //--------------------------------------------------------------------
    // LOOKUP METHODS 
    //--------------------------------------------------------------------
    
    IFB_ENGINE_API bool
    eng_cmpnt_update_position(
        const entity_id    id,
        const cmpnt_position& pos) {
    
        assert(id != ENTITY_ID_INVALID); 
   
        entity e;
        bool does_exist    = entity_lookup_by_id  (e, id);
        bool has_component = entity_has_component (e, cmpnt_type_e_position); 
        bool can_update    = (does_exist && has_component); 

        if (can_update) {
            cmpnt_update_position(e.index_sparse, pos);   
        }

        return(can_update);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_velocity(
        const entity_id    id,
        const cmpnt_velocity& vel) {

        assert(id != ENTITY_ID_INVALID); 
   
        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = entity_has_component (e, cmpnt_type_e_position); 
        const bool can_update    = (does_exist && has_component); 

        if (can_update) {
            cmpnt_update_velocity(e.index_sparse,vel);   
        }

        return(can_update);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_acceleration(
        const entity_id        id,
        const cmpnt_acceleration& acc) {
        
        assert(id != ENTITY_ID_INVALID); 
   
        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = entity_has_component (e, cmpnt_type_e_acceleration); 
        const bool can_update    = (does_exist && has_component); 

        if (can_update) {
            cmpnt_update_acceleration(e.index_sparse, acc);
        }

        return(can_update);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_term_velocity(
        const entity_id         id,
        const cmpnt_term_velocity& tv) {

        assert(id != ENTITY_ID_INVALID); 
   
        entity e;
        bool does_exist    = entity_lookup_by_id  (e, id);
        bool has_component = entity_has_component (e, cmpnt_type_e_term_velocity); 
        bool can_update    = (does_exist && has_component); 

        if (can_update) {
            cmpnt_update_term_velocity(e.index_sparse, tv);
        }

        return(can_update);
    }
    
    IFB_ENGINE_API bool
    eng_cmpnt_update_inv_mass(
        const entity_id id,
        const f32       inv_mass) {

        assert(id != ENTITY_ID_INVALID); 
   
        entity e;
        bool does_exist    = entity_lookup_by_id  (e, id);
        bool has_component = entity_has_component (e, cmpnt_type_e_inv_mass); 
        bool can_update    = (does_exist && has_component); 

        if (can_update) {

            struct cmpnt_inv_mass im = {inv_mass};
            cmpnt_update_inv_mass(e.index_sparse, im);
        }

        return(can_update);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_mass(
        const entity_id id,
        const f32       mass) {

        assert(id != ENTITY_ID_INVALID); 
   
        entity e;
        bool does_exist    = entity_lookup_by_id  (e, id);
        bool has_component = entity_has_component (e, cmpnt_type_e_inv_mass); 
        bool can_update    = (does_exist && has_component); 

        if (can_update) {

            struct cmpnt_inv_mass im = {1 / mass};
            cmpnt_update_inv_mass(e.index_sparse, im);
        }

        return(can_update);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_drag(
        const entity_id id,
        const f32       drag) {

        assert(id != ENTITY_ID_INVALID); 
   
        entity e;
        bool does_exist    = entity_lookup_by_id  (e, id);
        bool has_component = entity_has_component (e, cmpnt_type_e_drag); 
        bool can_update    = (does_exist && has_component); 

        if (can_update) {

            struct cmpnt_drag d = { drag };
            cmpnt_update_drag(e.index_sparse, d);
        }

        return(can_update);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_quad(
        const entity_id       id,
        const atype_sprite& quad_atype) {
    
        assert(id != ENTITY_ID_INVALID); 
   
        entity e;
        bool does_exist    = entity_lookup_by_id  (e, id);
        bool has_component = entity_has_component (e, cmpnt_type_e_quad); 
        bool can_update    = (does_exist && has_component); 

        if (can_update) {

            cmpnt_quad q;
            q.height   = quad_atype.quad.height;
            q.width    = quad_atype.quad.width;
            q.rotation = quad_atype.quad.rotation;

            cmpnt_update_quad     (e.index_sparse, q);
            cmpnt_update_color    (e.index_sparse, quad_atype.color);
            cmpnt_update_position (e.index_sparse, quad_atype.position);
        }

        return(can_update);
    }

    // only turns the quad, eng_cmpnt_update_quad sets the size, color, and position too
    IFB_ENGINE_API bool
    eng_cmpnt_update_quad_rotation(
        const entity_id id,
        const f32       rotation) {

        assert(id != ENTITY_ID_INVALID);

        entity e;
        const bool can_update = (
            entity_lookup_by_id  (e, id) &&
            entity_has_component (e, cmpnt_type_e_quad)
        );

        if (can_update) {
            cmpnt_quad q;
            cmpnt_lookup_quad(e.index_sparse, q);
            q.rotation = rotation;
            cmpnt_update_quad(e.index_sparse, q);
        }

        return(can_update);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_color(
        const entity_id       id,
        const color_rgba_u32& color) {

        assert(id != ENTITY_ID_INVALID); 
   
        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = entity_has_component (e, cmpnt_type_e_quad); 
        const bool can_update    = (does_exist && has_component); 

        if (can_update) {
            cmpnt_update_color(e.index_sparse, color);
        }

        return(can_update);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_bounds(
        const entity_id id,
        cmpnt_bounds&   bounds) {

        assert(id != ENTITY_ID_INVALID);

        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = does_exist && entity_has_component(e, cmpnt_type_e_bounds);

        if (has_component) {
            cmpnt_lookup_bounds(e.index_sparse, bounds);
        }

        return(has_component);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_bounds(
        const entity_id     id,
        const cmpnt_bounds& bounds) {

        assert(id != ENTITY_ID_INVALID);

        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = does_exist && entity_has_component(e, cmpnt_type_e_bounds);

        if (has_component) {
            cmpnt_update_bounds(e.index_sparse, bounds);
        }

        return(has_component);
    }

    //--------------------------------------------------------------------
    // COLLIDER
    //--------------------------------------------------------------------

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_collider(
        const entity_id id,
        cmpnt_collider& collider) {

        assert(id != ENTITY_ID_INVALID);

        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = does_exist && entity_has_component(e, cmpnt_type_e_collider);

        if (has_component) {
            cmpnt_lookup_collider(e.index_sparse, collider);
        }

        return(has_component);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_collider(
        const entity_id       id,
        const cmpnt_collider& collider) {

        assert(id != ENTITY_ID_INVALID);

        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = does_exist && entity_has_component(e, cmpnt_type_e_collider);

        if (has_component) {
            cmpnt_update_collider(e.index_sparse, collider);
        }

        return(has_component);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_spring(
        const entity_id     id,
        const cmpnt_spring& spr) {

        assert(id != ENTITY_ID_INVALID); 

        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = entity_has_component (e, cmpnt_type_e_spring); 
        const bool can_update    = (does_exist && has_component); 

        if (can_update) {
            cmpnt_update_spring(e.index_sparse, spr);
        }

        return(can_update);
    }
    
    IFB_ENGINE_API bool
    eng_cmpnt_update_map_coords(
        const entity_id         id,
        const cmpnt_map_coords& coords) {

        assert(id != ENTITY_ID_INVALID); 

        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = entity_has_component (e, cmpnt_type_e_map_coords); 
        const bool can_update    = (does_exist && has_component); 

        if (can_update) {
            map_entity_update_coords(e, coords);
        }

        return(can_update);
    }

    //--------------------------------------------------------------------
    // PARTICLE EMITTER
    //--------------------------------------------------------------------

    IFB_ENGINE_API bool
    eng_cmpnt_lookup_particle_emitter(
        const entity_id         id,
        cmpnt_particle_emitter& emitter) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result &= entity_lookup_by_id  (e, id);
        result &= entity_has_component (e, cmpnt_type_e_particle_emitter);

        if (result) {
            cmpnt_lookup_particle_emitter(e.index_sparse, emitter);
        }

        return(result);
    }

    // the emitter follows the position of the entity, and renders when the entity does
    // the entity doesn't own the emitter, destroying one doesn't destroy the other
    IFB_ENGINE_API bool
    eng_cmpnt_update_particle_emitter(
        const entity_id               id,
        const cmpnt_particle_emitter& emitter) {

        assert(id != ENTITY_ID_INVALID);

        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = entity_has_component (e, cmpnt_type_e_particle_emitter);
        const bool can_update    = (does_exist && has_component);

        if (can_update) {
            cmpnt_update_particle_emitter(e.index_sparse, emitter);
        }

        return(can_update);
    }
    
    //--------------------------------------------------------------------
    // SPRITE 
    //--------------------------------------------------------------------
    
    IFB_ENGINE_API bool
    eng_cmpnt_lookup_sprite(
        const entity_id id,
        cmpnt_sprite&   sprite) {

        assert(id != ENTITY_ID_INVALID);

        bool result = true;

        entity e;
        result &= entity_lookup_by_id  (e, id);
        result &= entity_has_component (e, cmpnt_type_e_sprite);

        if (result) {
            cmpnt_lookup_sprite(e.index_sparse, sprite);
        }

        return(result);
    }

    IFB_ENGINE_API bool
    eng_cmpnt_update_sprite(
        const entity_id     id,
        const cmpnt_sprite& sprite) {

        assert(id != ENTITY_ID_INVALID);

        entity e;
        const bool does_exist    = entity_lookup_by_id  (e, id);
        const bool has_component = entity_has_component (e, cmpnt_type_e_sprite);
        const bool can_update    = (does_exist && has_component);

        if (can_update) {
            cmpnt_update_sprite(e.index_sparse, sprite);
        }

        return(can_update);

    }
};
