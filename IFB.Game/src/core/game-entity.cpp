#pragma once

#include "ifb-game.hpp"
#include "ifb-engine.hpp"
#include "ifb.hpp"

namespace ifb {

    // the collision rect for connor and the npcs, their sprites don't fill their quads
    // it was measured from connor's sprite, which is 62 x 62,
    // the drawn pixels span x 11..49 and y 2..61 in both directions,
    // so the rect is 39 x 60 pixels, centered across, and 1 pixel below the middle
    // the quads are square, so the width sets the scale
    IFB_GAME cmpnt_bounds
    game_entity_character_bounds(
        const f32 quad_width) {

        const f32 px = quad_width / 62.0f;

        cmpnt_bounds bounds;
        bounds.width  = 39.0f * px;
        bounds.height = 60.0f * px;
        bounds.depth  = bounds.width;
        bounds.x      =  0.0f;
        bounds.y      = -1.0f * px;
        return(bounds);
    }

    IFB_GAME entity_id
    game_entity_spawn_static_sprite(
        const cchar*  entity_name_cstr,
        const cchar*  atlas_name_cstr, 
        const cchar*  sprite_name_cstr,
        const hnd_map h_map,
        const u32     chunk_index,
        const u32     chunk_x,
        const u32     chunk_y) {

        assert(entity_name_cstr);
        assert(atlas_name_cstr);
        assert(sprite_name_cstr);
        assert(h_map != INVALID_HANDLE); 

        // chunk coordinates are relative to the chunk origin
        map_chunk_dims chunk_dims;
        const bool did_get_chunk = eng_map_chunk_get_dimensions(
            h_map,
            chunk_index,
            chunk_dims
        );
        if (!did_get_chunk) return(ENTITY_ID_INVALID);

        const bool is_in_chunk = (chunk_x < chunk_dims.count_cols && chunk_y < chunk_dims.count_rows);
        if (!is_in_chunk) return(ENTITY_ID_INVALID);

        // place the sprite in the center of the tile
        atype_sprite sprite = {0};
        sprite.map_coords.h_map = h_map;
        sprite.map_coords.col_x = (f32)(chunk_dims.origin_col + chunk_x) + 0.5f;
        sprite.map_coords.lvl_y = 0.0f;
        sprite.map_coords.row_z = (f32)(chunk_dims.origin_row + chunk_y) + 0.5f;

        const bool did_get_pos = eng_map_get_pos_from_coords(sprite.map_coords, sprite.position);
        if (!did_get_pos) return(ENTITY_ID_INVALID);

        sprite.color.hex   = 0xFFFFFFFF;
        sprite.quad.width  = 0.2f;
        sprite.quad.height = 0.2f;

        // quads are centered on their position, lift by half the height so it sits on the floor
        sprite.position.y += sprite.quad.height * 0.5f;

        const entity_id id = eng_entity_create(entity_name_cstr);
        if (id == ENTITY_ID_INVALID) return(ENTITY_ID_INVALID);

        bool did_spawn = true;
        did_spawn &= eng_entity_add_components (id, ARCHETYPE_SPRITE);
        did_spawn &= eng_atype_update_sprite   (id, sprite);
        did_spawn &= eng_entity_set_sprite     (id, atlas_name_cstr, sprite_name_cstr);

        if (!did_spawn) {
            eng_entity_destroy_by_id(id);
            return(ENTITY_ID_INVALID);
        }

        return(id);
    }
    
    IFB_GAME entity_id
    game_entity_spawn_static_core_sprite(
        const cchar*  entity_name_cstr,
        const cchar*  sprite_name_cstr,
        const hnd_map h_map,
        const u32     chunk_index,
        const u32     chunk_x,
        const u32     chunk_y) {

        const entity_id id = game_entity_spawn_static_sprite(
            entity_name_cstr,
            "CORE-SPRITES", 
            sprite_name_cstr,
            h_map,
            chunk_index,
            chunk_x,
            chunk_y
        );

        return(id);
    }
    
