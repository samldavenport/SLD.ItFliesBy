#ifndef IFB_GAME_HPP
#define IFB_GAME_HPP

#include "ifb.hpp"
#include "sld.hpp"

#define IFB_GAME static

namespace ifb {

    IFB_U32(game_character_state_u32);
    enum game_character_state_e {
        game_character_state_e_idle_left    = 0,
        game_character_state_e_idle_right   = 1,
        game_character_state_e_walk_left_1  = 2,
        game_character_state_e_walk_left_2  = 3,
        game_character_state_e_walk_left_3  = 4,
        game_character_state_e_walk_left_4  = 5,
        game_character_state_e_walk_right_1 = 6,
        game_character_state_e_walk_right_2 = 7,
        game_character_state_e_walk_right_3 = 8,
        game_character_state_e_walk_right_4 = 9
    };
      
    IFB_U32(game_character_direction_u32);
    enum game_character_direction_e {
        game_character_direction_e_left  = 0,
        game_character_direction_e_right = 1,
    };

    IFB_U32(game_jig_sprite_u32);
    enum game_jig_sprite_e {
        game_jig_sprite_e_left_0  = 0,
        game_jig_sprite_e_left_1  = 1,
        game_jig_sprite_e_left_2  = 2,
        game_jig_sprite_e_left_3  = 3,
        game_jig_sprite_e_right_0 = 4,
        game_jig_sprite_e_right_1 = 5,
        game_jig_sprite_e_right_2 = 6,
        game_jig_sprite_e_right_3 = 7
    };

    IFB_U32(game_jig_maneuver_type_u32);
    enum game_jig_maneuver_type_e {
        game_jig_maneuver_e_none        = 0,
        game_jig_maneuver_e_navigate_to = 1,
        game_jig_maneuver_e_zoomies     = 2,
        game_jig_maneuver_e_somersault  = 3
    };

    struct game_jig_maneuver {
        game_jig_maneuver_type_u32 type;
        u32                        accum;  // how many zoomies or somersaults he's finished, a takeoff counts as a zoomie
        u32                        speed;  // tiles per second
        bool                       was_following; // turned back on when the maneuver ends, always off for navigate
        bool                       was_facing;
        union {
            struct {
                cmpnt_map_coords map_coords;
            } navigate;

            struct {
                u32            count;       // how many times he crosses the screen, not counting the takeoff or the way back
                cmpnt_position pos_home;    // where he was hovering, he settles back here
                cmpnt_position pos_start;   // the path he's on now
                vec3           direction;
                f32            distance;
            } zoomies;

            struct {
                u32            count;
                f32            radius;      // world units
                f32            angle;       // how far around he's gone in total, 0 is the bottom of the first loop
                f32            spin;        // 1 is counterclockwise, -1 is clockwise, backwards depends on which way he faces
                cmpnt_position pos_start;   // the bottom of the loop
                cmpnt_position pos_home;    // where he was hovering, he settles back here
            } somersault;
        } data;
    };

    // the gui can't call the game's functions, so it fills these out
    // and jig executes the maneuver on his next update
    struct game_jig_navigate_request {
        cmpnt_map_coords map_coords;
        u32              speed;         // tiles per second
        bool             is_requested;  // cleared once the maneuver is executed
    };

    struct game_jig_zoomies_request {
        u32  count;
        u32  speed;         // tiles per second
        bool is_requested;  // cleared once the maneuver is executed
    };

    struct game_jig_somersault_request {
        u32  count;
        u32  speed;         // tiles per second
        f32  radius;        // tiles
        bool is_requested;  // cleared once the maneuver is executed
    };

    // jig's trail fades from the first color to the second, the box he comes out of explodes in them too
    static constexpr u32 GAME_JIG_TRAIL_COLOR_PRIMARY   = 0x83A598FF;
    static constexpr u32 GAME_JIG_TRAIL_COLOR_SECONDARY = 0x45858800;

