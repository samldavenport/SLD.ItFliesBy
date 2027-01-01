#ifndef IFB_ENGINE_HPP
#define IFB_ENGINE_HPP

#include "ifb.hpp"
#include "sld.hpp"
#include "ifb-platform.hpp"
#include "ifb-input.hpp"
#include <imgui.h>

using namespace sld;

#ifdef IFB_ENGINE_STATIC
#   define IFB_ENGINE_API
#elif defined(IFB_ENGINE_DLL_EXPORT)
#   define IFB_ENGINE_API __declspec(dllexport)
#else
#   define IFB_ENGINE_API __declspec(dllimport)
#endif

#define ifb_eng_arena_push_struct(a, type, count) (type*)eng_arena_push(a, sizeof(type) * count)

namespace ifb {
    
    //--------------------------------------------------------------------
    // STRUCTURED TYPES
    //--------------------------------------------------------------------
    
    struct eng_system_info;
    struct eng_context;
    struct eng_mem;
    struct eng_mem_map;
    struct eng_game_context;

    //--------------------------------------------------------------------
    // FUNCTION POINTERS 
    //--------------------------------------------------------------------

  typedef bool (*fptr_eng_game)   (eng_game_context* game_ctx); 
  typedef void (*fptr_eng_render) (void); 

    //--------------------------------------------------------------------
    // CONTEXT
    //--------------------------------------------------------------------

    IFB_ENGINE_API eng_context*
    eng_context_create(
        const eng_mem_map* mem_map,
        fptr_eng_game      game_callback,
        fptr_eng_render    render_callback
    );

    IFB_ENGINE_API void          eng_context_startup   (void);

    // files, memory, and sprites only, for command line tools. there's no window, renderer, audio, or runtime database
    // only the stack, files, arenas, arenas_large, and sprites are needed in the memory map
    IFB_ENGINE_API eng_context*  eng_context_startup_headless (const eng_mem_map* mem_map);

    IFB_ENGINE_API bool          eng_context_run       (void);
    IFB_ENGINE_API void          eng_context_shutdown  (void);
    IFB_ENGINE_API void          eng_context_destroy   (eng_context* ctx);
    IFB_ENGINE_API ImGuiContext*  eng_context_get_imgui  (void);
    IFB_ENGINE_API ImPlotContext* eng_context_get_implot (void);

    //--------------------------------------------------------------------
    // SYSTEM
    //--------------------------------------------------------------------

    // the length of one simulation step, the game callback runs once per step
    IFB_ENGINE_API f32 eng_system_get_delta_time_s (void);

    //--------------------------------------------------------------------
    // PHYSICS
    //--------------------------------------------------------------------

    struct eng_physics_stats;

    // what the last physics step did, and how long each part of it took, for tools
    IFB_ENGINE_API void eng_physics_get_stats (eng_physics_stats& stats);

    //--------------------------------------------------------------------
    // MEMORY
    //--------------------------------------------------------------------

    struct eng_mem_stats;

    // a snapshot of the engine's memory, for tools
    IFB_ENGINE_API void eng_memory_get_stats (eng_mem_stats& stats);

    //--------------------------------------------------------------------
    // WINDOW
    //--------------------------------------------------------------------

    IFB_ENGINE_API void eng_window_open      (void);
    IFB_ENGINE_API void eng_window_did_close (void);
    IFB_ENGINE_API void eng_window_set_pos   (const u32 pos_x, const u32 window_pos_y);
    IFB_ENGINE_API void eng_window_set_size  (const u32 width, const u32 height);
    
    //--------------------------------------------------------------------
    // GUI
    //--------------------------------------------------------------------

    IFB_ENGINE_API void eng_gui_open  (void);
    IFB_ENGINE_API void eng_gui_close (void);

    //--------------------------------------------------------------------
    // INPUT
    //--------------------------------------------------------------------

    IFB_ENGINE_API void eng_input_set_key_down           (const input_keycode key_ptr);
    IFB_ENGINE_API void eng_input_set_key_up             (const input_keycode key_ptr);
    IFB_ENGINE_API void eng_input_release_all_keys       (void);
    IFB_ENGINE_API bool eng_input_is_key_down            (const input_keycode keycode);
    IFB_ENGINE_API void eng_input_mouse_click_left_down  (void);
    IFB_ENGINE_API void eng_input_mouse_click_left_up    (void);
    IFB_ENGINE_API void eng_input_mouse_click_right_down (void);
    IFB_ENGINE_API void eng_input_mouse_click_right_up   (void);
    IFB_ENGINE_API void eng_input_mouse_move             (const s32 x, const s32 y); // window pixels
    IFB_ENGINE_API void eng_input_mouse_release_all      (void);
    // false while the gui has the mouse, over one of its windows or dragging from one
    IFB_ENGINE_API bool eng_input_mouse_is_left_down     (void);
    IFB_ENGINE_API bool eng_input_mouse_is_right_down    (void);
    // in screen layer units, the same as eng_draw_*_screen, false while the gui has the mouse
    IFB_ENGINE_API bool eng_input_mouse_get_screen_pos   (vec2& pos);

    //--------------------------------------------------------------------
    // FILES
    //--------------------------------------------------------------------
    
