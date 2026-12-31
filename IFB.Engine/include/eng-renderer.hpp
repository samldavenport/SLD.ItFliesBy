#ifndef ENG_RENDERER_HPP
#define ENG_RENDERER_HPP

#include "sld-opengl.hpp"
#include "ifb.hpp"
#include "ifb-config.hpp"
#include "eng-quad.hpp"
#include "eng-memory.hpp"

namespace ifb {

    //--------------------------------------------------------------------
    // CONSTANTS
    //--------------------------------------------------------------------

    static constexpr u32 QUAD_VERTEX_COUNT            = 4;
    static constexpr u32 QUAD_ELEMENT_COUNT           = 6;
    static constexpr u32 QUAD_ELEMENT_DATA_SIZE       = sizeof(u32) * QUAD_ELEMENT_COUNT;

    // the quad buffers are sized in bytes, they hold as many quads as fit
    // entity quads and particles share one, the immediate layers and particle view each have their own
    static constexpr u32 QUAD_RENDER_CAPACITY         = config::quad_render_buffer_size / sizeof(quad_vertices);
    static constexpr u32 QUAD_RENDER_BUFFER_SIZE      = QUAD_RENDER_CAPACITY * sizeof(quad_vertices);
    static_assert(QUAD_RENDER_CAPACITY != 0, "the quad render buffer can't hold a quad");
    static constexpr u32 RENDERER_ASSET_PREVIEW_COUNT = 5; // one texture for each window that previews assets
    static constexpr u32 RENDERER_FONT_CAPACITY       = 4; // fonts that can be on the gpu at once

    // the quad shader's samplers
    static constexpr u32 RENDER_GL_TEXTURE_SLOT_SPRITE_ATLAS = 0;
    static constexpr u32 RENDER_GL_TEXTURE_SLOT_FONT_ATLAS   = 1;

    // every atlas on the gpu has its own texture slot, so the map and quads can mix sprites from all of them
    // these go after the parallax layers, which use 1 to 3
    static constexpr u32 RENDER_GL_TEXTURE_SLOT_SPRITE_ATLAS_FIRST = 4;
    static_assert(config::sprite_atlas_table_capacity == 4, "the tile and quad shaders have 4 atlas samplers");

    //--------------------------------------------------------------------
    // STRUCTURED TYPES
    //--------------------------------------------------------------------

    struct renderer;
    struct renderer_shader_source;
    struct renderer_tile_vertex;
    struct renderer_tile_shader;
    struct renderer_particle_shader;
    struct renderer_parallax_shader;
    struct eng_renderer_stats;

    //--------------------------------------------------------------------
    // DEFINITIONS
    //--------------------------------------------------------------------

    struct renderer_shader_source {
        const cchar* data;
        u32          size;
    };

    //--------------------------------------------------------------------
    // GLOBALS
    //--------------------------------------------------------------------

    static renderer* _renderer;

    //--------------------------------------------------------------------
    // METHODS
    //--------------------------------------------------------------------