    struct game_jig {
        entity_id                    id;
        entity_id                    anchor_id;
        cmpnt_position               hover_pos;     // where the anchor is without the bob, it stays put while jig isn't following
        f32                          offset_x;
        f32                          bob_time_s;
        f32                          fly_progress;
        f32                          fly_blend;
        game_jig_sprite_u32          sprite;
        game_character_direction_u32 direction;
        game_jig_maneuver            maneuver;
        game_jig_navigate_request    navigate_request;
        game_jig_zoomies_request     zoomies_request;
        game_jig_somersault_request  somersault_request;
        bool                         is_following;  // jig hovers in place when this is off
        bool                         is_facing;     // jig turns to face connor, when this is off he keeps his direction
    };

    struct game_connor {
        entity_id                    id;
        cmpnt_position               prev_pos;          // where connor was last update, jig's anchor moves by the difference
        f32                          walk_timer;
        game_character_state_u32     state;
        game_character_direction_u32 direction;
        bool                         walk_cycle_change; // the next walk frame is due
    };

    struct game_player_rig {
        hnd_map     current_map_hnd;   // INVALID_HANDLE until game_player_rig_place
        game_connor connor;
        game_jig    jig;               // only valid if has_jig
        bool        has_connor;
        bool        has_jig;           
        bool        is_input_locked;   // the movement keys are ignored, like while a dialog is open
        bool        is_scene_locked;   // set by the scene to keep the keys locked, is_input_locked is worked out again every update
    };

    struct game_map {
        hnd_map eng_hnd;
    };

    struct game_sprites {
        hnd_sprite_atlas h_atlas;
        u32              i_sprite_connor;
        u32              i_sprite_jig;
    };

    struct game_block_entity {
        entity_id id_face;
        entity_id id_solid;
    };

    struct game_block_entity_def {
        const cchar* cstr_name_face;
        const cchar* cstr_name_solid;
        const cchar* cstr_sprite;
        f32          col;       // the left edge
        f32          cols;
        f32          row_back;  // its footprint on the floor, the sprite stands on the front edge
        f32          row_front;
        f32          height;
    };

    static constexpr f32 GAME_SFX_VOLUME       = 0.25f;
    static constexpr f32 GAME_MUSIC_VOLUME     = 0.3f;
    static constexpr f32 GAME_MUSIC_FADE_OUT_S = 1.25f; // from full volume to silent

    IFB_U32(game_audio_music_state_u32);
    enum game_audio_music_state_e {
        game_audio_music_state_e_none     = 0, // playing, paused, or not set, the engine's voice says which
        game_audio_music_state_e_delayed  = 1,
        game_audio_music_state_e_fade_out = 2  // turned down a little each update, then stopped
    };

    struct game_audio {
        hnd_audio_voice            h_music; // INVALID_HANDLE if it couldn't start, like without the sound bank
        hnd_audio_voice            h_sfx;   // stale once the sfx finishes
        game_audio_music_state_u32 music_state;
        f32                        fade_out_volume; // the music's volume while it fades out
    };

    static constexpr const cchar* GAME_SCENE_DEV_NAME        = "DEV";
    static constexpr const cchar* GAME_SCENE_CLIFF_TOWN_NAME = "CLIFF-TOWN";
    static constexpr const cchar* GAME_SCENE_PHYSICS_NAME    = "PHYSICS";
    static constexpr const cchar* GAME_SCENE_UI_TEST_NAME    = "UI-TEST";
    static constexpr const cchar* GAME_SCENE_INTRO_NAME      = "INTRO";
    static constexpr const cchar* GAME_SCENE_EMPTY_NAME      = "EMPTY";

    struct game_npc_mngr;

    //--------------------------------------------------------------------
    // DIALOG
    //--------------------------------------------------------------------
    // a box along the bottom of the screen that types its text out a character at a time
    // the text is wrapped when it opens, then shown a page of lines at a time
    struct game_dialog;