    IFB_ENGINE_API hnd_file     eng_file_ro_create_new    (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_ro_open_existing (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_ro_open_always   (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_ro_overwrite     (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_wo_create_new    (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_wo_open_existing (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_wo_open_always   (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_wo_overwrite     (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_rw_create_new    (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_rw_open_existing (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_rw_open_always   (const cchar* path);
    IFB_ENGINE_API hnd_file     eng_file_rw_overwrite     (const cchar* path);
    IFB_ENGINE_API void         eng_file_close            (const hnd_file hnd);
    IFB_ENGINE_API u32          eng_file_get_size         (const hnd_file hnd);
    IFB_ENGINE_API void         eng_file_set_cursor       (const hnd_file hnd, const u32 cursor);
    IFB_ENGINE_API const cchar* eng_file_read             (const hnd_file hnd);
    IFB_ENGINE_API u32          eng_file_read_to_buffer   (const hnd_file hnd, const u32 buffer_size, byte* buffer_ptr);
    IFB_ENGINE_API memory       eng_file_read_to_arena    (const hnd_file hnd, const hnd_arena arena);
    IFB_ENGINE_API u32          eng_file_write           (const hnd_file hnd, const u32 buffer_size, const byte* buffer_ptr);

    //--------------------------------------------------------------------
    // FILE DIALOG 
    //--------------------------------------------------------------------

    IFB_ENGINE_API const cchar* eng_file_dialog_open      (const cchar* filter_type, const cchar* filter_desc);
    IFB_ENGINE_API const cchar* eng_file_dialog_save      (const cchar* filter_type, const cchar* filter_desc);

    //--------------------------------------------------------------------
    // ASSETS
    //--------------------------------------------------------------------

    IFB_ENGINE_API bool         eng_asset_dictionary_new             (void);
    IFB_ENGINE_API bool         eng_asset_dictionary_load            (const cchar* path);
    IFB_ENGINE_API bool         eng_asset_dictionary_save            (const cchar* path);
    IFB_ENGINE_API hnd_asset    eng_asset_dictionary_add_file        (const u32 type, const cchar* name, const cchar* path);
    IFB_ENGINE_API bool         eng_asset_dictionary_remove_file     (const cchar* name);
    IFB_ENGINE_API u32          eng_asset_dictionary_get_file_count  (const u32 type);
    IFB_ENGINE_API bool         eng_asset_dictionary_get_file_info   (const u32 type, const u32 index, asset_dictionary_file_info& info);
    IFB_ENGINE_API bool         eng_asset_dictionary_load_preview    (const u32 id, asset_preview& preview);
    IFB_ENGINE_API bool         eng_asset_recipes_build              (const cchar* path_dictionary); // the error is from eng_asset_database_get_error
    IFB_ENGINE_API bool         eng_asset_database_build             (const cchar* path_dictionary, const cchar* path_database);
    IFB_ENGINE_API bool         eng_asset_database_load              (const cchar* path);
    IFB_ENGINE_API void         eng_asset_database_close             (void);
    IFB_ENGINE_API bool         eng_asset_database_copy_to_runtime   (void);
    IFB_ENGINE_API bool         eng_asset_database_is_runtime        (void);
    IFB_ENGINE_API const cchar* eng_asset_database_get_error         (void);
    IFB_ENGINE_API u32          eng_asset_database_get_count         (void);
    IFB_ENGINE_API bool         eng_asset_database_get_info          (const u32 index, asset_database_info& info);
    IFB_ENGINE_API bool         eng_asset_database_load_preview      (const u32 index, asset_preview& preview);
    IFB_ENGINE_API u32          eng_asset_runtime_get_count          (void);
    IFB_ENGINE_API bool         eng_asset_runtime_get_path           (cchar* path, const u32 path_size);
    IFB_ENGINE_API bool         eng_asset_runtime_get_info           (const u32 index, asset_database_info& info);
    IFB_ENGINE_API bool         eng_asset_runtime_load_image_preview (const cchar* name, asset_preview& preview);

    //--------------------------------------------------------------------
    // SPRITES
    //--------------------------------------------------------------------

    IFB_ENGINE_API void             eng_sprite_atlas_builder_clear        (void);
    IFB_ENGINE_API bool             eng_sprite_atlas_builder_add          (const cchar* name);
    IFB_ENGINE_API bool             eng_sprite_atlas_builder_remove       (const cchar* name);
    IFB_ENGINE_API bool             eng_sprite_atlas_builder_contains     (const cchar* name);
    IFB_ENGINE_API u32              eng_sprite_atlas_builder_get_count    (void);
    IFB_ENGINE_API bool             eng_sprite_atlas_builder_get_info     (const u32 index, sprite_atlas_builder_info& info);
    IFB_ENGINE_API bool             eng_sprite_atlas_builder_pack         (asset_preview& preview);
    IFB_ENGINE_API bool             eng_sprite_atlas_builder_save         (const cchar* path);
    IFB_ENGINE_API bool             eng_sprite_atlas_builder_open         (const cchar* path, u32& missing_count);
    IFB_ENGINE_API bool             eng_sprite_atlas_inspector_open       (const cchar* path, asset_preview& preview);
    IFB_ENGINE_API void             eng_sprite_atlas_inspector_close      (void);
    IFB_ENGINE_API bool             eng_sprite_atlas_inspector_get_info   (sprite_atlas_info& info);
    IFB_ENGINE_API bool             eng_sprite_atlas_inspector_get_sprite (const u32 index, sprite_atlas_sprite_info& info);
    IFB_ENGINE_API hnd_sprite_atlas eng_sprite_atlas_load                 (const cchar* atlas_name_cstr);
    IFB_ENGINE_API bool             eng_sprite_atlas_unload               (const hnd_sprite_atlas h_atlas);
    IFB_ENGINE_API bool             eng_sprite_atlas_get_info             (const hnd_sprite_atlas h_atlas, sprite_atlas_info& info);
    IFB_ENGINE_API u32              eng_sprite_atlas_lookup_sprite_index  (const hnd_sprite_atlas h_atlas, const cchar* sprite_name_cstr);
    IFB_ENGINE_API bool             eng_sprite_atlas_get_sprite_info      (const hnd_sprite_atlas h_atlas, const u32 i_sprite, sprite_info& info);
    IFB_ENGINE_API image*           eng_sprite_atlas_get_sprite_image     (const hnd_sprite_atlas h_atlas, const u32 i_sprite, const hnd_arena h_arena);
    IFB_ENGINE_API bool             eng_sprite_atlas_set_active           (const hnd_sprite_atlas h_atlas);
    IFB_ENGINE_API hnd_sprite_atlas eng_sprite_atlas_get_active           (void);
    IFB_ENGINE_API u32              eng_sprite_atlas_get_texture          (const hnd_sprite_atlas h_atlas);

    //--------------------------------------------------------------------
    // CAMERA
    //--------------------------------------------------------------------

    IFB_ENGINE_API const vec3& eng_camera_get_origin (void);
    IFB_ENGINE_API const vec3& eng_camera_get_target (void);
    IFB_ENGINE_API void        eng_camera_set_origin (const vec3& origin);
    IFB_ENGINE_API void        eng_camera_set_target (const vec3& target);
    IFB_ENGINE_API void        eng_camera_get_xform  (mat4& xform);
    IFB_ENGINE_API void        eng_camera_get_view_proj (mat4& xform);
    IFB_ENGINE_API f32         eng_camera_get_fov    (void);
    IFB_ENGINE_API void        eng_camera_set_fov    (const f32 fov_y);

    // the free camera is for tools, it's drawn instead of the game's camera while it's on
    // the game keeps moving its own camera underneath, so turning it off goes straight back to the game view
    // turning it on, or resetting it, starts it from the game's camera and fov
    IFB_ENGINE_API void        eng_camera_free_set_enabled (const bool is_enabled);
    IFB_ENGINE_API bool        eng_camera_free_is_enabled  (void);
    IFB_ENGINE_API void        eng_camera_free_reset       (void);
    IFB_ENGINE_API const vec3& eng_camera_free_get_origin  (void);
    IFB_ENGINE_API const vec3& eng_camera_free_get_target  (void);
    IFB_ENGINE_API void        eng_camera_free_set_origin  (const vec3& origin);
    IFB_ENGINE_API void        eng_camera_free_set_target  (const vec3& target);
    IFB_ENGINE_API void        eng_camera_free_get_xform   (mat4& xform);
    IFB_ENGINE_API f32         eng_camera_free_get_fov     (void);
    IFB_ENGINE_API void        eng_camera_free_set_fov     (const f32 fov_y);

    //--------------------------------------------------------------------
    // RENDERER
    //--------------------------------------------------------------------

    struct eng_renderer_stats;

    IFB_ENGINE_API bool        eng_renderer_is_grid_visible  (void);
    IFB_ENGINE_API void        eng_renderer_set_grid_visible (const bool is_visible);

    // a snapshot of the renderer's buffers, textures and views, for tools
    IFB_ENGINE_API void        eng_renderer_get_stats        (eng_renderer_stats& stats);
    IFB_ENGINE_API void        eng_renderer_reset_stats_peaks (void);

    //--------------------------------------------------------------------
    // ENTITIES
    //--------------------------------------------------------------------

    IFB_ENGINE_API entity_id    eng_entity_create                (const cchar*    tag);
    IFB_ENGINE_API bool         eng_entity_destroy_by_id         (const entity_id id);
    IFB_ENGINE_API bool         eng_entity_destroy_by_tag        (const cchar*    tag);
    IFB_ENGINE_API u32          eng_entity_get_count             (void);
    IFB_ENGINE_API const cchar* eng_entity_get_tag               (const entity_id id);
    IFB_ENGINE_API bool         eng_entity_add_components        (const entity_id id, const cmpnt_type_u32    type);
    IFB_ENGINE_API bool         eng_entity_remove_components     (const entity_id id, const cmpnt_type_u32    type);
    IFB_ENGINE_API bool         eng_entity_lookup_by_dense_index (const u32 dense_index, entity& e);
    IFB_ENGINE_API bool         eng_entity_lookup_by_id          (const entity_id, entity& e);
    IFB_ENGINE_API bool         eng_entity_query                 (entity_list* list, const entity_query query);
    IFB_ENGINE_API bool         eng_entity_quad_lookup           (quad_entity& q, const entity_id id);
    IFB_ENGINE_API bool         eng_entity_render                (const entity_id id);
    IFB_ENGINE_API bool         eng_entity_add_force             (const entity_id id, const vec3& force);
    IFB_ENGINE_API hnd_scene    eng_entity_get_scene             (const entity_id id);
    IFB_ENGINE_API bool         eng_entity_set_sprite            (const entity_id id, const cchar* atlas_name_cstr, const cchar* sprite_name_cstr);
    IFB_ENGINE_API bool         eng_entity_is_moving             (const entity_id id);

    //--------------------------------------------------------------------
    // SCENES
    //--------------------------------------------------------------------

    // entities, particle emitters and parallax created while a scene is bound belong to it
    // the default scene is the bottom of the stack, and can't be popped or destroyed
    // pushing a scene binds it, popping binds the new top
    // the top scene updates and renders, the ones under it only if the scenes above them allow it
    // push, pop, transition, destroy and reset bind right away,
    // but what runs and what gets released only changes at the start of the next frame
    IFB_ENGINE_API hnd_scene    eng_scene_create                 (const cchar* name);
    IFB_ENGINE_API bool         eng_scene_destroy                (const hnd_scene h_scene);
    IFB_ENGINE_API bool         eng_scene_reset                  (const hnd_scene h_scene);
    IFB_ENGINE_API bool         eng_scene_bind                   (const hnd_scene h_scene);
    IFB_ENGINE_API hnd_scene    eng_scene_get_bound              (void);
    IFB_ENGINE_API hnd_scene    eng_scene_get_default            (void);
    IFB_ENGINE_API const cchar* eng_scene_get_name               (const hnd_scene h_scene);
    IFB_ENGINE_API u32          eng_scene_get_entity_count       (const hnd_scene h_scene);
    IFB_ENGINE_API void*        eng_scene_alloc                  (const hnd_scene h_scene, const u32 size);
    IFB_ENGINE_API bool         eng_scene_push                   (const hnd_scene h_scene, const scene_flags_u32 flags);
    IFB_ENGINE_API bool         eng_scene_pop                    (void);
    IFB_ENGINE_API bool         eng_scene_transition             (const hnd_scene h_scene, const scene_flags_u32 flags);
    IFB_ENGINE_API bool         eng_scene_set_parallax           (const hnd_scene h_scene, const cchar* front, const cchar* mid, const cchar* back);
    IFB_ENGINE_API bool         eng_scene_clear_parallax         (const hnd_scene h_scene);
    IFB_ENGINE_API hnd_scene    eng_scene_get_top                (void);
    IFB_ENGINE_API u32          eng_scene_get_stack_count        (void);
    IFB_ENGINE_API bool         eng_scene_is_updating            (const hnd_scene h_scene);
    IFB_ENGINE_API bool         eng_scene_is_rendering           (const hnd_scene h_scene);

    //--------------------------------------------------------------------
    // COMPONENTS 
    //--------------------------------------------------------------------
    
    IFB_ENGINE_API bool         eng_cmpnt_lookup_position         (const entity_id id, cmpnt_position&          pos);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_velocity         (const entity_id id, cmpnt_velocity&          vel);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_acceleration     (const entity_id id, cmpnt_acceleration&      acc);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_term_velocity    (const entity_id id, cmpnt_term_velocity&     tv);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_inv_mass         (const entity_id id, f32&                     inv_mass);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_mass             (const entity_id id, f32&                     mass);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_drag             (const entity_id id, f32&                     drag);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_quad             (const entity_id id, cmpnt_quad&              quad);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_color            (const entity_id id, cmpnt_color&             color);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_spring           (const entity_id id, cmpnt_spring&            spring);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_map_coords       (const entity_id id, cmpnt_map_coords&        coords);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_particle_emitter (const entity_id id, cmpnt_particle_emitter&  emitter);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_sprite           (const entity_id id, cmpnt_sprite&            sprite);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_bounds           (const entity_id id, cmpnt_bounds&            bounds);
    IFB_ENGINE_API bool         eng_cmpnt_lookup_collider         (const entity_id id, cmpnt_collider&          collider);

    IFB_ENGINE_API bool         eng_cmpnt_update_position         (const entity_id id, const cmpnt_position&         pos);

    // after a teleport, so the entity is drawn where it landed instead of sliding there from where it was
    IFB_ENGINE_API bool         eng_cmpnt_snap_position           (const entity_id id);
    IFB_ENGINE_API bool         eng_cmpnt_update_velocity         (const entity_id id, const cmpnt_velocity&         vel);
    IFB_ENGINE_API bool         eng_cmpnt_update_acceleration     (const entity_id id, const cmpnt_acceleration&     acc);
    IFB_ENGINE_API bool         eng_cmpnt_update_term_velocity    (const entity_id id, const cmpnt_term_velocity&    tv);
    IFB_ENGINE_API bool         eng_cmpnt_update_inv_mass         (const entity_id id, const f32                     inv_mass);
    IFB_ENGINE_API bool         eng_cmpnt_update_mass             (const entity_id id, const f32                     mass);
    IFB_ENGINE_API bool         eng_cmpnt_update_drag             (const entity_id id, const f32                     drag);
    IFB_ENGINE_API bool         eng_cmpnt_update_quad             (const entity_id id, const atype_sprite&             quad);
    IFB_ENGINE_API bool         eng_cmpnt_update_quad_rotation    (const entity_id id, const f32                     rotation);
    IFB_ENGINE_API bool         eng_cmpnt_update_color            (const entity_id id, const cmpnt_color&            color);
    IFB_ENGINE_API bool         eng_cmpnt_update_spring           (const entity_id id, const cmpnt_spring&           spring);
    IFB_ENGINE_API bool         eng_cmpnt_update_map_coords       (const entity_id id, const cmpnt_map_coords&       coords);
    IFB_ENGINE_API bool         eng_cmpnt_update_particle_emitter (const entity_id id, const cmpnt_particle_emitter& emitter);
    IFB_ENGINE_API bool         eng_cmpnt_update_sprite           (const entity_id id, const cmpnt_sprite&           sprite);
    IFB_ENGINE_API bool         eng_cmpnt_update_bounds           (const entity_id id, const cmpnt_bounds&           bounds);
    IFB_ENGINE_API bool         eng_cmpnt_update_collider         (const entity_id id, const cmpnt_collider&         collider);
  
    //--------------------------------------------------------------------
    // ARCHETYPES 
    //--------------------------------------------------------------------
    
    IFB_ENGINE_API bool eng_atype_lookup_sprite         (const entity_id id, atype_sprite&               sprite);
    IFB_ENGINE_API bool eng_atype_lookup_particle       (const entity_id id, atype_particle&             particle);
    IFB_ENGINE_API bool eng_atype_lookup_physics_quad   (const entity_id id, atype_physics_sprite&       physics_sprite);
    IFB_ENGINE_API bool eng_atype_update_sprite         (const entity_id id, const atype_sprite&         sprite);
    IFB_ENGINE_API bool eng_atype_update_particle       (const entity_id id, const atype_particle&       particle);
    IFB_ENGINE_API bool eng_atype_update_physics_sprite (const entity_id id, const atype_physics_sprite& physics_sprite);
  
    //--------------------------------------------------------------------
    // TILE MAPS 
    //--------------------------------------------------------------------
   
    IFB_ENGINE_API hnd_map eng_map_create               (const cchar*  name,  const u32 count_rows, const u32 count_cols);
    IFB_ENGINE_API bool    eng_map_is_size_valid        (const u32 count_rows, const u32 count_cols);
    IFB_ENGINE_API hnd_map eng_map_load                 (const cchar*  asset_name);
    IFB_ENGINE_API hnd_map eng_map_load_as              (const cchar*  asset_name, const cchar* map_name);
    IFB_ENGINE_API bool    eng_map_save                 (const hnd_map h_map, const cchar* map_name, const cchar* path);
    IFB_ENGINE_API bool    eng_map_asset_get_name       (const cchar*  asset_name, cchar* name, const u32 name_size);
    IFB_ENGINE_API u32     eng_map_chunk_create         (const hnd_map h_map, const u32 count_rows, const u32 count_cols, const u32 origin_row, const u32 origin_col, const map_color_u32 base_color);
    IFB_ENGINE_API bool    eng_map_get_entity_coords    (const hnd_map h_map, const entity_id id, cmpnt_map_coords& coords);
    IFB_ENGINE_API void    eng_map_destroy              (const hnd_map h_map);
    IFB_ENGINE_API bool    eng_map_render               (const hnd_map h_map);
    IFB_ENGINE_API bool    eng_map_get_pos_from_coords  (const cmpnt_map_coords& coords, cmpnt_position& pos);
    IFB_ENGINE_API bool    eng_map_get_coords_from_pos  (const cmpnt_position&   pos,    cmpnt_map_coords& coords);
    IFB_ENGINE_API bool    eng_map_set_origin           (const hnd_map h_map, const vec3& origin);
    IFB_ENGINE_API bool    eng_map_set_wall_height      (const hnd_map h_map, const f32 height_tiles); // 1 by default, every wall on the map
    IFB_ENGINE_API bool    eng_map_get_wall_height      (const hnd_map h_map, f32& height_tiles);
    IFB_ENGINE_API bool    eng_map_get_dimensions       (const hnd_map h_map, u32& count_rows, u32& count_cols);
    IFB_ENGINE_API bool    eng_map_is_in_bounds         (const cmpnt_map_coords& coords);
    IFB_ENGINE_API bool    eng_map_chunk_get_dimensions (const hnd_map h_map, const u32 chunk_index, map_chunk_dims& dims);
    IFB_ENGINE_API u32     eng_map_get_chunk_count      (const hnd_map h_map);
    IFB_ENGINE_API bool    eng_map_chunk_get_info       (const hnd_map h_map, const u32 chunk_index, map_chunk_info& info);
    IFB_ENGINE_API bool    eng_map_chunk_set_color      (const hnd_map h_map, const u32 chunk_index, const map_color_u32 color);
    IFB_ENGINE_API bool    eng_map_chunk_destroy        (const hnd_map h_map, const u32 chunk_index);
    IFB_ENGINE_API bool    eng_map_get_navigable_bounds (const hnd_map h_map, u32& row_min, u32& col_min, u32& row_max, u32& col_max);
    IFB_ENGINE_API bool    eng_map_set_tile_sprite      (const hnd_map h_map, const u32 row, const u32 col, const cchar* atlas_name_cstr, const cchar* sprite_name_cstr);
    IFB_ENGINE_API bool    eng_map_clear_tile_sprite    (const hnd_map h_map, const u32 row, const u32 col);
    IFB_ENGINE_API bool    eng_map_get_tile_info        (const hnd_map h_map, const u32 row, const u32 col, map_tile_info& info);
    IFB_ENGINE_API bool    eng_map_chunk_set_sprite     (const hnd_map h_map, const u32 chunk_index, const cchar* atlas_name_cstr, const cchar* sprite_name_cstr);
    IFB_ENGINE_API bool    eng_map_wall_set             (const hnd_map h_map, const u32 row, const u32 col, const map_wall_orientation_e orientation, const map_color_u32 color);
    IFB_ENGINE_API bool    eng_map_wall_set_sprite      (const hnd_map h_map, const u32 row, const u32 col, const map_wall_orientation_e orientation, const cchar* atlas_name_cstr, const cchar* sprite_name_cstr);
    IFB_ENGINE_API bool    eng_map_wall_clear           (const hnd_map h_map, const u32 row, const u32 col, const map_wall_orientation_e orientation);
    IFB_ENGINE_API bool    eng_map_wall_is_placed       (const hnd_map h_map, const u32 row, const u32 col, const map_wall_orientation_e orientation);
    IFB_ENGINE_API bool    eng_map_wall_get_info        (const hnd_map h_map, const u32 row, const u32 col, const map_wall_orientation_e orientation, map_wall_info& info);

    // map view, an offscreen render of one map with its own camera, for tools
    IFB_ENGINE_API void    eng_map_view_request         (const hnd_map h_map, const u32 width, const u32 height);
    IFB_ENGINE_API u32     eng_map_view_get_texture     (void);
    IFB_ENGINE_API void    eng_map_view_get_camera      (vec3& origin, vec3& target);
    IFB_ENGINE_API void    eng_map_view_set_camera      (const vec3& origin, const vec3& target);
    IFB_ENGINE_API void    eng_map_view_get_xform       (mat4& xform);
    IFB_ENGINE_API void    eng_map_view_set_grid_visible(const bool is_visible);

    //--------------------------------------------------------------------
    // PARTICLES 
    //--------------------------------------------------------------------
  
    IFB_ENGINE_API hnd_particle_emitter
    eng_particle_emitter_create_parabolic(
        const cchar*                    name,
        const u32                       count,
        const f32                       lifespan_ms,
        const f32                       spawn_delay_ms,
        const f32                       spawn_radius,
        const f32                       width,
        const f32                       height,
        const color_rgba_u32&           color_primary,
        const color_rgba_u32&           color_secondary,
        const particle_parabolic_props& props
    );
    IFB_ENGINE_API hnd_particle_emitter
    eng_particle_emitter_create_radial(
        const cchar*                    name,
        const u32                       count,
        const f32                       lifespan_ms,
        const f32                       spawn_delay_ms,
        const f32                       spawn_radius,
        const f32                       width,
        const f32                       height,
        const color_rgba_u32&           color_primary,
        const color_rgba_u32&           color_secondary,
        const particle_radial_props&    props
    );
    IFB_ENGINE_API bool eng_particle_emitter_destroy (const hnd_particle_emitter h_emitter);
    IFB_ENGINE_API bool eng_particle_emitter_start   (const hnd_particle_emitter h_emitter, const vec3& position);
    IFB_ENGINE_API bool eng_particle_emitter_stop    (const hnd_particle_emitter h_emitter);
    IFB_ENGINE_API bool eng_particle_emitter_render  (const hnd_particle_emitter h_emitter);

    IFB_ENGINE_API u32                  eng_particle_emitter_get_capacity (void);
    IFB_ENGINE_API hnd_particle_emitter eng_particle_emitter_get_hnd      (const u32 index);
    IFB_ENGINE_API bool                 eng_particle_emitter_get_info     (const hnd_particle_emitter h_emitter, particle_emitter_info& info);

    // live editing, an update ignores the name, type, and state in the info
    // nothing changes and false is returned if a value is invalid or the type doesn't match
    IFB_ENGINE_API bool eng_particle_emitter_update              (const hnd_particle_emitter h_emitter, const particle_emitter_info&    info);
    IFB_ENGINE_API bool eng_particle_emitter_get_props_parabolic (const hnd_particle_emitter h_emitter, particle_parabolic_props&       props);
    IFB_ENGINE_API bool eng_particle_emitter_set_props_parabolic (const hnd_particle_emitter h_emitter, const particle_parabolic_props& props);
    IFB_ENGINE_API bool eng_particle_emitter_get_props_radial    (const hnd_particle_emitter h_emitter, particle_radial_props&          props);
    IFB_ENGINE_API bool eng_particle_emitter_set_props_radial    (const hnd_particle_emitter h_emitter, const particle_radial_props&    props);

    // the particle view is an offscreen render of every active emitter
    // a request draws it for one frame, the texture is an opengl texture id
    IFB_ENGINE_API void        eng_particle_view_request           (const u32 width, const u32 height);
    IFB_ENGINE_API u32         eng_particle_view_get_texture       (void);
    IFB_ENGINE_API const vec3& eng_particle_view_get_camera_origin (void);
    IFB_ENGINE_API const vec3& eng_particle_view_get_camera_target (void);
    IFB_ENGINE_API void        eng_particle_view_set_camera_origin (const vec3& origin);
    IFB_ENGINE_API void        eng_particle_view_set_camera_target (const vec3& target);

    //--------------------------------------------------------------------
    // RANDOM
    //--------------------------------------------------------------------

    IFB_ENGINE_API u32 eng_random_u32       (void);
    IFB_ENGINE_API f32 eng_random_f32       (void);
    IFB_ENGINE_API f32 eng_random_f32_range (const f32 min, const f32 max);

    //--------------------------------------------------------------------
    // ARENAS
    //--------------------------------------------------------------------

    IFB_ENGINE_API hnd_arena eng_arena_alloc       (void);
    IFB_ENGINE_API hnd_arena eng_arena_large_alloc (void);
    IFB_ENGINE_API void      eng_arena_free      (const hnd_arena arena);
    IFB_ENGINE_API void      eng_arena_reset     (const hnd_arena arena);
    IFB_ENGINE_API u32       eng_arena_save      (const hnd_arena arena);
    IFB_ENGINE_API u32       eng_arena_size_free (const hnd_arena arena);
    IFB_ENGINE_API u32       eng_arena_size_used (const hnd_arena arena);
    IFB_ENGINE_API void      eng_arena_revert    (const hnd_arena arena, const u32 save);
    IFB_ENGINE_API void*     eng_arena_push      (const hnd_arena arena, const u32 size);

    //--------------------------------------------------------------------
    // TEXT 
    //--------------------------------------------------------------------
  
    IFB_ENGINE_API u32         eng_text_file_size           (const hnd_file h_txt_file);
    IFB_ENGINE_API const text* eng_text_file_load_to_arena  (const hnd_file h_txt_file, const hnd_arena h_arena);
    IFB_ENGINE_API const text* eng_text_file_load_to_memory (const hnd_file h_txt_file, memory& mem);

    //--------------------------------------------------------------------
    // IMAGES
    //--------------------------------------------------------------------

    IFB_ENGINE_API u32          eng_image_size           (const hnd_file img_file_hnd);
    IFB_ENGINE_API const image* eng_image_load_to_arena  (const hnd_file img_file_hnd, const hnd_arena arena_hnd);
    IFB_ENGINE_API const image* eng_image_load_to_memory (const hnd_file img_file_hnd, const memory& mem);

    //--------------------------------------------------------------------
    // STACK
    //--------------------------------------------------------------------

    IFB_ENGINE_API u32     eng_stack_memory_size        (const u32 capacity);
    IFB_ENGINE_API stack*  eng_stack_memory_create      (const u32 capacity, memory& mem);
    IFB_ENGINE_API stack*  eng_stack_memory_create      (memory& mem);
    IFB_ENGINE_API stack*  eng_stack_arena_create       (const u32 capacity, const hnd_arena arena_hnd);
    IFB_ENGINE_API u32     eng_stack_get_capacity       (const stack* s);
    IFB_ENGINE_API u32     eng_stack_get_position       (const stack* s);
    IFB_ENGINE_API u32     eng_stack_get_size_free      (const stack* s);
    IFB_ENGINE_API void*   eng_stack_get_head           (const stack* s);
    IFB_ENGINE_API void*   eng_stack_get_tail           (const stack* s);
    IFB_ENGINE_API u32     eng_stack_save               (stack* s);
    IFB_ENGINE_API void    eng_stack_reset              (stack* s);
    IFB_ENGINE_API void*   eng_stack_push               (stack* s, const u32 size);
    IFB_ENGINE_API void    eng_stack_pull               (stack* s, const u32 size);
    IFB_ENGINE_API void    eng_stack_revert             (stack* s, const u32 save);

    //--------------------------------------------------------------------
    // INDEX CACHE
    //--------------------------------------------------------------------

    IFB_ENGINE_API u32          eng_index_cache_memory_size    (const u32 capacity);
    IFB_ENGINE_API index_cache* eng_index_cache_memory_create  (const u32 capacity, memory& mem);
    IFB_ENGINE_API index_cache* eng_index_cache_arena_create   (const u32 capacity, const hnd_arena arena_hnd);
    IFB_ENGINE_API void         eng_index_cache_reset          (index_cache* cache);
    IFB_ENGINE_API void         eng_index_cache_set_index_free (index_cache* cache, const u32 index);
    IFB_ENGINE_API void         eng_index_cache_set_index_used (index_cache* cache, const u32 index);
    IFB_ENGINE_API u32          eng_index_cache_get_next_free  (index_cache* cache);
    IFB_ENGINE_API u32          eng_index_cache_count_used     (const index_cache* cache);
    IFB_ENGINE_API u32          eng_index_cache_count_free     (const index_cache* cache);
    IFB_ENGINE_API u32          eng_index_cache_capacity       (const index_cache* cache);
    IFB_ENGINE_API bool         eng_index_cache_is_index_free  (const index_cache* cache, const u32 index);

    //--------------------------------------------------------------------
    // ENTITY ID LIST
    //--------------------------------------------------------------------

    IFB_ENGINE_API u32          eng_entity_list_memory_size      (void);
    IFB_ENGINE_API entity_list* eng_entity_list_memory_create    (const memory& mem);
    IFB_ENGINE_API entity_list* eng_entity_list_arena_create     (const hnd_arena arena_hnd);
    IFB_ENGINE_API bool         eng_entity_list_add              (entity_list* el, const entity_id id);
    IFB_ENGINE_API bool         eng_entity_list_remove           (entity_list* el, const entity_id id);
    IFB_ENGINE_API void         eng_entity_list_reset            (entity_list* el);
    IFB_ENGINE_API void         eng_entity_list_validate         (const entity_list* el);
    IFB_ENGINE_API bool         eng_entity_list_is_null_or_empty (const entity_list* el);
    IFB_ENGINE_API u32          eng_entity_list_capacity         (const entity_list* el);
    IFB_ENGINE_API u32          eng_entity_list_count            (const entity_list* el);
    IFB_ENGINE_API bool         eng_entity_list_contains         (const entity_list* el, const entity_id);
    IFB_ENGINE_API entity_id    eng_entity_list_index            (const entity_list* el, const u32 index);
    IFB_ENGINE_API void         eng_entity_list_lookup           (const entity_list* el, const u32 index, entity& e);

    //--------------------------------------------------------------------
    // EVENTS 
    //--------------------------------------------------------------------
   
    IFB_ENGINE_API bool eng_event_listener_subscribe   (const event_type_u32 type, const fptr_event_listener listener); 
    IFB_ENGINE_API bool eng_event_listener_unsubscribe (const event_type_u32 type, const fptr_event_listener listener); 

    //--------------------------------------------------------------------
    // JOBS 
    //--------------------------------------------------------------------
    
    // returns false if the queue is full or the engine is shutting down
    IFB_ENGINE_API bool eng_job_add  (const job& j);

    // waits for every added job to finish, don't call this from a job
    IFB_ENGINE_API void eng_job_wait (void);

    //--------------------------------------------------------------------
    // AUDIO
    //--------------------------------------------------------------------

    // gets this frame's buffer, which starts out silent and goes to the device at the end of the frame
    // call it from the gui or game callback, false means there's no buffer this frame
    IFB_ENGINE_API bool eng_audio_get_buffer  (audio_buffer& buffer);
    IFB_ENGINE_API void eng_audio_get_info    (audio_info& info);
    IFB_ENGINE_API void eng_audio_reset_stats (void);

    // for tools: the voices playing, and what was sent to the device
    // get_voices fills handles with up to capacity of them, pass each to eng_audio_voice_get_info
    // get_output copies the last frame_count frames, up to IFB_CONFIG_AUDIO_OUTPUT_FRAMES, oldest first, after the mix and the master volume
    IFB_ENGINE_API u32  eng_audio_get_voices  (hnd_audio_voice* handles, const u32 capacity);
    IFB_ENGINE_API u32  eng_audio_get_output  (f32* left, f32* right, const u32 frame_count);

    // a voice plays at its own volume times its group's, from 0 to 1, and every group starts at 1
    // a change fades over IFB_CONFIG_AUDIO_FADE_MS, on the voices that are playing too
    IFB_ENGINE_API void eng_audio_group_set_volume (const audio_group_e group, const f32 volume);
    IFB_ENGINE_API f32  eng_audio_group_get_volume (const audio_group_e group);

    // scales everything that goes to the device, after the groups, from 0 to 1, and it starts at 1
    // it covers anything written to the buffer directly too, and a change fades over IFB_CONFIG_AUDIO_FADE_MS
    IFB_ENGINE_API void eng_audio_set_master_volume (const f32 volume);
    IFB_ENGINE_API f32  eng_audio_get_master_volume (void);

    // voices are mixed into the buffer at the end of the frame, after the game and gui callbacks
    // a handle goes stale when its voice is freed, then the calls on it do nothing and get_info returns false

    // an owned voice on a sound asset by name, paused at the start, nothing is heard until it's played
    // it's kept until it's destroyed: when it ends, or a stop fades out, it goes back to the start and pauses
    // a streamed one is read from the bank a chunk at a time instead of loaded, and asks for its first chunks now
    // it holds a voice, and its sound in memory or one of IFB_CONFIG_AUDIO_STREAM_CAPACITY streams, even while it's paused
    // copy to runtime frees it, like every voice on a sound asset
    IFB_ENGINE_API hnd_audio_voice eng_audio_voice_create         (const cchar* name, const audio_group_e group, const f32 volume, const bool is_looping, const bool is_streamed);
    IFB_ENGINE_API void            eng_audio_voice_play           (const hnd_audio_voice h_voice); // fades in from where it is, and calls off a stop
    IFB_ENGINE_API void            eng_audio_voice_pause          (const hnd_audio_voice h_voice); // fades out, and holds its position
    IFB_ENGINE_API void            eng_audio_voice_destroy        (const hnd_audio_voice h_voice); // fades out, then frees

    // the one-shots below start playing right away, and are freed when they end or are stopped

    // the wav has to stay in memory until every voice playing it is freed, see eng_audio_voice_stop_all_using
    IFB_ENGINE_API hnd_audio_voice eng_audio_wav_play             (const wav* w, const audio_group_e group, const f32 volume, const bool is_looping);

    // plays a sound asset from the runtime database by name, it's loaded if it isn't in memory
    // the sound stays in memory while the voice plays, there's nothing to free
    IFB_ENGINE_API hnd_audio_voice eng_audio_sound_play           (const cchar* name, const audio_group_e group, const f32 volume, const bool is_looping);

    // plays a sound asset by name, reading it from the bank a chunk at a time instead of loading it, for music and other long sounds
    // the voice works the same as any other, but only IFB_CONFIG_AUDIO_STREAM_CAPACITY can play at once
    IFB_ENGINE_API hnd_audio_voice eng_audio_sound_stream         (const cchar* name, const audio_group_e group, const f32 volume, const bool is_looping);

    // loads a sound now, like during a loading screen, so its first play doesn't have to
    // it stays in memory until it's unloaded as many times as it was preloaded, the engine lets go of the rest at shutdown
    // false if there's no sound by that name, no room for it, or IFB_CONFIG_AUDIO_PRELOAD_CAPACITY sounds are already preloaded
    IFB_ENGINE_API bool            eng_audio_sound_preload        (const cchar* name);
    IFB_ENGINE_API void            eng_audio_sound_unload         (const cchar* name);
    IFB_ENGINE_API void            eng_audio_voice_stop           (const hnd_audio_voice h_voice); // fades out, then an owned voice rewinds and pauses, a one-shot is freed
    IFB_ENGINE_API void            eng_audio_voice_stop_now       (const hnd_audio_voice h_voice); // frees without a fade, owned or not
    IFB_ENGINE_API void            eng_audio_voice_stop_all_using (const wav* w);                  // frees without a fade, call it before freeing a wav
    IFB_ENGINE_API void            eng_audio_voice_set_volume     (const hnd_audio_voice h_voice, const f32 volume);
    IFB_ENGINE_API void            eng_audio_voice_set_looping    (const hnd_audio_voice h_voice, const bool is_looping);
    IFB_ENGINE_API void            eng_audio_voice_seek           (const hnd_audio_voice h_voice, const f64 position);
    IFB_ENGINE_API bool            eng_audio_voice_get_info       (const hnd_audio_voice h_voice, audio_voice_info& info);

    //--------------------------------------------------------------------
    // WAV
    //--------------------------------------------------------------------

    // pcm only, 8, 16, 24, or 32 bit. returns NULL if the file can't be read or the arena is too small
    IFB_ENGINE_API const wav* eng_wav_load_to_arena   (const cchar* path, const hnd_arena h_arena);
    IFB_ENGINE_API u32        eng_wav_get_frame_count (const wav* w);

    // one sample from -1 to 1
    IFB_ENGINE_API f32        eng_wav_get_sample      (const wav* w, const u32 frame, const u32 channel);

    //--------------------------------------------------------------------
    // PARALLAX 
    //--------------------------------------------------------------------
    
    IFB_ENGINE_API bool eng_parallax_set(const cchar* front, const cchar* mid, const cchar* back);

    //--------------------------------------------------------------------
    // FONT 
    //--------------------------------------------------------------------
   
    // bakes a ttf into a font blob on the arena, NULL if the file isn't a font, the atlas
    // would be bigger than 4096 x 4096, or the arena doesn't have room for the ttf and the blob
    IFB_ENGINE_API font*  eng_font_load_to_arena        (const hnd_file h_font_file, const hnd_arena h_arena, const font_config& cfg = font_config());
    IFB_ENGINE_API image* eng_font_glyph_table_to_image (const font* fnt, const hnd_arena h_arena);
    IFB_ENGINE_API bool   eng_font_load_preview         (const font* fnt, asset_preview& preview);
    IFB_ENGINE_API bool   eng_font_save                 (const font* fnt, const cchar* path);
    IFB_ENGINE_API bool   eng_font_recipe_save          (const font* fnt, const cchar* path_font, const cchar* path_ttf);
    IFB_ENGINE_API font*  eng_font_load_file_to_arena   (const cchar* path, const hnd_arena h_arena);
    IFB_ENGINE_API font*  eng_font_atlas_load_to_arena  (const cchar* name, const hnd_arena h_arena);

    // a font has to be on the gpu, and active, before text is drawn with it
    // the renderer finds fonts by their address, so release a font before its memory goes away
    IFB_ENGINE_API bool        eng_font_upload     (const font* fnt);
    IFB_ENGINE_API bool        eng_font_release    (const font* fnt);
    IFB_ENGINE_API bool        eng_font_set_active (const font* fnt);
    IFB_ENGINE_API const font* eng_font_get_active (void);

    // text layout, these don't draw anything or need the font on the gpu
    // len is the number of characters in str to use
    // the width of the widest line, newlines start a new line
    IFB_ENGINE_API f32 eng_font_measure_text (const font* fnt, const cchar* str, const u32 len);
    // breaks the text into lines no wider than max_width, at spaces when it can, and always at newlines
    // a word wider than max_width is broken where it runs out of room
    // returns the number of lines the text needs, only the first line_capacity are written to lines
    IFB_ENGINE_API u32 eng_font_wrap_text    (const font* fnt, const cchar* str, const u32 len, const f32 max_width, font_line* lines, const u32 line_capacity);

    //--------------------------------------------------------------------
    // IMMEDIATE DRAWING
    //--------------------------------------------------------------------
    // quads that aren't entities, pushed by the game every frame they should be seen
    // they draw in the order they're pushed, so later ones are on top
    // only what's pushed in the game callback is drawn
    //
    // the screen layer is in screen pixels, (0, 0) is the top left and y goes down,
    // and draws over everything. the world layer draws with the camera, after the entities
    //
    // sprites draw from the active sprite atlas and text from the active font,
    // anything else fails and draws nothing

    // the pixels the screen is laid out in, it's stretched to fill the window
    // 0 x 0 uses the window's size, so a screen pixel is a window pixel
    IFB_ENGINE_API void eng_draw_set_screen_size (const u32 width, const u32 height);
    IFB_ENGINE_API void eng_draw_get_screen_size (u32& width, u32& height);

    // screen
    IFB_ENGINE_API bool eng_draw_rect_screen          (const rect& dst, const color_rgba_f32& color);
    IFB_ENGINE_API bool eng_draw_sprite_screen        (const rect& dst, const hnd_sprite_atlas h_atlas, const u32 i_sprite, const color_rgba_f32& tint);
    // part of a sprite stretched to dst, region is in the sprite's pixels, for things like nine slice borders
    IFB_ENGINE_API bool eng_draw_sprite_region_screen (const rect& dst, const hnd_sprite_atlas h_atlas, const u32 i_sprite, const rect& region, const color_rgba_f32& tint);
    // pos is the top left of the first line, newlines move down a line
    // returns false if the font isn't active or the layer ran out of room
    IFB_ENGINE_API bool eng_draw_text_screen          (const font* fnt, const cchar* str, const u32 len, const vec2& pos, const color_rgba_f32& color);

    // world, the quad is 1 x 1 on the xy plane and centered on the origin, xform places it
    IFB_ENGINE_API bool eng_draw_rect_world           (const mat4& xform, const color_rgba_f32& color);
    IFB_ENGINE_API bool eng_draw_sprite_world         (const mat4& xform, const hnd_sprite_atlas h_atlas, const u32 i_sprite, const color_rgba_f32& tint);

    //--------------------------------------------------------------------
    // DEFINITIONS
    //--------------------------------------------------------------------

    struct eng_system_info {
        struct {
            u32              count;
            pfm_monitor_info primary;
            pfm_monitor_area working_area;
        } monitor;
        struct {
            u64 timestamp_curr;
            u64 timestamp_prev;
            u64 frequency;
        } time;
        pfm_memory_info mem_info;
    };

    struct eng_mem_map {
        memory stack;
        memory files;
        memory rendering;
        memory entities;
        memory gui;
        memory arenas;
        memory arenas_large;
        memory components;
        memory quads;
        memory physics;
        memory tiles;
        memory particles;
        memory assets;
        memory sprites;
        memory events;
        memory jobs;
        memory audio;
    };

    struct eng_game_context {
        int x;
    };

    // the pairs are the broad phase's candidates, the contacts are the ones that actually touch,
    // and resolved is the contacts that were pushed apart
    // a dropped pair didn't fit in the pair list, so it was never resolved
    // a dropped event didn't fit in the event queue, the colliders' procs still ran for it
    struct eng_physics_stats {
        u32 count_pairs;
        u32 count_pairs_dropped;
        u32 capacity_pairs;
        u32 count_contacts;
        u32 count_resolved;
        u32 count_events_dropped;
        f32 ms_detect;
        f32 ms_springs;
        f32 ms_integrate;
        f32 ms_resolve;
        f32 ms_dispatch;
        f32 ms_total;
    };

    static constexpr u32 ENG_MEM_STATS_RESERVATION_MAX = 32;

    // used is the committed pages pushed by the system that owns the reservation
    // arena pools push or claim the whole reservation at startup, so they always look full,
    // their arena stats are the real usage
    struct eng_mem_stats_reservation {
        const char* name;
        u32         size_capacity;
        u32         size_used;
        bool        is_arena_pool;
    };

    // used is the bytes pushed onto arenas in use, committed is every committed byte in the pool
    struct eng_mem_stats_arena_pool {
        u32 arena_size;
        u32 arena_count_total;
        u32 arena_count_used;
        u64 size_capacity;
        u64 size_used;
        u64 size_committed;
    };

    struct eng_mem_stats {
        u32                       reservation_count;
        eng_mem_stats_reservation reservations[ENG_MEM_STATS_RESERVATION_MAX];
        eng_mem_stats_arena_pool  arenas;
        eng_mem_stats_arena_pool  arenas_large;
        struct {
            u32 size_capacity;
            u32 size_used;
        } global_stack;
    };

    // the buffers the renderer fills every frame
    enum eng_renderer_buffer_e {
        eng_renderer_buffer_e_quads,            // entity quads, then particles
        eng_renderer_buffer_e_tiles,            // the map's tiles and walls
        eng_renderer_buffer_e_immediate_world,
        eng_renderer_buffer_e_immediate_screen,
        eng_renderer_buffer_e_particle_view,    // only filled on frames the view is requested
        eng_renderer_buffer_e_count
    };

    // sizes are bytes, item_size is the size of one quad or tile
    // used is what the last drawn frame put in the buffer,
    // peak is the most it has held since startup or the last reset
    struct eng_renderer_stats_buffer {
        const char* name;
        u32         size_used;
        u32         size_peak;
        u32         size_capacity;
        u32         item_size;
    };

    struct eng_renderer_stats {
        u32                       frame_count;  // frames the renderer has drawn
        eng_renderer_stats_buffer buffers[eng_renderer_buffer_e_count];
        eng_renderer_stats_buffer quads_entities;  // the part of the quad buffer each one used
        eng_renderer_stats_buffer quads_particles;
        struct {
            u32 size_used;
            u32 size_capacity;
        } memory;                               // the renderer's stack, the buffers and shaders come from it
        struct {
            u32 width;
            u32 height;
            f32 fov_y;
        } viewport;
        struct {
            u32 width;
            u32 height;
        } screen, particle_view, map_view;
        hnd_map map;
        struct {
            u32              count;
            u32              capacity;
            hnd_sprite_atlas active;
        } sprite_atlases;
        struct {
            u32  count;
            u32  capacity;
            bool has_active;
        } fonts;
    };
}
#endif  //IFB_ENGINE_HPP