    IFB_INTERNAL renderer*   renderer_create                           (void);
    IFB_INTERNAL void        renderer_startup                          (reservation* res);
    IFB_INTERNAL void        renderer_shutdown                         (void);
    IFB_INTERNAL void        renderer_update_view_matrix               (void);
    IFB_INTERNAL void        renderer_begin_step                       (void);
    IFB_INTERNAL void        renderer_draw_buffers                     (const f32 alpha);
    IFB_INTERNAL void        renderer_view_projection_xform            (mat4& xform);
    IFB_INTERNAL bool        renderer_upload_sprite_atlas              (const hnd_sprite_atlas h_atlas);
    IFB_INTERNAL bool        renderer_release_sprite_atlas             (const hnd_sprite_atlas h_atlas);
    IFB_INTERNAL bool        renderer_set_active_sprite_atlas          (const hnd_sprite_atlas h_atlas);
    IFB_INTERNAL hnd_sprite_atlas renderer_get_active_sprite_atlas     (void);
    IFB_INTERNAL u32         renderer_get_sprite_atlas_texture         (const hnd_sprite_atlas h_atlas);
    IFB_INTERNAL u32         renderer_get_sprite_atlas_index           (const hnd_sprite_atlas h_atlas);
    IFB_INTERNAL bool        renderer_set_map                          (const hnd_map h_map);
    IFB_INTERNAL bool        renderer_is_grid_visible                  (void);
    IFB_INTERNAL void        renderer_set_grid_visible                 (const bool is_visible);
    IFB_INTERNAL const vec3& renderer_get_camera_origin                (void);
    IFB_INTERNAL const vec3& renderer_get_camera_target                (void);
    IFB_INTERNAL void        renderer_get_camera_orientation           (orientation& o);
    IFB_INTERNAL void        renderer_get_camera_xform                 (mat4& xform);
    IFB_INTERNAL void        renderer_free_camera_set_enabled          (const bool is_enabled);
    IFB_INTERNAL bool        renderer_free_camera_is_enabled           (void);
    IFB_INTERNAL void        renderer_free_camera_reset                (void);
    IFB_INTERNAL const vec3& renderer_free_camera_get_origin           (void);
    IFB_INTERNAL const vec3& renderer_free_camera_get_target           (void);
    IFB_INTERNAL void        renderer_free_camera_set_origin           (const vec3& origin);
    IFB_INTERNAL void        renderer_free_camera_set_target           (const vec3& target);
    IFB_INTERNAL void        renderer_free_camera_get_xform            (mat4& xform);
    IFB_INTERNAL f32         renderer_free_camera_get_fov              (void);
    IFB_INTERNAL void        renderer_free_camera_set_fov              (const f32 fov_y);
    IFB_INTERNAL void        renderer_set_camera_origin                (const vec3& origin);
    IFB_INTERNAL void        renderer_set_camera_target                (const vec3& target);
    IFB_INTERNAL void        renderer_set_viewport_dimensions          (const u32 width, const u32 height);
    IFB_INTERNAL void        renderer_get_viewport_size                (u32& width, u32& height);
    IFB_INTERNAL f32         renderer_get_viewport_aspect_ratio        (void);
    IFB_INTERNAL void        renderer_get_viewport_xform               (mat4& xform);
    IFB_INTERNAL f32         renderer_get_viewport_fov                 (void);
    IFB_INTERNAL void        renderer_set_viewport_fov                 (const f32 fov_y);
    IFB_INTERNAL void        renderer_request_particle_view            (const u32 width, const u32 height);
    IFB_INTERNAL u32         renderer_get_particle_view_texture        (void);
    IFB_INTERNAL const vec3& renderer_get_particle_view_camera_origin  (void);
    IFB_INTERNAL const vec3& renderer_get_particle_view_camera_target  (void);
    IFB_INTERNAL void        renderer_set_particle_view_camera_origin  (const vec3& origin);
    IFB_INTERNAL void        renderer_set_particle_view_camera_target  (const vec3& target);
    IFB_INTERNAL u32         renderer_set_asset_preview_texture        (const u32 slot, const u32 width, const u32 height, const byte* pixels, const bool is_nearest = false);
    IFB_INTERNAL void        renderer_request_map_view                 (const hnd_map h_map, const u32 width, const u32 height);
    IFB_INTERNAL u32         renderer_get_map_view_texture             (void);
    IFB_INTERNAL void        renderer_get_map_view_camera              (vec3& origin, vec3& target);
    IFB_INTERNAL void        renderer_set_map_view_camera              (const vec3& origin, const vec3& target);
    IFB_INTERNAL void        renderer_get_map_view_xform               (mat4& xform);
    IFB_INTERNAL void        renderer_set_map_view_grid_visible        (const bool is_visible);
    IFB_INTERNAL bool        renderer_set_parallax                     (const cchar* back, const cchar* mid, const cchar* front);
    IFB_INTERNAL void        renderer_sync_parallax                    (void);
    IFB_INTERNAL bool        renderer_get_parallax_backdrop_z          (const hnd_map h_map, f32& backdrop_z);
    IFB_INTERNAL bool        renderer_upload_font                      (const font* fnt);
    IFB_INTERNAL bool        renderer_release_font                     (const font* fnt);
    IFB_INTERNAL bool        renderer_set_active_font                  (const font* fnt);
    IFB_INTERNAL const font* renderer_get_active_font                  (void);
    IFB_INTERNAL void        renderer_immediate_reset                  (void);
    IFB_INTERNAL bool        renderer_immediate_push_world             (const quad_vertices& vertices);
    IFB_INTERNAL bool        renderer_immediate_push_screen            (const quad_vertices& vertices);
    IFB_INTERNAL void        renderer_set_screen_size                  (const u32 width, const u32 height);
    IFB_INTERNAL void        renderer_get_screen_size                  (u32& width, u32& height);
    IFB_INTERNAL void        renderer_get_stats                        (eng_renderer_stats& stats);
    IFB_INTERNAL void        renderer_reset_stats_peaks                (void);