    static constexpr u32 GAME_DIALOG_LINE_CAPACITY    = 32;     // lines past this are cut off
    static constexpr u32 GAME_DIALOG_LINES_PER_PAGE   = 2;
    static constexpr f32 GAME_DIALOG_CHARS_PER_SECOND = 40.0f;
    static constexpr f32 GAME_DIALOG_MARGIN           = 16.0f;  // screen pixels around the box
    static constexpr f32 GAME_DIALOG_BORDER           = 4.0f;
    static constexpr f32 GAME_DIALOG_PADDING          = 16.0f;  // inside the border, around the text
    static constexpr f32 GAME_DIALOG_LINE_SPACING     = 8.0f;   // on top of the font's line height
    static constexpr f32 GAME_DIALOG_ARROW_SIZE       = 8.0f;   // the "more" marker in the bottom right corner
    static constexpr f32 GAME_DIALOG_ARROW_BLINK_S    = 0.4f;   // how long the marker is shown, then hidden
    static constexpr u32 GAME_DIALOG_COLOR_BORDER     = 0x303040FF;
    static constexpr u32 GAME_DIALOG_COLOR_FILL       = 0xF8F8F8FF;
    static constexpr u32 GAME_DIALOG_COLOR_TEXT       = 0x303040FF;

    //--------------------------------------------------------------------
    // IN-GAME UI
    //--------------------------------------------------------------------
    // immediate mode controls drawn on the screen layer: buttons, checkboxes, sliders, and drop downs
    // call them between game_ui_begin and game_ui_end every pass they should be seen, like any immediate drawing
    // each one is placed with a rect in screen pixels, and found again from one pass to the next by its label,
    // so the labels in a pass have to be unique
    //
    // the mouse clicks and drags them, and the keyboard works them too:
    //   up / down     move the focus from control to control, in the order they're called
    //   left / right  move a slider, or pick the next or last item in a drop down
    //   enter / space press a button, flip a checkbox, open a drop down, or pick the highlighted item

    static constexpr f32 GAME_UI_BORDER              = 2.0f;   // screen pixels
    static constexpr f32 GAME_UI_PADDING             = 8.0f;   // inside the border, around the text
    static constexpr f32 GAME_UI_SLIDER_KNOB_WIDTH   = 12.0f;
    static constexpr f32 GAME_UI_SLIDER_KEY_STEPS    = 20.0f;  // a key press moves a slider a twentieth of its range
    static constexpr u32 GAME_UI_DROPDOWN_ITEMS_MAX  = 16;     // items past this aren't shown in the open list
    static constexpr u32 GAME_UI_COLOR_BORDER        = 0x303040FF;
    static constexpr u32 GAME_UI_COLOR_FILL          = 0xF8F8F8FF;
    static constexpr u32 GAME_UI_COLOR_FILL_HOT      = 0xDCE4F8FF; // under the mouse
    static constexpr u32 GAME_UI_COLOR_FILL_ACTIVE   = 0xB8C8F0FF; // held down
    static constexpr u32 GAME_UI_COLOR_FOCUS         = 0xF0A020FF; // the keyboard focus outline
    static constexpr u32 GAME_UI_COLOR_TEXT          = 0x303040FF;
    static constexpr u32 GAME_UI_COLOR_TRACK         = 0x9098B0FF; // a slider's groove, and a checkbox's tick

    // is_input_enabled false draws the controls without letting anything use them, like while the game is paused
    IFB_GAME void game_ui_begin    (const font* fnt, const bool is_input_enabled);
    // draws the open drop down's list over everything else
    IFB_GAME void game_ui_end      (void);
    // 0xRRGGBBAA text for the controls called after it, game_ui_begin sets it back to GAME_UI_COLOR_TEXT
    // an open drop down's list keeps the color its drop down was called with
    IFB_GAME void            game_ui_set_text_color (const color_rgba_u32 color);
    IFB_GAME color_rgba_u32  game_ui_get_text_color (void);
    // true the pass it's clicked
    IFB_GAME bool game_ui_button   (const rect& dst, const cchar* label);
    // true the pass value flips
    IFB_GAME bool game_ui_checkbox (const rect& dst, const cchar* label, bool& value);
    // true each pass value changes, value is kept between min and max
    IFB_GAME bool game_ui_slider   (const rect& dst, const cchar* label, f32& value, const f32 min, const f32 max);
    // true the pass selected changes, items has to stay around until game_ui_end
    IFB_GAME bool game_ui_dropdown (const rect& dst, const cchar* label, const cchar* const* items, const u32 item_count, u32& selected);
    // text that isn't a control, vertically centered in dst
    IFB_GAME void game_ui_label    (const rect& dst, const cchar* text);

