#ifndef GUI_HPP
#define GUI_HPP

#include "ifb.hpp"
#include "ifb-game.hpp" // gui_render returns a game_scene_id_e

namespace ifb {

    //--------------------------------------------------------------------
    // CONSTANTS
    //--------------------------------------------------------------------

    static constexpr f32 GUI_DRAG_FLOAT_SPEED =  0.001f;
    static constexpr f32 GUI_DRAG_FLOAT_MIN   = -1.000f;
    static constexpr f32 GUI_DRAG_FLOAT_MAX   =  1.000f;
    static constexpr f32 GUI_AUDIO_FADE_SECONDS = 0.020f;

    //--------------------------------------------------------------------
    // STRUCTURED TYPES
    //--------------------------------------------------------------------

    struct gui_strings;
    struct game_context;

    //--------------------------------------------------------------------
    // METHODS
    //--------------------------------------------------------------------

    // context (gui_open and gui_render are called by the game, so they're not internal)
                 void  gui_open               (void);
    IFB_INTERNAL void  gui_close              (void);
    // gui_render returns the scene picked from game > scenes this frame, none if nothing was picked
    // the gui is a separate library and can't call game_scene_request, so the game requests the switch
                 game_scene_id_e gui_render      (game_context* game_ctx);
    IFB_INTERNAL game_scene_id_e gui_main_window (game_context* game_ctx);

    // engine
    IFB_INTERNAL void  gui_engine_imgui_demo             (bool& is_open);
    IFB_INTERNAL void  gui_engine_implot_demo            (bool& is_open);
    IFB_INTERNAL void  gui_engine_system                 (bool& is_open);
    IFB_INTERNAL bool  gui_engine_profiler_is_available  (void);
    IFB_INTERNAL bool  gui_engine_profiler_is_running    (void);
    IFB_INTERNAL void  gui_engine_profiler_open          (void);
    IFB_INTERNAL void  gui_engine_particle_system        (bool& is_open);
    IFB_INTERNAL void  gui_engine_sprite_atlas_builder   (bool& is_open);
    IFB_INTERNAL void  gui_engine_sprite_atlas_inspector (bool& is_open);
    IFB_INTERNAL void  gui_engine_audio_test             (bool& is_open);
    IFB_INTERNAL void  gui_engine_wav_player             (bool& is_open);
    IFB_INTERNAL void  gui_engine_memory                 (bool& is_open);
    IFB_INTERNAL void  gui_engine_hash_calculator        (bool& is_open);
    IFB_INTERNAL void  gui_engine_font_viewer            (bool& is_open);
    IFB_INTERNAL void  gui_engine_renderer               (bool& is_open);

    // game
    IFB_INTERNAL void  gui_game_player_rig       (bool& is_open, game_context* game_ctx);
    IFB_INTERNAL void  gui_game_audio            (bool& is_open, game_context* game_ctx);
    IFB_INTERNAL void  gui_game_asset_dictionary (bool& is_open);
    IFB_INTERNAL void  gui_game_asset_database   (bool& is_open);
    IFB_INTERNAL void  gui_game_tile_coords      (const bool is_enabled, const game_context* game_ctx);
    IFB_INTERNAL void  gui_game_physics_test     (const game_context* game_ctx);

    // entities
    IFB_INTERNAL void  gui_entity_manager     (bool& is_open);
    IFB_INTERNAL void  gui_quad_manager       (bool& is_open);

    // renderer
    IFB_INTERNAL void  gui_renderer_camera    (bool& is_open);

    // controls
    IFB_INTERNAL void  gui_control_vec3       (const char* name, vec3& v);

    // table columns
    IFB_INTERNAL void  gui_table_column_fixed   (const char* label, const char* widest_value, const f32 extra_width = 0.0f);
    IFB_INTERNAL void  gui_table_column_stretch (const char* label, const f32 weight = 1.0f);