    struct render_buffers;
    struct render_vertex_buffer;
    struct render_element_buffer;
    struct render_gl;
    struct renderer_viewport;
    struct renderer_camera;
    struct renderer_quad_shader;
    struct renderer_direction_gizmo_shader;
    struct renderer_grid_shader;
    struct renderer_particle_view;
    struct renderer_map_view;
    struct render_sprite_atlas_texture;
    struct render_font_texture;
    struct renderer_immediate;

    // context
    IFB_INTERNAL void*                        renderer_memory_alloc              (const u32 size);
    IFB_INTERNAL render_sprite_atlas_texture* renderer_find_sprite_atlas_texture (const hnd_sprite_atlas h_atlas);
    IFB_INTERNAL void                         renderer_use_sprite_atlas_textures (void);
    IFB_INTERNAL bool                         renderer_set_sprite_atlas_samplers (gl_context* gl, const gl_program program);
    IFB_INTERNAL render_font_texture*         renderer_find_font_texture         (const font* fnt);
    IFB_INTERNAL void                         renderer_use_quad_textures         (void);

    // camera
    IFB_INTERNAL renderer_camera*      renderer_camera_create              (void);
    IFB_INTERNAL void                  renderer_camera_init                (renderer_camera* camera);
    IFB_INTERNAL const vec3&           renderer_camera_get_origin          (renderer_camera* camera);
    IFB_INTERNAL const vec3&           renderer_camera_get_target          (renderer_camera* camera);
    IFB_INTERNAL void                  renderer_camera_set_origin          (renderer_camera* camera, const vec3& origin);
    IFB_INTERNAL void                  renderer_camera_set_target          (renderer_camera* camera, const vec3& target);
    IFB_INTERNAL void                  renderer_camera_get_orientation     (renderer_camera* camera, orientation& ori);
    IFB_INTERNAL void                  renderer_camera_get_xform           (renderer_camera* camera, mat4& xform);

    // viewport
    IFB_INTERNAL renderer_viewport*    renderer_viewport_create            (void);
    IFB_INTERNAL void                  renderer_viewport_init              (renderer_viewport* viewport);
    IFB_INTERNAL void                  renderer_viewport_set_dimensions    (renderer_viewport* viewport, gl_context* gl, const u32 width, const u32 height);
    IFB_INTERNAL f32                   renderer_viewport_get_aspect_ratio  (renderer_viewport* viewport);
    IFB_INTERNAL void                  renderer_viewport_get_xform         (renderer_viewport* viewport, mat4& xform);
   
    // buffers
    IFB_INTERNAL render_buffers*       render_buffers_create               (void);
    IFB_INTERNAL void                  render_buffers_alloc_and_init       (render_buffers* buffers);
    IFB_INTERNAL void                  render_buffers_render_quads         (render_buffers* buffers, renderer_camera* camera);
    IFB_INTERNAL void                  render_buffers_render_tiles         (render_buffers* buffers, const hnd_map h_map);

    // quad
    IFB_INTERNAL renderer_quad_shader* renderer_quad_shader_create         (void);
    IFB_INTERNAL void                  renderer_quad_shader_init           (renderer_quad_shader* shdr, gl_context* gl, render_buffers* buffers, const renderer_shader_source& src_vertex, const renderer_shader_source& src_fragment);
    IFB_INTERNAL void                  renderer_quad_draw                  (renderer_quad_shader* shdr, gl_context* gl, render_buffers* buffers, const mat4& view_proj_xform);