    IFB_U32(game_dialog_state_u32);
    enum game_dialog_state_e {
        game_dialog_state_e_closed = 0,
        game_dialog_state_e_typing = 1, // the page is still being revealed
        game_dialog_state_e_paused = 2  // the page is all shown, waiting for the player
    };


    //--------------------------------------------------------------------
    // NPCS
    //--------------------------------------------------------------------
    // npcs are built like connor, without the input, and with their own sprites
    // the manager updates and renders every one placed in the current scene, and runs its proc, if it has one
    //
    // the manager belongs to the game context, and outlives the scenes
    // an npc's entity belongs to the scene it was placed in, and is gone with it
    // so the manager keeps who the npc is (game_npc_def) across scenes,
    // and each scene places it again with where it stands and how it behaves there (game_npc_placement)
    // its entity id is the hash of its name, so it's the same in every scene
    static constexpr u32 GAME_NPC_MNGR_CAPACITY = 64;

    // called once a frame for the npc, NULL if it doesn't have one
    // it can despawn its own npc, or any other
    using game_npc_proc = void (*) (const entity_id id);

    // the names aren't copied, they have to outlive the npc
    struct game_npc_sprites {
        const cchar* cstr_left;
        const cchar* cstr_right;
        const cchar* cstr_walk_0;
        const cchar* cstr_walk_1;
        const cchar* cstr_walk_2;
        const cchar* cstr_walk_3;
        const cchar* cstr_walk_4;
        const cchar* cstr_walk_5;
        const cchar* cstr_walk_6;
        const cchar* cstr_walk_7;
    };

    // who the npc is, kept across scenes
    // the name isn't copied, it has to outlive the npc
    struct game_npc_def {
        const cchar*         cstr_name;
        game_npc_sprites     sprites;
    };

    // where the npc stands in the scene it's placed in, and how it behaves there
    struct game_npc_placement {
        game_npc_proc        proc;
        hnd_map              h_map;
        u32                  chunk_index;
        u32                  chunk_x;
        u32                  chunk_y;
        u32                  tile_roam_x; // the distance the character can roam from their spawn tile
        u32                  tile_roam_y;
        u32                  mask_category;
        u32                  mask_collides_with;
        fptr_phys_cllsn_proc cllsn_proc;  // what it does when connor talks to it depends on where it is
    };

    //--------------------------------------------------------------------
    // SCENES
    //--------------------------------------------------------------------
    // the game runs one scene at a time, each one is an engine scene that owns its entities and memory
    // a switch is requested, and applied over two frames:
    //
    //   the frame it's applied: the old scene updates one last time, then the engine transition is requested
    //   the next frame:         the engine has released the old scene, so the old scene exits,
    //                           the npcs that aren't kept are forgotten, and the new scene enters and updates
    //
    // the new scene enters a frame later so it can create entities with the same names as the old scene's,
    // like connor, which the engine only destroys at the start of the frame

    IFB_U32(game_scene_id_u32);
    enum game_scene_id_e {
        game_scene_id_e_none       = 0,
        game_scene_id_e_dev        = 1,
        game_scene_id_e_cliff_town = 2,
        game_scene_id_e_physics    = 3, // the physics stress test, from game > testing > physics
        game_scene_id_e_ui_test    = 4, // every in-game ui control, from game > testing > ui
        game_scene_id_e_intro      = 5, // the start of the game
        game_scene_id_e_empty      = 6, // where the intro's door goes, until there's a next scene
        game_scene_id_e_count      = 7
    };

    // a switch fades the screen to black, switches while it's black, then fades the new scene in
    //
    //   running   -> fade_out   a switch was requested, the old scene keeps running under the fade
    //   fade_out  -> switching  the screen is black, the engine transition is requested
    //   switching -> fade_in    the old scene is released and the new one enters
    //   fade_in   -> running    the new scene runs under the fade, after a beat of black
    //
    // connor's movement keys are locked, and presses are dropped, from the request until the fade in is done
    IFB_U32(game_scene_phase_u32);
    enum game_scene_phase_e {
        game_scene_phase_e_running   = 0, // the active scene updates, and a switch can be requested
        game_scene_phase_e_fade_out  = 1, // the old scene fades to black
        game_scene_phase_e_switching = 2, // the old scene is being released, the next one enters at the start of the next update
        game_scene_phase_e_fade_in   = 3  // the new scene fades in from black
    };