    //--------------------------------------------------------------------
    // DEFINITIONS
    //--------------------------------------------------------------------

    struct gui_strings {
        inline static const char* menu_engine                                        = "Engine";
        inline static const char* menu_engine_item_imgui_demo                        = "ImGui Demo";
        inline static const char* menu_engine_item_implot_demo                       = "ImPlot Demo";
        inline static const char* menu_engine_item_system                            = "System";
        inline static const char* menu_engine_menu_sprite_tools                      = "Sprite Tools";
        inline static const char* menu_engine_menu_sprite_tools_item_atlas_builder   = "Sprite Atlas Builder";
        inline static const char* menu_engine_menu_sprite_tools_item_atlas_inspector = "Sprite Atlas Inspector";
        inline static const char* menu_engine_item_particle_system                   = "Particle System";
        inline static const char* menu_engine_item_audio_test                        = "Audio Test";
        inline static const char* window_engine_audio_test                           = "Audio Test";
        inline static const char* menu_engine_item_wav_player                        = "WAV Player";
        inline static const char* window_engine_wav_player                           = "WAV Player";
        inline static const char* menu_engine_item_memory                            = "Memory";
        inline static const char* window_engine_memory                               = "Memory";
        inline static const char* menu_engine_menu_tools                             = "Tools";
        inline static const char* menu_engine_menu_tools_item_hash_calculator        = "Hash Calculator";
        inline static const char* menu_engine_menu_tools_font_viewer                 = "Font Viewer";
        inline static const char* menu_engine_menu_tools_item_profiler               = "Profiler (Tracy)";
        inline static const char* menu_engine_menu_tools_item_profiler_unavailable   = "Build with IFB_ENABLE_PROFILING and tracy's gui-tools feature to use the profiler";
        inline static const char* window_engine_hash_calculator                      = "Hash Calculator";
        inline static const char* menu_entities                                      = "Entities";
        inline static const char* menu_entity_item_manager                           = "Entity Manager";
        inline static const char* menu_engine_menu_renderer                          = "Renderer";
        inline static const char* menu_engine_menu_renderer_item_stats               = "Stats";
        inline static const char* menu_engine_menu_renderer_item_camera              = "Camera";
        inline static const char* menu_engine_menu_renderer_item_grid                = "Grid";
        inline static const char* window_engine_renderer                             = "Renderer";
        inline static const char* window_renderer_camera                             = "Renderer Camera";
        inline static const char* camera_origin                                      = "Camera Origin";
        inline static const char* camera_target                                      = "Camera Target";
        inline static const char* menu_entity_item_quad_mngr                         = "Quad Manager";
        inline static const char* menu_game                                          = "Game";
        inline static const char* menu_game_item_player_rig                          = "Player Rig";
        inline static const char* menu_game_item_audio                               = "Audio";
        inline static const char* window_game_audio                                  = "Game Audio";
        inline static const char* menu_game_item_tile_coords                         = "Tile Coordinates";
        inline static const char* menu_game_menu_scenes                              = "Scenes";
        inline static const char* menu_game_menu_scenes_item_intro                   = "00 - Intro";
        inline static const char* menu_game_menu_testing                             = "Testing";
        inline static const char* menu_game_menu_testing_item_dev                    = "Dev";
        inline static const char* menu_game_menu_testing_item_cliff_town             = "Cliff Town";
        inline static const char* menu_game_menu_testing_item_physics                = "Physics";
        inline static const char* menu_game_menu_testing_item_ui                     = "UI";
        inline static const char* window_game_physics_test                           = "Physics Test";
        inline static const char* menu_game_menu_assets                              = "Assets";
        inline static const char* menu_game_menu_assets_item_dictionary              = "Asset Dictionary";
        inline static const char* menu_game_menu_assets_item_database                = "Asset Database";
        inline static const char* menu_engine_menu_tools_item_map_builder            = "Map Builder";
    } static * _gui_str;
};

#endif //GUI_HPP