    // immediate
    IFB_INTERNAL renderer_immediate*   renderer_immediate_create           (void);
    IFB_INTERNAL void                  renderer_immediate_init             (renderer_immediate* imm, gl_context* gl, renderer_quad_shader* shdr_quad);
    IFB_INTERNAL void                  renderer_immediate_clear            (renderer_immediate* imm);
    IFB_INTERNAL bool                  renderer_immediate_push             (render_vertex_buffer* layer, const quad_vertices& vertices);
    IFB_INTERNAL void                  renderer_immediate_draw_world       (renderer_immediate* imm, gl_context* gl, renderer_quad_shader* shdr_quad, const mat4& view_proj_xform);
    IFB_INTERNAL void                  renderer_immediate_draw_screen      (renderer_immediate* imm, gl_context* gl, renderer_quad_shader* shdr_quad, const f32 width, const f32 height);

    // grid
    IFB_INTERNAL renderer_grid_shader* renderer_grid_shader_create         (void);
    IFB_INTERNAL void                  renderer_grid_shader_init           (renderer_grid_shader* shdr, gl_context* gl, render_buffers* buffers, const renderer_shader_source& src_vertex, const renderer_shader_source& src_fragment);
    IFB_INTERNAL void                  renderer_grid_draw                  (renderer_grid_shader* shdr, gl_context* gl, render_buffers* buffers, const mat4& view_proj_xform);

    IFB_INTERNAL renderer_direction_gizmo_shader* renderer_direciton_gizmo_shader_create (void);
    IFB_INTERNAL void                             renderer_direciton_gizmo_shader_init   (renderer_direction_gizmo_shader* shdr, gl_context* gl, const renderer_shader_source& src_vertex, const renderer_shader_source& src_fragment);
    IFB_INTERNAL void                             renderer_direction_gizmo_draw          (renderer_direction_gizmo_shader* shdr, gl_context* gl);
    
    // particle view
    IFB_INTERNAL renderer_particle_view* renderer_particle_view_create  (void);
    IFB_INTERNAL void                    renderer_particle_view_init    (renderer_particle_view* view, gl_context* gl, render_buffers* buffers, renderer_quad_shader* shdr_quad);
    IFB_INTERNAL void                    renderer_particle_view_request (renderer_particle_view* view, const u32 width, const u32 height);
    IFB_INTERNAL void                    renderer_particle_view_draw    (renderer_particle_view* view, gl_context* gl, render_buffers* buffers, renderer_quad_shader* shdr_quad, renderer_grid_shader* shdr_grid);

    // map view
    IFB_INTERNAL renderer_map_view*    renderer_map_view_create        (void);
    IFB_INTERNAL void                  renderer_map_view_init          (renderer_map_view* view, gl_context* gl);
    IFB_INTERNAL void                  renderer_map_view_request       (renderer_map_view* view, const hnd_map h_map, const u32 width, const u32 height);
    IFB_INTERNAL void                  renderer_map_view_get_view_proj (renderer_map_view* view, mat4& xform);
    IFB_INTERNAL void                  renderer_map_view_draw          (renderer_map_view* view, gl_context* gl, render_buffers* buffers, renderer_tile_shader* shdr_tile, renderer_grid_shader* shdr_grid);

    // tile
    IFB_INTERNAL renderer_tile_shader* renderer_tile_shader_create (void);
    IFB_INTERNAL void                  renderer_tile_shader_init   (renderer_tile_shader* shdr, gl_context* gl, render_buffers* buffers, const renderer_shader_source& src_vertex, const renderer_shader_source& src_fragment);
    IFB_INTERNAL void                  renderer_tile_draw          (renderer_tile_shader* shdr, gl_context* gl, render_buffers* buffers, const hnd_map map_hnd, const mat4& view_proj_xform);

    // parallax
    IFB_INTERNAL renderer_parallax_shader* renderer_parallax_shader_create     (void);
    IFB_INTERNAL void                      renderer_parallax_shader_init       (renderer_parallax_shader* shdr, gl_context* gl, const renderer_shader_source& src_vertex, const renderer_shader_source& src_fragment);
    IFB_INTERNAL bool                      renderer_parallax_shader_set_layers (renderer_parallax_shader* shdr, gl_context* gl, const cchar* names[3]);
    IFB_INTERNAL void                      renderer_parallax_shader_draw       (renderer_parallax_shader* shdr, gl_context* gl, const mat4& view_proj_xform, const vec3& camera_origin, const f32 fov_y, const f32 aspect_ratio, const f32 backdrop_z);
};

#endif //ENG_RENDERER_HPP