    static constexpr f32 GAME_SCENE_FADE_OUT_S  = 0.3f;
    static constexpr f32 GAME_SCENE_FADE_HOLD_S = 0.1f;        // black, before the fade in, it covers the new scene's first frames too
    static constexpr f32 GAME_SCENE_FADE_IN_S   = 0.3f;
    static constexpr f32 GAME_SCENE_FADE_MAX_DT = 1.0f / 30.0f; // a long frame, like the one that loads the map, doesn't skip the fade

    struct game_context;

    struct game_scene_procs {
        // the scene is bound, load its map, allocate its state with eng_scene_alloc, and spawn or place its entities and npcs
        void (*enter)             (game_context* ctx, const hnd_scene h_scene);
        void (*update_and_render) (game_context* ctx);
        // runs after the engine released the scene, so its entities, maps, and eng_scene_alloc memory are already gone
        // it clears what pointed into them, and releases anything the engine scene doesn't own
        void (*exit)              (game_context* ctx);
    };

    // the tile connor is placed on when a scene enters, like the door he came through
    struct game_scene_arrival {
        u32 chunk_index;
        u32 chunk_x;
        u32 chunk_y;
    };

    struct game_scene_state {
        void*                memory;          // the active scene's state, from eng_scene_alloc in its enter, NULL if it doesn't use it
        game_scene_id_u32    active;
        game_scene_id_u32    next;            // none when no switch is requested
        game_scene_phase_u32 phase;
        f32                  fade_s;          // how long the fade out or fade in has run
        hnd_scene            h_active;
        hnd_scene            h_next;          // created and transitioned to while switching
        game_scene_arrival   arrival;         // where connor goes in the next scene, if has_arrival
        bool                 has_arrival;     // false, and the next scene uses its own spawn
        u32                  npc_keep_count;  // the npcs that are remembered through the switch
        entity_id            npc_keep[GAME_NPC_MNGR_CAPACITY];
    };

    struct game_scene_sprite_frame {
       const cchar* sprite;
       f32          time_s;
    };

    //--------------------------------------------------------------------
    // SCENE TRIGGERS
    //--------------------------------------------------------------------
    // a tile, or one edge of a tile, that switches scenes when connor touches it, like a door
    // each one is an invisible trigger entity in the scene that spawned it, and is gone with it
    // a map can have as many as the table holds, each going to its own scene and arrival
    //
    // an arrival is never on a trigger, or connor walks straight back out
    static constexpr u32 GAME_SCENE_TRIGGER_CAPACITY = 32;

    // what part of the tile the trigger covers
    // an edge is a thin slab along that side of the tile, so connor touches it walking into a wall there,
    // into the edge of the map, or through a gap in a wall
    // in the map file, a row wall at (row, col) is the y_min side of tile (col, row),
    // and a column wall at (row, col) is the x_min side of tile (col, row)
    // physics pairs entities anywhere on the same map, so an edge between two chunks
    // triggers from either side
    IFB_U32(game_scene_trigger_side_u32);
    enum game_scene_trigger_side_e {
        game_scene_trigger_side_e_tile  = 0, // the whole tile, connor walks onto it
        game_scene_trigger_side_e_x_min = 1,
        game_scene_trigger_side_e_x_max = 2,
        game_scene_trigger_side_e_y_min = 3,
        game_scene_trigger_side_e_y_max = 4
    };

    // the name is the entity's tag, so it has to be unique in the scene, and fit in TAG_SIZE - 1 characters
    struct game_scene_trigger_def {
        const cchar*              cstr_name;
        hnd_map                   h_map;
        u32                       chunk_index;
        u32                       chunk_x;
        u32                       chunk_y;
        game_scene_trigger_side_e side;
        game_scene_id_e           target;
        const game_scene_arrival* arrival;  // NULL for the target scene's own spawn
    };

    //--------------------------------------------------------------------
    // PHYSICS TEST
    //--------------------------------------------------------------------
    // a walled arena full of quads that fly off in random directions and ricochet off of each other and the walls
    // the gui's physics test window changes the settings, and shows the readouts
    // the quads are respawned with the new count, size, and speeds when the window asks,
    // the restitution and mass apply to the quads right away