    IFB_GAME entity_id
    game_entity_spawn_core_npc_sprite(
        const cchar*  entity_name_cstr,
        const cchar*  sprite_name_cstr,
        const hnd_map h_map,
        const u32     chunk_index,
        const u32     chunk_x,
        const u32     chunk_y) {

        assert(entity_name_cstr);
        assert(sprite_name_cstr);
        assert(h_map != INVALID_HANDLE); 

        // chunk coordinates are relative to the chunk origin
        map_chunk_dims chunk_dims;
        const bool did_get_chunk = eng_map_chunk_get_dimensions(
            h_map,
            chunk_index,
            chunk_dims
        );
        if (!did_get_chunk) return(ENTITY_ID_INVALID);

        const bool is_in_chunk = (chunk_x < chunk_dims.count_cols && chunk_y < chunk_dims.count_rows);
        if (!is_in_chunk) return(ENTITY_ID_INVALID);

        // place the sprite in the center of the tile
        atype_physics_sprite physics_sprite = {0};
        physics_sprite.map_coords.h_map    = h_map;
        physics_sprite.map_coords.col_x    = (f32)(chunk_dims.origin_col + chunk_x) + 0.5f;
        physics_sprite.map_coords.lvl_y    = 0.0f;
        physics_sprite.map_coords.row_z    = (f32)(chunk_dims.origin_row + chunk_y) + 0.5f;
        physics_sprite.inv_mass.normal_val = 0.50f;
        physics_sprite.drag.normal_val     = 0.01f;

        // the same top speed as connor, without it they can't move
        physics_sprite.term_velocity.x = 1.00f;
        physics_sprite.term_velocity.y = 1.00f;
        physics_sprite.term_velocity.z = 1.00f;

        const bool did_get_pos = eng_map_get_pos_from_coords(physics_sprite.map_coords, physics_sprite.position);
        if (!did_get_pos) return(ENTITY_ID_INVALID);

        physics_sprite.color.hex   = 0xFFFFFFFF;
        physics_sprite.quad.width  = 0.2f;
        physics_sprite.quad.height = 0.2f;

        // quads are centered on their position, lift by half the height so it sits on the floor
        physics_sprite.position.y += physics_sprite.quad.height * 0.5f;

        const entity_id id = eng_entity_create(entity_name_cstr);
        if (id == ENTITY_ID_INVALID) return(ENTITY_ID_INVALID);

        bool did_spawn = true;
        did_spawn &= eng_entity_add_components       (id, ARCHETYPE_PHYSICS_SPRITE);
        did_spawn &= eng_atype_update_physics_sprite (id, physics_sprite);
        did_spawn &= eng_entity_set_sprite           (id, "CORE-SPRITES", sprite_name_cstr);
        did_spawn &= eng_entity_add_components       (id, cmpnt_type_e_bounds);
        did_spawn &= eng_cmpnt_update_bounds         (id, game_entity_character_bounds(physics_sprite.quad.width));

        if (!did_spawn) {
            eng_entity_destroy_by_id(id);
            return(ENTITY_ID_INVALID);
        }

        return(id);
    }
    
    IFB_GAME bool
    game_entity_spawn_block(
        game_block_entity&           block,
        const game_block_entity_def& def,
        const cchar*                 atlas_name_cstr,
        const hnd_map                h_map) {
        
        const f32 tile = config::map_tile_unit_size;

        block.id_face  = eng_entity_create(def.cstr_name_face);
        block.id_solid = eng_entity_create(def.cstr_name_solid);
        if (block.id_face == ENTITY_ID_INVALID || block.id_solid == ENTITY_ID_INVALID) return(false);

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
        did_spawn &= eng_entity_add_components (block.id_face, ARCHETYPE_SPRITE | cmpnt_type_e_collider);
        did_spawn &= eng_atype_update_sprite   (block.id_face, face);
        did_spawn &= eng_entity_set_sprite     (block.id_face, atlas_name_cstr, def.cstr_sprite);
        did_spawn &= eng_cmpnt_update_collider (block.id_face, face_collider);

        // the position goes after the map coordinates, which put it on the floor
        did_spawn &= eng_entity_add_components(block.id_solid,
            cmpnt_type_e_position   |
            cmpnt_type_e_map_coords |
            cmpnt_type_e_bounds     |
            cmpnt_type_e_immovable
        );
        did_spawn &= eng_cmpnt_update_map_coords (block.id_solid, solid_coords);
        did_spawn &= eng_cmpnt_update_position   (block.id_solid, solid_pos);
        did_spawn &= eng_cmpnt_update_bounds     (block.id_solid, bounds);
        return(did_spawn);
    } 
};