    static constexpr u32 GAME_PHYS_TEST_QUAD_CAPACITY = 1000;  // under the engine's entity capacity, with room for the walls
    static constexpr u32 GAME_PHYS_TEST_ARENA_COLS    = 32;    // tiles, the outer ring is the walls
    static constexpr u32 GAME_PHYS_TEST_ARENA_ROWS    = 20;

    struct game_phys_test_settings {
        u32  quad_count;
        f32  quad_size;      // world units, a tile is 0.2
        f32  speed_min;      // world units per second
        f32  speed_max;
        f32  restitution;    // 1 bounces forever, 0 stops dead
        f32  mass_min;       // each quad gets a mass between these
        f32  mass_max;
        bool is_respawn_requested;
    };

    // filled in by the scene every frame
    struct game_phys_test_readout {
        u32 quad_count;         // the quads that actually spawned
        u32 quad_count_moving;  // the ones with any speed left
        f32 speed_avg;
        f32 speed_max;
        f32 kinetic_energy;     // sum of half m v squared, it stays flat with perfect bounces
        f32 kinetic_energy_start;
        u32 escaped_count;      // quads that got outside of the walls
    };

    struct game_phys_test {
        game_phys_test_settings settings;
        game_phys_test_readout  readout;
    };

    struct game_pause_menu {
        u32  screen_width;
        u32  screen_height;
        rect row;
        rect panel;
    };

    // the global arena holds what lasts the whole game
    // the player rig and map are the active scene's, NULL when it doesn't have one
    // phys_test is the physics test scene's, NULL when it isn't the active scene
    struct game_context {
        hnd_arena        global_arena;
        game_scene_state scene;
        game_pause_menu  pause_menu;
        game_player_rig* player_rig;
        game_map*        map;
        game_phys_test*  phys_test;
        game_npc_mngr*   npc_mngr;
        game_sprites*    sprites;
        game_audio*      audio;
        const font*      fnt;   // the ui font, NULL if it didn't load
        game_dialog*     dialog;
        vec3             camera_focus;  // where the engine camera is framed, it outlives the scenes like the camera does
        bool             talk_was_down;
        bool             is_action_pressed; // e was pressed this pass, and nothing has used it yet
        bool             is_esc_pressed;
        bool             is_paused;
    } static * _game_ctx;

    IFB_GAME game_context* game_context_create_and_init      (void);
    IFB_GAME void          game_context_update_and_render    (game_context* ctx);

    IFB_GAME void          game_audio_set_music            (game_context* ctx, const cchar* sound_name);
    IFB_GAME void          game_audio_play_music           (game_context* ctx);
    IFB_GAME void          game_audio_pause_music          (game_context* ctx);
    IFB_GAME void          game_audio_fade_out_music       (game_context* ctx);
    IFB_GAME void          game_audio_play_sfx             (game_context* ctx, const cchar* sound_name);
    IFB_GAME void          game_audio_update               (game_context* ctx);

    IFB_GAME game_dialog*  game_dialog_create     (const hnd_arena h_arena, const font* fnt);
    IFB_GAME void          game_dialog_reset      (void);
    IFB_GAME bool          game_dialog_open       (const cchar* text, const u32 text_len);
    IFB_GAME bool          game_dialog_is_open    (void);
    IFB_GAME void          game_dialog_advance    (void);
    IFB_GAME void          game_dialog_update     (game_context* ctx);
    IFB_GAME void          game_dialog_render     (void);
    IFB_GAME void          game_dialog_get_layout (rect& box, rect& text_area);

    // scenes
    IFB_GAME void               game_scene_init                 (game_context* ctx, const game_scene_id_e first);
    IFB_GAME void               game_scene_apply_pending_switch (game_context* ctx); // first thing each pass, before the scene's state is read
    IFB_GAME void               game_scene_update_and_render    (game_context* ctx);
    IFB_GAME bool               game_scene_request              (const game_scene_id_e id, const game_scene_arrival* arrival = NULL, const entity_id* npc_keep = NULL, const u32 npc_keep_count = 0);
    IFB_GAME bool               game_scene_is_switching         (void);
    IFB_GAME void               game_scene_render_fade          (void);
    IFB_GAME game_scene_arrival game_scene_get_arrival          (const game_scene_arrival& spawn);

    IFB_GAME bool
    game_scene_place_wall(
        const hnd_map                h_map,
        const u32                    row,
        const u32                    col,
        const map_wall_orientation_e orientation,
        const cchar*                 atlas_name_cstr,
        const cchar*                 sprite_name_cstr
    );

    IFB_GAME entity_id
    game_scene_spawn_quad_entity(
        const hnd_map h_map,
        const f32     col,
        const f32     row,
        const f32     cols,
        const f32     height,
        const cchar*  entity_name_cstr,
        const cchar*  atlas_name_cstr, 
        const cchar*  sprite_name_cstr
    );

    // the sprite names go row by row, count_rows * count_cols of them
    // for a [rows][cols] table, pass &table[0][0]
    IFB_GAME bool
    game_scene_place_floor_grid(
        const hnd_map h_map,
        const u32     count_rows,
        const u32     count_cols,
        const cchar*  atlas_name_cstr,
        const cchar** sprite_name_cstr_array
    );

    IFB_GAME bool
    game_scene_place_wall_span_row(
        const hnd_map h_map,
        const u32     row,
        const u32     col_start,
        const u32     col_count,
        const cchar*  atlas_name_cstr,
        const cchar** sprite_name_cstr_array
    );

    IFB_GAME bool
    game_scene_place_wall_span_col(
        const hnd_map h_map,
        const u32     row_start,
        const u32     row_count,
        const u32     col,
        const cchar*  atlas_name_cstr,
        const cchar** sprite_name_cstr_array
    );
    
    // scene triggers
    IFB_GAME void          game_scene_trigger_reset     (void);
    IFB_GAME entity_id     game_scene_trigger_spawn     (const game_scene_trigger_def& def);

    // the intro: the start of the game, empty for now
    IFB_GAME void          game_scene_intro_enter             (game_context* ctx, const hnd_scene h_scene);
    IFB_GAME void          game_scene_intro_update_and_render (game_context* ctx);
    IFB_GAME void          game_scene_intro_exit              (game_context* ctx);

    // the empty scene: nothing, it stands in for a scene that doesn't exist yet
    IFB_GAME void          game_scene_empty_enter             (game_context* ctx, const hnd_scene h_scene);
    IFB_GAME void          game_scene_empty_update_and_render (game_context* ctx);
    IFB_GAME void          game_scene_empty_exit              (game_context* ctx);

    // the dev scene: the dev map, the player rig, the boxes, and rose
    IFB_GAME void          game_scene_dev_enter              (game_context* ctx, const hnd_scene h_scene);
    IFB_GAME void          game_scene_dev_update_and_render  (game_context* ctx);
    IFB_GAME void          game_scene_dev_exit               (game_context* ctx);

    // cliff town: the cliff town map, the player rig, and the trigger back to the dev map
    IFB_GAME void          game_scene_cliff_town_enter             (game_context* ctx, const hnd_scene h_scene);
    IFB_GAME void          game_scene_cliff_town_update_and_render (game_context* ctx);
    IFB_GAME void          game_scene_cliff_town_exit              (game_context* ctx);

    // the physics test: a walled arena of quads ricocheting off of each other
    IFB_GAME void          game_scene_physics_enter              (game_context* ctx, const hnd_scene h_scene);
    IFB_GAME void          game_scene_physics_update_and_render  (game_context* ctx);
    IFB_GAME void          game_scene_physics_exit               (game_context* ctx);

    // the ui test: one of every in-game ui control, wired to a preview so it's clear they work
    IFB_GAME void          game_scene_ui_test_enter              (game_context* ctx, const hnd_scene h_scene);
    IFB_GAME void          game_scene_ui_test_update_and_render  (game_context* ctx);
    IFB_GAME void          game_scene_ui_test_exit               (game_context* ctx);

    IFB_GAME void          game_player_rig_validate          (game_player_rig* player_rig);
    IFB_GAME void          game_player_rig_init              (game_player_rig* player_rig, const bool has_jig, const bool has_connor);
    IFB_GAME bool          game_player_rig_place             (game_player_rig* player_rig, const hnd_map h_map, const u32 chunk_index, const u32 chunk_x, const u32 chunk_y);
    IFB_GAME void          game_player_rig_update_and_render (game_player_rig* player_rig);
    IFB_GAME void          game_player_rig_update_camera     (game_player_rig* player_rig, vec3& camera_focus);
    IFB_GAME void          game_player_rig_input_lock        (game_player_rig* player_rig);
    IFB_GAME void          game_player_rig_input_unlock      (game_player_rig* player_rig);

    IFB_GAME void          game_connor_init              (game_connor* connor);
    IFB_GAME bool          game_connor_spawn             (game_connor* connor, const cmpnt_map_coords& map_coords);
    IFB_GAME void          game_connor_update_and_render (game_connor* connor, const bool is_input_locked, const f32 dt_s);
    IFB_GAME void          game_connor_walk_to           (game_connor* connor, const cmpnt_map_coords& map_coords, const u32 speed);

    IFB_GAME void          game_jig_init                        (game_jig* jig);
    IFB_GAME bool          game_jig_spawn                       (game_jig* jig, const cmpnt_map_coords& map_coords);
    IFB_GAME void          game_jig_update_and_render           (game_jig* jig, const cmpnt_position& pos_connor_curr, const cmpnt_position& pos_connor_prev, const f32 dt_s);
    IFB_GAME void          game_jig_set_following               (game_jig* jig, const bool following);
    IFB_GAME void          game_jig_set_facing                  (game_jig* jig, const bool facing); 
    IFB_GAME void          game_jig_execute_maneuver_zoomies    (game_jig* jig, const u32 count, const u32 speed);
    IFB_GAME void          game_jig_execute_maneuver_somersault (game_jig* jig, const u32 count, const u32 speed, const f32 radius);
    IFB_GAME void          game_jig_execute_maneuver_navigate   (game_jig* jig, const cmpnt_map_coords& map_coords, const u32 speed);
    IFB_GAME bool          game_jig_is_executing_maneuver       (game_jig* jig);

    IFB_GAME entity_id
    game_entity_spawn_static_sprite(
        const cchar*  entity_name_cstr,
        const cchar*  atlas_name_cstr, 
        const cchar*  sprite_name_cstr,
        const hnd_map h_map,
        const u32     chunk_index,
        const u32     chunk_x,
        const u32     chunk_y
    );

    IFB_GAME entity_id
    game_entity_spawn_static_core_sprite(
        const cchar*  entity_name_cstr,
        const cchar*  sprite_name_cstr,
        const hnd_map h_map,
        const u32     chunk_index,
        const u32     chunk_x,
        const u32     chunk_y
    );

    IFB_GAME entity_id
    game_entity_spawn_core_npc_sprite(
        const cchar*  entity_name_cstr,
        const cchar*  sprite_name_cstr,
        const hnd_map h_map,
        const u32     chunk_index,
        const u32     chunk_x,
        const u32     chunk_y
    );

    // the collision rect connor and the npcs share, sized to their quad
    IFB_GAME cmpnt_bounds
    game_entity_character_bounds(
        const f32 quad_width
    );

    IFB_GAME bool
    game_entity_spawn_block(
        game_block_entity&           block,
        const game_block_entity_def& def,
        const cchar*                 atlas_name_cstr,
        const hnd_map                h_map
    ); 

    IFB_GAME void game_map_update_and_render        (game_map* map);


    // the manager lives on the game context's arena
    IFB_GAME game_npc_mngr* game_npc_mngr_create              (const hnd_arena h_arena);
    IFB_GAME void           game_npc_mngr_update_and_render   (void);
    IFB_GAME void           game_npc_mngr_reset_all_except    (const entity_id* keep, const u32 keep_count);
    IFB_GAME entity_id      game_npc_spawn                    (const game_npc_def& def, const game_npc_placement& at);
    IFB_GAME bool           game_npc_despawn                  (const entity_id id);
    IFB_GAME bool           game_npc_is_placed                (const entity_id id);
    IFB_GAME bool           game_npc_talk_to                  (const entity_id id, const entity_id other_id);


    IFB_GAME void           game_pause_menu (game_context* ctx);
};

#endif //IFB_GAME_HPP
