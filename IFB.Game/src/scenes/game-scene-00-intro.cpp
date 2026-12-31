#pragma once

#include "ifb-engine.hpp"
#include "ifb-game.hpp"
#include "ifb.hpp"

#include "game-player-rig.cpp"
#include <cassert>
#include <math.h>
#include <stdio.h>

namespace ifb {

    // connor's studio apartment, in tiles
    static constexpr u32 GAME_SCENE_INTRO_ROOM_ROWS   = 4;
    static constexpr u32 GAME_SCENE_INTRO_ROOM_COLS   = 5;
    static constexpr f32 GAME_SCENE_INTRO_WALL_HEIGHT = 2.0f;

    // the door is on the left wall
    static constexpr u32 GAME_SCENE_INTRO_DOOR_ROW    = 2;

    // the room and everything in it has its own atlas, it's only loaded while the scene is active
    // connor and jig are drawn from CORE-SPRITES
    // the art is a placeholder, so its names end in AI-TMP
    static const cchar* GAME_SCENE_INTRO_ATLAS = "INTRO-SPRITES";

    // the room's sprites, laid out like the room from above, the back wall is at the top and the camera is at the bottom
    // the floor is one picture cut into tiles, since the rug and the planks run across them
    static const cchar* GAME_SCENE_INTRO_FLOOR_SPRITES[GAME_SCENE_INTRO_ROOM_ROWS][GAME_SCENE_INTRO_ROOM_COLS] = {
        { "INTRO-FLOOR-0-0-AI-TMP", "INTRO-FLOOR-0-1-AI-TMP", "INTRO-FLOOR-0-2-AI-TMP", "INTRO-FLOOR-0-3-AI-TMP", "INTRO-FLOOR-0-4-AI-TMP" },
        { "INTRO-FLOOR-1-0-AI-TMP", "INTRO-FLOOR-1-1-AI-TMP", "INTRO-FLOOR-1-2-AI-TMP", "INTRO-FLOOR-1-3-AI-TMP", "INTRO-FLOOR-1-4-AI-TMP" },
        { "INTRO-FLOOR-2-0-AI-TMP", "INTRO-FLOOR-2-1-AI-TMP", "INTRO-FLOOR-2-2-AI-TMP", "INTRO-FLOOR-2-3-AI-TMP", "INTRO-FLOOR-2-4-AI-TMP" },
        { "INTRO-FLOOR-3-0-AI-TMP", "INTRO-FLOOR-3-1-AI-TMP", "INTRO-FLOOR-3-2-AI-TMP", "INTRO-FLOOR-3-3-AI-TMP", "INTRO-FLOOR-3-4-AI-TMP" }
    };

    // left to right, the window is over the bed, across 2 tiles
    static const cchar* GAME_SCENE_INTRO_WALL_BACK_SPRITES[GAME_SCENE_INTRO_ROOM_COLS] = {
        "INTRO-WALL-BACK-AI-TMP",
        "INTRO-WALL-BACK-AI-TMP",
        "INTRO-WALL-BACK-AI-TMP",
        "INTRO-WALL-WINDOW-LEFT-AI-TMP",
        "INTRO-WALL-WINDOW-RIGHT-AI-TMP"
    };

    // back to front, the door is on GAME_SCENE_INTRO_DOOR_ROW
    static const cchar* GAME_SCENE_INTRO_WALL_LEFT_SPRITES[GAME_SCENE_INTRO_ROOM_ROWS] = {
        "INTRO-WALL-LEFT-AI-TMP",
        "INTRO-WALL-LEFT-AI-TMP",
        "INTRO-WALL-DOOR-AI-TMP",
        "INTRO-WALL-LEFT-AI-TMP"
    };
    static const cchar* GAME_SCENE_INTRO_WALL_RIGHT_SPRITES[GAME_SCENE_INTRO_ROOM_ROWS] = {
        "INTRO-WALL-RIGHT-AI-TMP",
        "INTRO-WALL-RIGHT-AI-TMP",
        "INTRO-WALL-RIGHT-AI-TMP",
        "INTRO-WALL-RIGHT-AI-TMP"
    };

    // the art is drawn at this many pixels to a tile
    static constexpr f32 GAME_SCENE_INTRO_TILE_PX = 64.0f;

    // connor starts in the center of the room
    static constexpr u32 GAME_SCENE_INTRO_SPAWN_CHUNK = 0;
    static constexpr u32 GAME_SCENE_INTRO_SPAWN_X     = 2;
    static constexpr u32 GAME_SCENE_INTRO_SPAWN_Y     = 2;

    static constexpr f32 GAME_SCENE_PHASE_START_TIME_S = 3.0f;

    // where the door goes once jig is following connor
    // TODO: there isn't a next scene yet
    static constexpr game_scene_id_e GAME_SCENE_INTRO_NEXT_SCENE = game_scene_id_e_empty;

    // the door swings into the room, on its own quad in front of the doorway
    // the frames are drawn in perspective for this spot, in tiles, so they don't line up anywhere else
    static constexpr f32 GAME_SCENE_INTRO_DOOR_QUAD_COL    = 0.5f;
    static constexpr f32 GAME_SCENE_INTRO_DOOR_QUAD_ROW    = 3.1f;
    static constexpr f32 GAME_SCENE_INTRO_DOOR_QUAD_WIDTH  = 1.0f;
    static constexpr f32 GAME_SCENE_INTRO_DOOR_QUAD_HEIGHT = 1.5f;
    static constexpr f32 GAME_SCENE_INTRO_DOOR_FRAME_S     = 0.06f;

    // frame 0 is closed, that one is just the wall's sprite, and the last frame is all the way open
    static constexpr u32 GAME_SCENE_INTRO_DOOR_FRAME_CLOSED = 0;
    static constexpr u32 GAME_SCENE_INTRO_DOOR_FRAME_OPEN   = 6;
    static const cchar* GAME_SCENE_INTRO_DOOR_SPRITES[GAME_SCENE_INTRO_DOOR_FRAME_OPEN] = {
        "INTRO-DOOR-SWING-0-AI-TMP",
        "INTRO-DOOR-SWING-1-AI-TMP",
        "INTRO-DOOR-SWING-2-AI-TMP",
        "INTRO-DOOR-SWING-3-AI-TMP",
        "INTRO-DOOR-SWING-4-AI-TMP",
        "INTRO-DOOR-SWING-5-AI-TMP"
    };

    // connor appears against the wall, where the open door hides all of him, and walks to the center of the room
    static constexpr f32 GAME_SCENE_INTRO_ENTER_PAUSE_S     = 0.35f; // the door stays open this long before he appears
    static constexpr f32 GAME_SCENE_INTRO_ENTER_COL         = 0.37f;
    static constexpr f32 GAME_SCENE_INTRO_ENTER_ROW         = 2.5f;
    static constexpr f32 GAME_SCENE_INTRO_ENTER_COL_CLEAR   = 1.5f;  // he's out of the door's way, so it closes behind him
    static constexpr f32 GAME_SCENE_INTRO_ENTER_COL_COAST   = 2.17f; // he stops pushing here, and slows to a stop near 2.5
    static constexpr f32 GAME_SCENE_INTRO_ENTER_WALK_FORCE  = 2.75f; // about 1.5 tiles a second, the player walks with 10

    enum game_scene_intro_block_e {
        game_scene_intro_block_e_desk  = 0,
        game_scene_intro_block_e_bed   = 1,
        game_scene_intro_block_e_chair = 2,
        game_scene_intro_block_e_count = 3
    };

    IFB_U32(game_scene_intro_phase_u32)
    enum game_scene_intro_phase_e {
        game_scene_intro_phase_e_free_play           = 0, // the player can freely move about 
        game_scene_intro_phase_e_start               = 1, // the empty room fades in 
        game_scene_intro_phase_e_connor_enters       = 2,
        game_scene_intro_phase_e_connor_talks        = 3,
        game_scene_intro_phase_e_door_knock          = 4,
        game_scene_intro_phase_e_connor_hears_knock  = 5,
        game_scene_intro_phase_e_connor_answers_door = 6,
        game_scene_intro_phase_e_connor_carries_box  = 7,
        game_scene_intro_phase_e_connor_reads_letter = 8,
        game_scene_intro_phase_e_box_bounces         = 9,
        game_scene_intro_phase_e_jig_enters          = 10,
        game_scene_intro_phase_e_jig_zoomies         = 11,
        game_scene_intro_phase_e_jig_dialog          = 12
    };

    static const game_block_entity_def GAME_SCENE_INTRO_BLOCKS[game_scene_intro_block_e_count] = {
        { "INTRO-DESK",  "INTRO-DESK-SOLID",  "INTRO-DESK-AI-TMP",  0.08f, 100.0f / GAME_SCENE_INTRO_TILE_PX, 0.00f, 0.62f, 82.0f / GAME_SCENE_INTRO_TILE_PX },
        { "INTRO-BED",   "INTRO-BED-SOLID",   "INTRO-BED-AI-TMP",   2.98f, 128.0f / GAME_SCENE_INTRO_TILE_PX, 0.00f, 0.95f, 58.0f / GAME_SCENE_INTRO_TILE_PX },
        { "INTRO-CHAIR", "INTRO-CHAIR-SOLID", "INTRO-CHAIR-AI-TMP", 0.31f,  40.0f / GAME_SCENE_INTRO_TILE_PX, 0.62f, 1.12f, 58.0f / GAME_SCENE_INTRO_TILE_PX }
    };

    // what connor says once he's inside, the dialog doesn't copy it, so it has to stay around
    static constexpr cchar GAME_SCENE_INTRO_CONNOR_TEXT[] = "What a day...time to get on with finding a job. I wish grandpa could have seen me graduate.";

    // what he says when he hears the knock
    static constexpr cchar GAME_SCENE_INTRO_KNOCK_TEXT[] = "Who could that be?";

    // the letter that comes with the box
    // a page is 2 lines, so the lines are broken by hand, and an empty line fills up a page
    // up to 58 characters fit on a line in the default window, a longer one wraps and shifts the pages after it
    static constexpr cchar GAME_SCENE_INTRO_LETTER_TEXT[] =
        "It's from my grandpa....and there's a letter.\n"
        "\n"
        "'Dear Connor. If you're reading this, it means I've been\n"
        "called home.\n"
        "I'm sorry we haven't spoken much these past few years, but\n"
        "I understand.\n"
        "You're a busy and responsible young man. I know you're\n"
        "going to succeed at anything you put your mind to.\n"
        "But here's the thing about life- it flies by.\n"
        "\n"
        "You may have graduated, but you still have a few lessons\n"
        "to learn.\n"
        "Inside you'll find something to help you along the way.\n"
        "Sincerely, Liam, your grandfather'";

    // the quiet between connor's first dialog closing and the knock
    static constexpr f32 GAME_SCENE_INTRO_KNOCK_PAUSE_S = 1.0f;

    // how long the 3 knocks last, connor talks after
    static constexpr f32 GAME_SCENE_INTRO_KNOCK_S = 0.7f;

    // how close connor has to be to answer the door, in tiles, from the wall and from the middle of the doorway
    static constexpr f32 GAME_SCENE_INTRO_ANSWER_COLS = 1.0f;
    static constexpr f32 GAME_SCENE_INTRO_ANSWER_ROWS = 0.75f;

    // connor picks up the box behind the open door, carries it to the center of the room, and sets it down
    // the box frames are 96 pixels square, with the floor along the bottom edge
    static constexpr f32 GAME_SCENE_INTRO_BOX_QUAD_SIZE  = 1.5f;
    static constexpr f32 GAME_SCENE_INTRO_BOX_COL        = 2.5f;  // where it's set down
    static constexpr f32 GAME_SCENE_INTRO_BOX_ROW        = 2.6f;  // in front of connor, so it's drawn over him
    static constexpr f32 GAME_SCENE_INTRO_BOX_ARM_COLS   = 0.5f;  // how far ahead of him he holds it
    static constexpr f32 GAME_SCENE_INTRO_BOX_LIFT       = 0.14f; // how high he holds it
    static constexpr f32 GAME_SCENE_INTRO_BOX_PICK_UP_S  = 0.8f;  // how long he's behind the door once it's open
    static constexpr f32 GAME_SCENE_INTRO_BOX_SET_DOWN_S = 0.3f;

    // the open box is solid in free play, as wide as its flaps and as tall as its sides, back from its front edge
    static constexpr f32 GAME_SCENE_INTRO_BOX_SOLID_COLS   = 81.0f / GAME_SCENE_INTRO_TILE_PX;
    static constexpr f32 GAME_SCENE_INTRO_BOX_SOLID_HEIGHT = 44.0f / GAME_SCENE_INTRO_TILE_PX;
    static constexpr f32 GAME_SCENE_INTRO_BOX_SOLID_ROWS   = 0.6f;

    // how fast connor walks on his own, in tiles a second, and how close to a spot is close enough, in tiles
    static constexpr f32 GAME_SCENE_INTRO_WALK_SPEED  = 1.5f;
    static constexpr f32 GAME_SCENE_INTRO_CARRY_SPEED = 1.2f;
    static constexpr f32 GAME_SCENE_INTRO_WALK_ARRIVE = 0.04f;

    // the music stops when connor is done with the letter, and it's quiet this long before the box moves
    static constexpr f32 GAME_SCENE_INTRO_BOUNCE_PAUSE_S = 1.0f;

    // the box startles connor when it starts to move, and he jumps back from it
    // he lands clear of the lid, which reaches column 1.78 when it bursts open, he's drawn 0.32 to each side
    static constexpr f32 GAME_SCENE_INTRO_HOP_DELAY_S = 0.1f;  // how long he takes to notice
    static constexpr f32 GAME_SCENE_INTRO_HOP_S       = 0.3f;
    static constexpr f32 GAME_SCENE_INTRO_HOP_HEIGHT  = 0.3f;  // in tiles
    static constexpr f32 GAME_SCENE_INTRO_HOP_COL     = 1.35f; // where he lands


    // what the box looks like when it's still
    static const cchar* GAME_SCENE_INTRO_BOX_SPRITE_IDLE = "INTRO-PRESENT-IDLE-AI-TMP";

    // the sounds are timed to these frames, a shake is 2 loops of its animation
    static constexpr u32 GAME_SCENE_INTRO_BOX_FRAME_COUNT = 8;
    static const game_scene_sprite_frame GAME_SCENE_INTRO_BOX_SHAKE[GAME_SCENE_INTRO_BOX_FRAME_COUNT] = {
        { "INTRO-PRESENT-SHAKE-0-AI-TMP", 0.05f },
        { "INTRO-PRESENT-SHAKE-1-AI-TMP", 0.05f },
        { "INTRO-PRESENT-SHAKE-2-AI-TMP", 0.05f },
        { "INTRO-PRESENT-SHAKE-3-AI-TMP", 0.05f },
        { "INTRO-PRESENT-SHAKE-0-AI-TMP", 0.05f },
        { "INTRO-PRESENT-SHAKE-1-AI-TMP", 0.05f },
        { "INTRO-PRESENT-SHAKE-2-AI-TMP", 0.05f },
        { "INTRO-PRESENT-SHAKE-3-AI-TMP", 0.05f }
    };
    static const game_scene_sprite_frame GAME_SCENE_INTRO_BOX_JUMP[GAME_SCENE_INTRO_BOX_FRAME_COUNT] = {
        { "INTRO-PRESENT-JUMP-0-AI-TMP", 0.08f },
        { "INTRO-PRESENT-JUMP-1-AI-TMP", 0.11f },
        { "INTRO-PRESENT-JUMP-2-AI-TMP", 0.05f },
        { "INTRO-PRESENT-JUMP-3-AI-TMP", 0.06f },
        { "INTRO-PRESENT-JUMP-4-AI-TMP", 0.11f },
        { "INTRO-PRESENT-JUMP-5-AI-TMP", 0.06f },
        { "INTRO-PRESENT-JUMP-6-AI-TMP", 0.09f },
        { "INTRO-PRESENT-JUMP-7-AI-TMP", 0.08f }
    };

    // everything the box does before it bursts open, in order
    struct game_scene_intro_box_move {
        const game_scene_sprite_frame* frames;
        const cchar*                   sound;
        f32                            rest_s; // how long it's still for after
    };
    static constexpr u32 GAME_SCENE_INTRO_BOX_MOVE_COUNT = 6;
    static const game_scene_intro_box_move GAME_SCENE_INTRO_BOX_MOVES[GAME_SCENE_INTRO_BOX_MOVE_COUNT] = {
        { GAME_SCENE_INTRO_BOX_SHAKE, "JIG-SHAKE-AI-TMP",  0.35f },
        { GAME_SCENE_INTRO_BOX_SHAKE, "JIG-SHAKE-AI-TMP",  0.35f },
        { GAME_SCENE_INTRO_BOX_JUMP,  "JIG-JUMP-1-AI-TMP", 0.10f },
        { GAME_SCENE_INTRO_BOX_JUMP,  "JIG-JUMP-2-AI-TMP", 0.10f },
        { GAME_SCENE_INTRO_BOX_JUMP,  "JIG-JUMP-3-AI-TMP", 0.35f },
        { GAME_SCENE_INTRO_BOX_SHAKE, "JIG-SHAKE-AI-TMP",  0.00f }
    };

    // the box bursts open, and jig pops out as the lid flies off
    // he hovers over it until the burst's sound is over, then he's off
    static constexpr f32 GAME_SCENE_INTRO_BURST_LID_S     = 0.06f;
    static constexpr f32 GAME_SCENE_INTRO_BURST_OPEN_S    = 0.17f;
    static constexpr f32 GAME_SCENE_INTRO_BURST_S         = 0.9f;
    static constexpr f32 GAME_SCENE_INTRO_JIG_ROW         = 2.55f; // between connor and the front of the box
    static constexpr f32 GAME_SCENE_INTRO_JIG_START       = 0.4f;  // how high he starts and hovers, in tiles
    static constexpr f32 GAME_SCENE_INTRO_JIG_HOVER       = 1.35f;
    static constexpr f32 GAME_SCENE_INTRO_JIG_POP_SPEED   = 0.8f;  // units a second

    // the zoom sounds are timed for this speed, in tiles a second
    static constexpr u32 GAME_SCENE_INTRO_ZOOMIES_COUNT = 9;
    static constexpr u32 GAME_SCENE_INTRO_ZOOMIES_SPEED = 20;

    // jig sounds different each time he goes by
    static constexpr u32 GAME_SCENE_INTRO_ZOOM_SOUND_COUNT = 3;
    static const cchar* GAME_SCENE_INTRO_ZOOM_SOUNDS[GAME_SCENE_INTRO_ZOOM_SOUND_COUNT] = {
        "JIG-ZOOM-1-AI-TMP",
        "JIG-ZOOM-2-AI-TMP",
        "JIG-ZOOM-3-AI-TMP"
    };

    // the explosion is sparks, and bigger bits that fall back down, in the colors of jig's trail
    enum game_scene_intro_burst_e {
        game_scene_intro_burst_e_sparks    = 0,
        game_scene_intro_burst_e_bits      = 1,
        game_scene_intro_burst_e_count     = 2
    };

    struct game_scene_intro_burst {
        entity_id            id;
        hnd_particle_emitter h_emitter;
    };

    // the steps of carrying the box in, in order
    IFB_U32(game_scene_intro_carry_u32)
    enum game_scene_intro_carry_e {
        game_scene_intro_carry_e_doorway  = 0,
        game_scene_intro_carry_e_pick_up  = 1,
        game_scene_intro_carry_e_carry    = 2,
        game_scene_intro_carry_e_set_down = 3
    };

    struct game_scene_intro_box {
        entity_id id;
        bool      is_visible;
    };

    // the steps of connor's entrance, in order
    IFB_U32(game_scene_intro_step_u32)
    enum game_scene_intro_step_e {
        game_scene_intro_step_e_open_door = 0,
        game_scene_intro_step_e_walk      = 1,
        game_scene_intro_step_e_stop      = 2
    };

    struct game_scene_intro_door {
        entity_id id;
        u32       frame;   // closed, open, or in between
        f32       timer_s; // since the last frame change
        bool      is_open; // the way it's swinging, or has swung
    };

    struct game_scene_intro {
        hnd_scene                  h_scene;
        game_player_rig            rig;
        game_map                   map;
        game_scene_intro_phase_u32 phase;
        game_scene_intro_step_u32  enter_step;    // only used in connor_enters
        game_scene_intro_carry_u32 carry_step;    // only used in connor_carries_box
        f32                        carry_timer_s; // the time spent in the carry step
        f32                        phase_timer_s;
        f32                        dt_s;
        game_scene_intro_door      door;
        game_scene_intro_box       box;
        u32                        box_move;      // only used in box_bounces, the move it's on, or the count before the first
        f32                        box_timer_s;   // the time spent in the move
        f32                        hop_timer_s;   // only used in box_bounces, the time since the box started to move
        cmpnt_position             hop_pos_start; // where connor jumped from
        cmpnt_position             hop_pos_end;
        u32                        zoomies_accum; // only used in jig_zoomies, how many passes have had their sound
        bool                       opened_dialog; // only used in jig_dialog, his line only opens once
        bool                       is_leaving;    // only used in free_play, connor is on his way out the door
        game_scene_intro_burst     bursts[game_scene_intro_burst_e_count];
        game_block_entity          blocks[game_scene_intro_block_e_count];
    };

    // the scene's memory is gone by the time it exits, so what exit needs can't be in it
    // the grid is the engine's, so it's put back, and the atlas is unloaded
    static bool             _scene_intro_was_grid_visible;
    static hnd_sprite_atlas _scene_intro_h_atlas;

    inline game_scene_intro* game_scene_intro_get_memory            (game_context* ctx);
    inline void              game_scene_intro_build_room            (game_map* map);
    inline void              game_scene_intro_box_place             (game_scene_intro_box* box, const hnd_map h_map, const f32 col, const f32 row, const f32 lift);
    inline bool              game_scene_intro_walk_connor           (const game_scene_intro* intro, const f32 col, const f32 row, const f32 tiles_per_s);
    inline bool              game_scene_intro_door_spawn            (game_scene_intro_door* door, const hnd_map h_map);
    inline void              game_scene_intro_door_update           (game_scene_intro_door* door, const hnd_map h_map, const f32 dt_s);
    inline bool              game_scene_intro_did_use_door          (game_context* ctx);
    inline void              game_scene_intro_open_dialog           (const cchar* text, const u32 text_size);
    inline void              game_scene_intro_phase_execute         (game_context* ctx);
    inline void              game_scene_intro_phase_0_free_play     (game_context* ctx);
    inline void              game_scene_intro_phase_1_start         (game_context* ctx);
    inline void              game_scene_intro_phase_2_connor_enters (game_context* ctx);
    inline void              game_scene_intro_phase_3_connor_talks  (game_context* ctx);
    inline void              game_scene_intro_phase_4_door_knock    (game_context* ctx);
    inline void              game_scene_intro_phase_5_hears_knock   (game_context* ctx);
    inline void              game_scene_intro_phase_6_answers_door  (game_context* ctx);
    inline void              game_scene_intro_phase_7_carries_box   (game_context* ctx);
    inline void              game_scene_intro_phase_8_reads_letter  (game_context* ctx);
    inline void              game_scene_intro_phase_9_box_bounces   (game_context* ctx);
    inline void              game_scene_intro_phase_10_jig_enters   (game_context* ctx);
    inline void              game_scene_intro_phase_11_jig_zoomies  (game_context* ctx);
    inline void              game_scene_intro_phase_12_jig_dialog   (game_context* ctx);
    inline void              game_scene_intro_connor_hop_start      (game_scene_intro* intro);
    inline void              game_scene_intro_connor_hop_update     (game_scene_intro* intro);
    inline bool              game_scene_intro_box_spawn_solid       (const hnd_map h_map);
    inline void              game_scene_intro_box_start_move        (game_scene_intro* intro, const u32 move);
    inline void              game_scene_intro_box_set_sprite        (game_scene_intro_box* box, const cchar* sprite);
    inline bool              game_scene_intro_burst_create          (game_scene_intro* intro);
    inline void              game_scene_intro_burst_start           (game_scene_intro* intro);
    inline void              game_scene_intro_jig_pop_out           (game_scene_intro* intro);
    inline void              game_scene_intro_play_sound            (const cchar* sound);

    IFB_GAME void
    game_scene_intro_enter(
        game_context*   ctx,
        const hnd_scene h_scene) {

        assert(ctx);
        assert(h_scene != INVALID_HANDLE);
        
        ctx->scene.memory = eng_scene_alloc(h_scene, sizeof(game_scene_intro));
        auto intro = (game_scene_intro*)ctx->scene.memory;
        assert(intro != NULL);

        intro->h_scene  = h_scene;
        intro->phase    = game_scene_intro_phase_e_start; 
        intro->phase_timer_s = 0.0f; // scene memory isn't cleared
        intro->enter_step    = game_scene_intro_step_e_open_door;
        intro->carry_step    = game_scene_intro_carry_e_doorway;
        intro->carry_timer_s = 0.0f;
        intro->box_move      = GAME_SCENE_INTRO_BOX_MOVE_COUNT;
        intro->box_timer_s   = 0.0f;
        intro->hop_timer_s   = 0.0f;
        intro->zoomies_accum = 0;
        intro->opened_dialog = false;
        intro->is_leaving    = false;
        ctx->player_rig = &intro->rig;
        ctx->map        = &intro->map;

        _scene_intro_was_grid_visible = eng_renderer_is_grid_visible();
        eng_renderer_set_grid_visible(false);

        // the sprites are looked up as everything is placed, so the atlas has to be loaded first
        _scene_intro_h_atlas = eng_sprite_atlas_load(GAME_SCENE_INTRO_ATLAS);
        assert(_scene_intro_h_atlas != INVALID_HANDLE);

        // the map goes first, everything else is placed on it
        game_scene_intro_build_room(&intro->map);

        bool did_spawn = true;
        for (u32 i_block = 0; i_block < game_scene_intro_block_e_count; ++i_block) {
            did_spawn &= game_entity_spawn_block(
                intro->blocks[i_block],
                GAME_SCENE_INTRO_BLOCKS[i_block],
                GAME_SCENE_INTRO_ATLAS, 
                intro->map.eng_hnd
            );
        }
        did_spawn &= game_scene_intro_door_spawn(&intro->door, intro->map.eng_hnd);

        // the box isn't drawn until connor picks it up
        intro->box.is_visible = false;
        intro->box.id         = game_scene_spawn_quad_entity(
            intro->map.eng_hnd,
            GAME_SCENE_INTRO_BOX_COL,
            GAME_SCENE_INTRO_BOX_ROW,
            GAME_SCENE_INTRO_BOX_QUAD_SIZE,
            GAME_SCENE_INTRO_BOX_QUAD_SIZE,
            "INTRO-BOX",
            GAME_SCENE_INTRO_ATLAS,
            GAME_SCENE_INTRO_BOX_SPRITE_IDLE
        );
        did_spawn &= (intro->box.id != ENTITY_ID_INVALID);
        did_spawn &= game_scene_intro_burst_create(intro);
        assert(did_spawn);
        (void)did_spawn;

        const game_scene_arrival spawn = {
            GAME_SCENE_INTRO_SPAWN_CHUNK,
            GAME_SCENE_INTRO_SPAWN_X,
            GAME_SCENE_INTRO_SPAWN_Y
        };
        const game_scene_arrival arrival = game_scene_get_arrival(spawn);

        // connor hasn't met jig yet, he's in the present that gets delivered
        const bool connor_has_jig = false;
        const bool spawn_connor   = false;
        game_player_rig_init(
            &intro->rig,
            connor_has_jig,
            spawn_connor
        );
        const bool did_place_rig = game_player_rig_place(
            &intro->rig,
            intro->map.eng_hnd,
            arrival.chunk_index,
            arrival.chunk_x,
            arrival.chunk_y
        );
        assert(did_place_rig);
        (void)did_place_rig;

        // the last scene's music fades out as this starts
        game_audio_set_music  (ctx, "INTRO-LOOP-AI-TMP");
        game_audio_play_music (ctx);
    }

    IFB_GAME void
    game_scene_intro_update_and_render(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        intro->dt_s = eng_system_get_delta_time_s();

        const hnd_scene h_scene = intro->h_scene;
        if (!eng_scene_is_updating(h_scene) &&
            !eng_scene_is_rendering(h_scene)) {
            return;
        }

        game_scene_intro_phase_execute(ctx);
        game_scene_intro_door_update(&intro->door, intro->map.eng_hnd, intro->dt_s);

        // the game context updates the player rig
        (void)eng_map_render(intro->map.eng_hnd);
        for (u32 i_block = 0; i_block < game_scene_intro_block_e_count; ++i_block) {
            (void)eng_entity_render(intro->blocks[i_block].id_face);
        }
        if (intro->door.frame != GAME_SCENE_INTRO_DOOR_FRAME_CLOSED) {
            (void)eng_entity_render(intro->door.id);
        }
        if (intro->box.is_visible) {
            (void)eng_entity_render(intro->box.id);
        }
        for (u32 i_burst = 0; i_burst < game_scene_intro_burst_e_count; ++i_burst) {
            (void)eng_entity_render(intro->bursts[i_burst].id);
        }
    }

    IFB_GAME void
    game_scene_intro_exit(
        game_context* ctx) {

        assert(ctx);

        if (_scene_intro_h_atlas != INVALID_HANDLE) {
            (void)eng_sprite_atlas_unload(_scene_intro_h_atlas);
            _scene_intro_h_atlas = INVALID_HANDLE;
        }

        eng_renderer_set_grid_visible(_scene_intro_was_grid_visible);
        game_audio_pause_music(ctx);
    }

    //--------------------------------------------------------------------
    // INTERNAL
    //--------------------------------------------------------------------
    
    inline game_scene_intro*
    game_scene_intro_get_memory(
        game_context* ctx) {

        assert(ctx);
        assert(ctx->scene.memory);

        auto mem = (game_scene_intro*)ctx->scene.memory;
        return(mem);
    }

    // the floor and three walls, the front is open to the camera
    // the scene is bound, so it owns the map
    inline void
    game_scene_intro_build_room(
        game_map* map) {

        const u32 rows = GAME_SCENE_INTRO_ROOM_ROWS;
        const u32 cols = GAME_SCENE_INTRO_ROOM_COLS;

        const hnd_map h_map = eng_map_create("INTRO-ROOM", rows, cols);
        assert(h_map != INVALID_HANDLE);
        map->eng_hnd = h_map;

        const u32 chunk_index = eng_map_chunk_create(h_map, rows, cols, 0, 0, map_color_e_none); // no color, so the sprites aren't tinted
        assert(chunk_index != INVALID_INDEX);
        (void)chunk_index;

        bool did_build = eng_map_set_wall_height(h_map, GAME_SCENE_INTRO_WALL_HEIGHT);

        // floor grid
        did_build &= game_scene_place_floor_grid(
            h_map,
            rows,
            cols,
            GAME_SCENE_INTRO_ATLAS,
            &GAME_SCENE_INTRO_FLOOR_SPRITES[0][0]
        );

        // back wall
        did_build &= game_scene_place_wall_span_row(
            h_map,
            0,
            0,
            cols,
            GAME_SCENE_INTRO_ATLAS,
            &GAME_SCENE_INTRO_WALL_BACK_SPRITES[0]
        );

        // left wall
        did_build &= game_scene_place_wall_span_col(
            h_map,
            0,
            rows,
            0,
            GAME_SCENE_INTRO_ATLAS,
            &GAME_SCENE_INTRO_WALL_LEFT_SPRITES[0]
        );

        // right wall
        did_build &= game_scene_place_wall_span_col(
            h_map,
            0,
            rows,
            cols,
            GAME_SCENE_INTRO_ATLAS,
            &GAME_SCENE_INTRO_WALL_RIGHT_SPRITES[0]
        );

        assert(did_build);
        (void)did_build;
    }

    // the door starts closed, and isn't drawn until it opens
    inline bool
    game_scene_intro_door_spawn(
        game_scene_intro_door* door,
        const hnd_map          h_map) {

        door->frame   = GAME_SCENE_INTRO_DOOR_FRAME_CLOSED;
        door->timer_s = 0.0f;
        door->is_open = false;
        door->id      = game_scene_spawn_quad_entity(
            h_map,
            GAME_SCENE_INTRO_DOOR_QUAD_COL,
            GAME_SCENE_INTRO_DOOR_QUAD_ROW,
            GAME_SCENE_INTRO_DOOR_QUAD_WIDTH,
            GAME_SCENE_INTRO_DOOR_QUAD_HEIGHT,
            "INTRO-DOOR",
            GAME_SCENE_INTRO_ATLAS,
            GAME_SCENE_INTRO_DOOR_SPRITES[0]
        );
        return(door->id != ENTITY_ID_INVALID);
    }

    // swings the door a frame at a time towards open or closed
    inline void
    game_scene_intro_door_update(
        game_scene_intro_door* door,
        const hnd_map          h_map,
        const f32              dt_s) {

        const u32 frame_end = door->is_open ? GAME_SCENE_INTRO_DOOR_FRAME_OPEN : GAME_SCENE_INTRO_DOOR_FRAME_CLOSED;
        if (door->frame == frame_end) {
            door->timer_s = 0.0f;
            return;
        }

        door->timer_s += dt_s;
        if (door->timer_s < GAME_SCENE_INTRO_DOOR_FRAME_S) return;
        door->timer_s -= GAME_SCENE_INTRO_DOOR_FRAME_S;

        const bool was_closed = (door->frame == GAME_SCENE_INTRO_DOOR_FRAME_CLOSED);
        door->frame = door->is_open ? (door->frame + 1) : (door->frame - 1);
        const bool is_closed  = (door->frame == GAME_SCENE_INTRO_DOOR_FRAME_CLOSED);

        // the wall is an empty doorway while the door is on its own quad
        bool did_set = true;
        if (was_closed != is_closed) {
            const cchar* sprite_wall = is_closed ? "INTRO-WALL-DOOR-AI-TMP" : "INTRO-WALL-DOOR-OPEN-AI-TMP";
            did_set &= eng_map_wall_set_sprite(h_map, GAME_SCENE_INTRO_DOOR_ROW, 0, map_wall_orientation_e_column, GAME_SCENE_INTRO_ATLAS, sprite_wall);
        }
        if (!is_closed) {
            did_set &= eng_entity_set_sprite(door->id, GAME_SCENE_INTRO_ATLAS, GAME_SCENE_INTRO_DOOR_SPRITES[door->frame - 1]);
        }
        assert(did_set);
        (void)did_set;
    }
    
    inline void
    game_scene_intro_phase_execute(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        // the time spent in the current phase, up to the end of this step
        intro->phase_timer_s += intro->dt_s;

        switch(intro->phase.val) {
            case (game_scene_intro_phase_e_free_play):           game_scene_intro_phase_0_free_play     (ctx); break;
            case (game_scene_intro_phase_e_start):               game_scene_intro_phase_1_start         (ctx); break;
            case (game_scene_intro_phase_e_connor_enters):       game_scene_intro_phase_2_connor_enters (ctx); break;
            case (game_scene_intro_phase_e_connor_talks):        game_scene_intro_phase_3_connor_talks  (ctx); break;
            case (game_scene_intro_phase_e_door_knock):          game_scene_intro_phase_4_door_knock    (ctx); break;
            case (game_scene_intro_phase_e_connor_hears_knock):  game_scene_intro_phase_5_hears_knock   (ctx); break;
            case (game_scene_intro_phase_e_connor_answers_door): game_scene_intro_phase_6_answers_door  (ctx); break;
            case (game_scene_intro_phase_e_connor_carries_box):  game_scene_intro_phase_7_carries_box   (ctx); break;
            case (game_scene_intro_phase_e_connor_reads_letter): game_scene_intro_phase_8_reads_letter  (ctx); break;
            case (game_scene_intro_phase_e_box_bounces):         game_scene_intro_phase_9_box_bounces   (ctx); break;
            case (game_scene_intro_phase_e_jig_enters):          game_scene_intro_phase_10_jig_enters   (ctx); break;
            case (game_scene_intro_phase_e_jig_zoomies):         game_scene_intro_phase_11_jig_zoomies  (ctx); break;
            case (game_scene_intro_phase_e_jig_dialog):          game_scene_intro_phase_12_jig_dialog   (ctx); break;
            default:                                             game_scene_intro_phase_0_free_play     (ctx); break;
        }
    }
    
    inline void
    game_scene_intro_phase_0_free_play(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        // the door is the way to the next scene
        // connor steps into the doorway on his own, and the scene changes once the door has swung open in front of him
        if (intro->is_leaving) {
            if (game_scene_intro_walk_connor(intro, GAME_SCENE_INTRO_ENTER_COL, GAME_SCENE_INTRO_ENTER_ROW, GAME_SCENE_INTRO_WALK_SPEED)) {
                intro->door.is_open = true;
            }
            if (intro->door.frame == GAME_SCENE_INTRO_DOOR_FRAME_OPEN && !game_scene_is_switching()) {
                (void)game_scene_request(GAME_SCENE_INTRO_NEXT_SCENE);
            }
            return;
        }
        if (game_scene_intro_did_use_door(ctx)) {
            intro->is_leaving           = true;
            intro->rig.is_scene_locked  = true;
            intro->rig.connor.direction = game_character_direction_e_left;
            return;
        }

        auto rig = ctx->player_rig; 
        rig->is_input_locked = false;
        rig->is_scene_locked = false;

        game_jig_set_following(&rig->jig, true);
    }
    
    inline void
    game_scene_intro_phase_1_start(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        // the first phase of the scene is just a 3 second pause
        // before connor opens the door and walks in
        if (intro->phase_timer_s >= GAME_SCENE_PHASE_START_TIME_S) {
            intro->phase         = game_scene_intro_phase_e_connor_enters;
            intro->phase_timer_s = 0.0f;
        }
    }
    
    inline void
    game_scene_intro_phase_2_connor_enters(
        game_context* ctx) {

        game_scene_intro* intro  = game_scene_intro_get_memory(ctx);
        game_connor*      connor = &intro->rig.connor;

        // the door opens, and connor appears behind it
        if (intro->enter_step == game_scene_intro_step_e_open_door) {

            intro->door.is_open = true;

            const f32 time_appear_s = (GAME_SCENE_INTRO_DOOR_FRAME_S * (f32)GAME_SCENE_INTRO_DOOR_FRAME_OPEN) + GAME_SCENE_INTRO_ENTER_PAUSE_S;
            if (intro->phase_timer_s < time_appear_s) return;

            cmpnt_map_coords coords;
            coords.h_map = intro->map.eng_hnd;
            coords.col_x = GAME_SCENE_INTRO_ENTER_COL;
            coords.lvl_y = 0.0f;
            coords.row_z = GAME_SCENE_INTRO_ENTER_ROW;
            const bool did_spawn = game_connor_spawn(connor, coords);
            assert(did_spawn);
            (void)did_spawn;

            connor->direction = game_character_direction_e_right;
            intro->enter_step = game_scene_intro_step_e_walk;
        }

        cmpnt_map_coords coords;
        const bool did_get_coords = eng_map_get_entity_coords(intro->map.eng_hnd, connor->id, coords);
        assert(did_get_coords);
        (void)did_get_coords;

        // the door closes behind him
        if (coords.col_x >= GAME_SCENE_INTRO_ENTER_COL_CLEAR) {
            intro->door.is_open = false;
        }

        if (intro->enter_step == game_scene_intro_step_e_walk) {
            if (coords.col_x < GAME_SCENE_INTRO_ENTER_COL_COAST) {
                const vec3 force = { GAME_SCENE_INTRO_ENTER_WALK_FORCE, 0.0f, 0.0f };
                (void)eng_entity_add_force(connor->id, force);
            }
            else {
                intro->enter_step = game_scene_intro_step_e_stop;
            }
        }

        // the rig doesn't have him yet, so he's updated here, and the player's keys don't move him
        const bool is_input_locked = true;
        game_connor_update_and_render(connor, is_input_locked, intro->dt_s);

        // once he's standing still and the door is closed, the rig takes over and he starts talking
        // the player can't move him until he's done talking about the knock
        const bool is_done = (
            intro->enter_step == game_scene_intro_step_e_stop &&
            intro->door.frame == GAME_SCENE_INTRO_DOOR_FRAME_CLOSED &&
            !eng_entity_is_moving(connor->id)
        );
        if (is_done) {
            intro->rig.has_connor      = true;
            intro->rig.is_scene_locked = true;
            intro->phase               = game_scene_intro_phase_e_connor_talks;
            intro->phase_timer_s       = 0.0f;
            game_scene_intro_open_dialog(GAME_SCENE_INTRO_CONNOR_TEXT, sizeof(GAME_SCENE_INTRO_CONNOR_TEXT));
        }
    }

    inline void
    game_scene_intro_phase_3_connor_talks(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        // the pause before the knock starts once the player dismisses the dialog
        if (game_dialog_is_open()) {
            intro->phase_timer_s = 0.0f;
            return;
        }

        // the knock is played here so it only plays once, the phase runs every step
        if (intro->phase_timer_s >= GAME_SCENE_INTRO_KNOCK_PAUSE_S) {
            intro->phase         = game_scene_intro_phase_e_door_knock;
            intro->phase_timer_s = 0.0f;
            game_audio_play_sfx(ctx, "KNOCK-3-AI-TMP");

            // he turns to the door, it's on the left wall
            intro->rig.connor.direction = game_character_direction_e_left;
        }
    }

    inline void
    game_scene_intro_phase_4_door_knock(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        // connor listens until the last knock is over, then he talks
        if (intro->phase_timer_s >= GAME_SCENE_INTRO_KNOCK_S) {
            intro->phase         = game_scene_intro_phase_e_connor_hears_knock;
            intro->phase_timer_s = 0.0f;
            game_scene_intro_open_dialog(GAME_SCENE_INTRO_KNOCK_TEXT, sizeof(GAME_SCENE_INTRO_KNOCK_TEXT));
        }
    }

    inline void
    game_scene_intro_phase_5_hears_knock(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        // the player can move once the dialog is dismissed
        if (!game_dialog_is_open()) {
            intro->rig.is_scene_locked = false;
            intro->phase               = game_scene_intro_phase_e_connor_answers_door;
            intro->phase_timer_s       = 0.0f;
        }
    }

    inline void
    game_scene_intro_phase_6_answers_door(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        // the player walks connor to the door, and answers it with the action button
        if (!game_scene_intro_did_use_door(ctx)) return;

        // connor does the rest on his own
        intro->rig.is_scene_locked = true;
        intro->phase               = game_scene_intro_phase_e_connor_carries_box;
        intro->phase_timer_s       = 0.0f;
    }

    inline void
    game_scene_intro_phase_7_carries_box(
        game_context* ctx) {

        game_scene_intro* intro  = game_scene_intro_get_memory(ctx);
        game_connor*      connor = &intro->rig.connor;

        // he stops short of the box's spot, since he holds it ahead of him
        const f32 col_stop = GAME_SCENE_INTRO_BOX_COL - GAME_SCENE_INTRO_BOX_ARM_COLS;

        cmpnt_map_coords coords;
        const bool did_get_coords = eng_map_get_entity_coords(intro->map.eng_hnd, connor->id, coords);
        assert(did_get_coords);
        (void)did_get_coords;

        intro->carry_timer_s += intro->dt_s;

        switch (intro->carry_step.val) {

            // he steps into the doorway first, where the door hides all of him once it's open
            case (game_scene_intro_carry_e_doorway): {
                connor->direction = game_character_direction_e_left;
                if (game_scene_intro_walk_connor(intro, GAME_SCENE_INTRO_ENTER_COL, GAME_SCENE_INTRO_ENTER_ROW, GAME_SCENE_INTRO_WALK_SPEED)) {
                    intro->door.is_open  = true;
                    intro->carry_step    = game_scene_intro_carry_e_pick_up;
                    intro->carry_timer_s = 0.0f;
                }
            } break;

            // the time only counts once the door is all the way open
            case (game_scene_intro_carry_e_pick_up): {
                (void)game_scene_intro_walk_connor(intro, GAME_SCENE_INTRO_ENTER_COL, GAME_SCENE_INTRO_ENTER_ROW, GAME_SCENE_INTRO_WALK_SPEED);
                if (intro->door.frame != GAME_SCENE_INTRO_DOOR_FRAME_OPEN) {
                    intro->carry_timer_s = 0.0f;
                }
                if (intro->carry_timer_s >= GAME_SCENE_INTRO_BOX_PICK_UP_S) {
                    connor->direction    = game_character_direction_e_right;
                    intro->carry_step    = game_scene_intro_carry_e_carry;
                    intro->carry_timer_s = 0.0f;
                }
            } break;

            case (game_scene_intro_carry_e_carry): {
                const bool did_arrive = game_scene_intro_walk_connor(intro, col_stop, GAME_SCENE_INTRO_ENTER_ROW, GAME_SCENE_INTRO_CARRY_SPEED);

                // the box starts right in front of him so the door hides it too, and moves out ahead as he walks
                f32 arm_cols = coords.col_x - GAME_SCENE_INTRO_ENTER_COL;
                if (arm_cols < 0.0f)                          arm_cols = 0.0f;
                if (arm_cols > GAME_SCENE_INTRO_BOX_ARM_COLS) arm_cols = GAME_SCENE_INTRO_BOX_ARM_COLS;
                game_scene_intro_box_place(&intro->box, intro->map.eng_hnd, coords.col_x + arm_cols, GAME_SCENE_INTRO_BOX_ROW, GAME_SCENE_INTRO_BOX_LIFT);

                // the door closes behind him
                if (coords.col_x >= GAME_SCENE_INTRO_ENTER_COL_CLEAR) {
                    intro->door.is_open = false;
                }
                if (did_arrive) {
                    intro->carry_step    = game_scene_intro_carry_e_set_down;
                    intro->carry_timer_s = 0.0f;
                }
            } break;

            // he reads the letter once the box is down and the door is closed
            case (game_scene_intro_carry_e_set_down): {
                (void)game_scene_intro_walk_connor(intro, col_stop, GAME_SCENE_INTRO_ENTER_ROW, GAME_SCENE_INTRO_CARRY_SPEED);

                f32 progress = intro->carry_timer_s / GAME_SCENE_INTRO_BOX_SET_DOWN_S;
                if (progress > 1.0f) progress = 1.0f;
                const f32 col_held = coords.col_x + GAME_SCENE_INTRO_BOX_ARM_COLS;
                const f32 col      = col_held + ((GAME_SCENE_INTRO_BOX_COL - col_held) * progress);
                const f32 lift     = GAME_SCENE_INTRO_BOX_LIFT * (1.0f - progress);
                game_scene_intro_box_place(&intro->box, intro->map.eng_hnd, col, GAME_SCENE_INTRO_BOX_ROW, lift);

                if (progress >= 1.0f && intro->door.frame == GAME_SCENE_INTRO_DOOR_FRAME_CLOSED) {
                    intro->phase         = game_scene_intro_phase_e_connor_reads_letter;
                    intro->phase_timer_s = 0.0f;
                    game_scene_intro_open_dialog(GAME_SCENE_INTRO_LETTER_TEXT, sizeof(GAME_SCENE_INTRO_LETTER_TEXT));
                }
            } break;

            default: break;
        }
    }

    inline void
    game_scene_intro_phase_8_reads_letter(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        // the keys stay locked, the box is next
        if (!game_dialog_is_open()) {
            intro->phase         = game_scene_intro_phase_e_box_bounces;
            intro->phase_timer_s = 0.0f;
            game_audio_pause_music(ctx);
        }
    }

    inline void
    game_scene_intro_phase_9_box_bounces(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        // it's quiet for a moment first
        if (intro->box_move == GAME_SCENE_INTRO_BOX_MOVE_COUNT) {
            if (intro->phase_timer_s < GAME_SCENE_INTRO_BOUNCE_PAUSE_S) return;
            game_scene_intro_box_start_move   (intro, 0);
            game_scene_intro_connor_hop_start (intro);
            return;
        }
        game_scene_intro_connor_hop_update(intro);

        // the frame for the time, the box is still once they're over
        const game_scene_intro_box_move& move = GAME_SCENE_INTRO_BOX_MOVES[intro->box_move];
        intro->box_timer_s += intro->dt_s;

        const cchar* sprite     = GAME_SCENE_INTRO_BOX_SPRITE_IDLE;
        f32          time_end_s = 0.0f;
        for (u32 i_frame = 0; i_frame < GAME_SCENE_INTRO_BOX_FRAME_COUNT; ++i_frame) {
            time_end_s += move.frames[i_frame].time_s;
            if (intro->box_timer_s < time_end_s) {
                sprite = move.frames[i_frame].sprite;
                break;
            }
        }
        if (intro->box_timer_s < time_end_s + move.rest_s) {
            game_scene_intro_box_set_sprite(&intro->box, sprite);
            return;
        }

        const u32 move_next = intro->box_move + 1;
        if (move_next < GAME_SCENE_INTRO_BOX_MOVE_COUNT) {
            game_scene_intro_box_start_move(intro, move_next);
            return;
        }

        // that was the last one, the box bursts open
        intro->phase         = game_scene_intro_phase_e_jig_enters;
        intro->phase_timer_s = 0.0f;
        game_scene_intro_box_set_sprite (&intro->box, "INTRO-PRESENT-BURST-0-AI-TMP");
        game_scene_intro_burst_start    (intro);
        game_scene_intro_play_sound     ("JIG-BURST-AI-TMP");
    }

    inline void
    game_scene_intro_phase_10_jig_enters(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);
        if (intro->phase_timer_s < GAME_SCENE_INTRO_BURST_LID_S) return;

        // jig pops out with the lid
        if (!intro->rig.has_jig) {
            game_scene_intro_jig_pop_out(intro);
        }

        // the emitters keep going until they're stopped, everything is out by now and none of it has faded yet
        for (u32 i_burst = 0; i_burst < game_scene_intro_burst_e_count; ++i_burst) {
            (void)eng_particle_emitter_stop(intro->bursts[i_burst].h_emitter);
        }

        const bool   is_open              = (intro->phase_timer_s >= GAME_SCENE_INTRO_BURST_OPEN_S);
        const cchar* box_sprite_name_cstr = is_open ? "INTRO-PRESENT-EMPTY-AI-TMP" : "INTRO-PRESENT-BURST-1-AI-TMP";
        game_scene_intro_box_set_sprite(&intro->box, box_sprite_name_cstr);

        // he takes off as the burst's sound ends, the next one picks up from it
        if (intro->phase_timer_s >= GAME_SCENE_INTRO_BURST_S) {
            intro->phase         = game_scene_intro_phase_e_jig_zoomies;
            intro->phase_timer_s = 0.0f;
            intro->zoomies_accum = 0;
            game_jig_execute_maneuver_zoomies(&intro->rig.jig, GAME_SCENE_INTRO_ZOOMIES_COUNT, GAME_SCENE_INTRO_ZOOMIES_SPEED);
            game_scene_intro_play_sound("JIG-ZOOM-AWAY-AI-TMP");
        }
    }

    inline void
    game_scene_intro_phase_11_jig_zoomies(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);
        game_jig*         jig   = &intro->rig.jig;

        // he's back over the box
        if (!game_jig_is_executing_maneuver(jig)) {
            intro->phase         = game_scene_intro_phase_e_jig_dialog;
            intro->phase_timer_s = 0.0f;
            game_audio_set_music  (ctx, "JIG-THEME-AI-TMP");
            game_audio_play_music (ctx);
            return;
        }

        // a sound for every time he crosses the screen, but not for the way back
        const u32 accum = jig->maneuver.accum;
        if (accum == intro->zoomies_accum) return;
        intro->zoomies_accum = accum;
        if (accum <= GAME_SCENE_INTRO_ZOOMIES_COUNT) {

            const u32    sound_index     = (accum - 1) % GAME_SCENE_INTRO_ZOOM_SOUND_COUNT;
            const cchar* sound_name_cstr = GAME_SCENE_INTRO_ZOOM_SOUNDS[sound_index]; 
            game_scene_intro_play_sound(sound_name_cstr);
        }
    }

    inline void
    game_scene_intro_phase_12_jig_dialog(
        game_context* ctx) {

        static const cchar   text_0_cstr[] = "JIG: WOOHOO!!! Let's go!!!";
        static const u32     text_0_length = sizeof(text_0_cstr); 
        
        game_scene_intro* intro = game_scene_intro_get_memory(ctx);
   

        if (!intro->opened_dialog) {
            game_scene_intro_open_dialog(text_0_cstr, text_0_length);
            intro->opened_dialog = true;
            return;
        }

        const bool is_finished = intro->opened_dialog && !game_dialog_is_open();
        if (is_finished) {
            intro->phase = game_scene_intro_phase_e_free_play;

            // not before now, connor stands right against the box when he sets it down
            const bool did_spawn = game_scene_intro_box_spawn_solid(intro->map.eng_hnd);
            assert(did_spawn);
            (void)did_spawn;
        }
    } 

    // he keeps facing the box
    inline void
    game_scene_intro_connor_hop_start(
        game_scene_intro* intro) {

        const entity_id id = intro->rig.connor.id;

        cmpnt_map_coords coords;
        bool did_start = true;
        did_start &= eng_map_get_entity_coords (intro->map.eng_hnd, id, coords);
        did_start &= eng_cmpnt_lookup_position (id, intro->hop_pos_start);
        coords.col_x = GAME_SCENE_INTRO_HOP_COL;
        did_start &= eng_map_get_pos_from_coords (coords, intro->hop_pos_end);
        assert(did_start);
        (void)did_start;

        // only sideways, he lands on the floor he jumped from
        intro->hop_pos_end.y = intro->hop_pos_start.y;
        intro->hop_pos_end.z = intro->hop_pos_start.z;
        intro->hop_timer_s   = 0.0f;
    }

    // connor doesn't have gravity, so he's put on the arc instead of pushed, and left alone once he lands
    inline void
    game_scene_intro_connor_hop_update(
        game_scene_intro* intro) {

        const f32 time_end_s = GAME_SCENE_INTRO_HOP_DELAY_S + GAME_SCENE_INTRO_HOP_S;
        if (intro->hop_timer_s >= time_end_s) return;

        intro->hop_timer_s += intro->dt_s;
        if (intro->hop_timer_s < GAME_SCENE_INTRO_HOP_DELAY_S) return;

        f32 progress = (intro->hop_timer_s - GAME_SCENE_INTRO_HOP_DELAY_S) / GAME_SCENE_INTRO_HOP_S;
        if (progress > 1.0f) progress = 1.0f;
        const f32 height = 4.0f * progress * (1.0f - progress) * GAME_SCENE_INTRO_HOP_HEIGHT;

        cmpnt_position pos = intro->hop_pos_start;
        pos.x += (intro->hop_pos_end.x - intro->hop_pos_start.x) * progress;
        pos.y += height * config::map_tile_unit_size;

        // no velocity, so he doesn't drift, and his legs don't walk
        const cmpnt_velocity vel_zero = {0};
        const entity_id      id       = intro->rig.connor.id;
        bool did_move = true;
        did_move &= eng_cmpnt_update_position (id, pos);
        did_move &= eng_cmpnt_update_velocity (id, vel_zero);
        assert(did_move);
        (void)did_move;
    }

    inline void
    game_scene_intro_box_start_move(
        game_scene_intro* intro,
        const u32         move) {

        intro->box_move    = move;
        intro->box_timer_s = 0.0f;
        game_scene_intro_box_set_sprite (&intro->box, GAME_SCENE_INTRO_BOX_MOVES[move].frames[0].sprite);
        game_scene_intro_play_sound     (GAME_SCENE_INTRO_BOX_MOVES[move].sound);
    }

    inline void
    game_scene_intro_box_set_sprite(
        game_scene_intro_box* box,
        const cchar*          sprite) {

        const bool did_set = eng_entity_set_sprite(box->id, GAME_SCENE_INTRO_ATLAS, sprite);
        assert(did_set);
        (void)did_set;
    }

    // the explosion waits where the box is set down, each emitter needs an entity to be drawn
    inline bool
    game_scene_intro_burst_create(
        game_scene_intro* intro) {

        cmpnt_map_coords coords;
        coords.h_map = intro->map.eng_hnd;
        coords.col_x = GAME_SCENE_INTRO_BOX_COL;
        coords.lvl_y = 0.0f;
        coords.row_z = GAME_SCENE_INTRO_BOX_ROW;

        cmpnt_position pos;
        if (!eng_map_get_pos_from_coords(coords, pos)) return(false);
        pos.y += 0.5f * config::map_tile_unit_size;

        // both go up and out, and fade before they'd fall through the floor
        particle_parabolic_props props_sparks;
        props_sparks.velocity       = { 0.0f,  1.1f, 0.0f };
        props_sparks.gravity        = { 0.0f, -0.5f, 0.0f };
        props_sparks.spread_degrees = 85.0f;

        particle_parabolic_props props_bits;
        props_bits.velocity       = { 0.0f,  1.0f, 0.0f };
        props_bits.gravity        = { 0.0f, -2.4f, 0.0f };
        props_bits.spread_degrees = 40.0f;

        auto& sparks    = intro->bursts[game_scene_intro_burst_e_sparks];
        auto& bits      = intro->bursts[game_scene_intro_burst_e_bits];
        sparks.id           = eng_entity_create("INTRO-BURST-SPARKS");
        bits.id             = eng_entity_create("INTRO-BURST-BITS");
        sparks.h_emitter    = eng_particle_emitter_create_parabolic ("INTRO-BURST-SPARKS",    96, 550.0f, 0.0f, 0.08f, 0.012f, 0.012f, GAME_JIG_TRAIL_COLOR_PRIMARY, GAME_JIG_TRAIL_COLOR_SECONDARY, props_sparks);
        bits.h_emitter      = eng_particle_emitter_create_parabolic ("INTRO-BURST-BITS",      48, 650.0f, 0.0f, 0.06f, 0.018f, 0.014f, GAME_JIG_TRAIL_COLOR_PRIMARY, GAME_JIG_TRAIL_COLOR_SECONDARY, props_bits);

        bool did_create = true;
        for (u32 i_burst = 0; i_burst < game_scene_intro_burst_e_count; ++i_burst) {

            const auto& burst = intro->bursts[i_burst];
            if (burst.id == ENTITY_ID_INVALID || burst.h_emitter == INVALID_HANDLE) return(false);

            cmpnt_particle_emitter emitter;
            emitter.hnd = burst.h_emitter;
            did_create &= eng_entity_add_components         (burst.id, cmpnt_type_e_position | cmpnt_type_e_particle_emitter);
            did_create &= eng_cmpnt_update_position         (burst.id, pos);
            did_create &= eng_cmpnt_update_particle_emitter (burst.id, emitter);
        }
        return(did_create);
    }

    inline void
    game_scene_intro_burst_start(
        game_scene_intro* intro) {

        for (u32 i_burst = 0; i_burst < game_scene_intro_burst_e_count; ++i_burst) {
            const auto& burst = intro->bursts[i_burst];

            cmpnt_position pos;
            bool did_start = eng_cmpnt_lookup_position(burst.id, pos);
            did_start &= eng_particle_emitter_start(burst.h_emitter, pos);
            assert(did_start);
            (void)did_start;
        }
    }

    // the rig has jig from here on, he starts inside of the box and springs up over it
    inline void
    game_scene_intro_jig_pop_out(
        game_scene_intro* intro) {

        game_jig* jig = &intro->rig.jig;
        game_jig_init(jig);

        // he hovers over the box instead of going to connor
        const f32 tile = config::map_tile_unit_size;
        cmpnt_map_coords coords;
        coords.h_map = intro->map.eng_hnd;
        coords.col_x = GAME_SCENE_INTRO_BOX_COL;
        coords.lvl_y = 0.0f;
        coords.row_z = GAME_SCENE_INTRO_JIG_ROW;
        bool did_spawn = game_jig_spawn(jig, coords);
        game_jig_set_following(jig, false);

        cmpnt_position pos;
        did_spawn &= eng_map_get_pos_from_coords(coords, pos);
        const f32 floor_y = pos.y;

        pos.y          = floor_y + (GAME_SCENE_INTRO_JIG_HOVER * tile);
        jig->hover_pos = pos;
        did_spawn     &= eng_cmpnt_update_position (jig->anchor_id, pos);
        did_spawn     &= eng_cmpnt_snap_position   (jig->anchor_id);

        const cmpnt_velocity vel = { 0.0f, GAME_SCENE_INTRO_JIG_POP_SPEED, 0.0f };
        pos.y      = floor_y + (GAME_SCENE_INTRO_JIG_START * tile);
        did_spawn &= eng_cmpnt_update_position (jig->id, pos);
        did_spawn &= eng_cmpnt_update_velocity (jig->id, vel);
        did_spawn &= eng_cmpnt_snap_position   (jig->id);
        assert(did_spawn);
        (void)did_spawn;

        intro->rig.has_jig = true;
    }

    // each sound gets its own voice, game_audio_play_sfx skips one while the last is still playing
    inline void
    game_scene_intro_play_sound(
        const cchar* sound) {

        (void)eng_audio_sound_play(sound, audio_group_e_sfx, GAME_SFX_VOLUME, false);
    }

    // pushes connor towards a spot, call it every step, true once he's there
    // he slows down as he gets close, and stays there while it's still called
    inline bool
    game_scene_intro_walk_connor(
        const game_scene_intro* intro,
        const f32               col,
        const f32               row,
        const f32               tiles_per_s) {

        const f32 slow_down = 8.0f;  // tiles a second, for each tile left
        const f32 response  = 10.0f; // how quickly he changes speed
        const f32 drag      = 4.6f;  // what connor's drag of 0.01 takes off his speed each second
        const f32 mass      = 2.0f;  // his inverse mass is 0.5

        const entity_id id   = intro->rig.connor.id;
        const f32       tile = config::map_tile_unit_size;

        cmpnt_map_coords coords;
        cmpnt_velocity   vel;
        const bool did_get_coords = eng_map_get_entity_coords (intro->map.eng_hnd, id, coords);
        const bool did_get_vel    = eng_cmpnt_lookup_velocity (id, vel);
        assert(did_get_coords && did_get_vel);
        if (!did_get_coords || !did_get_vel) return(false);

        const f32 to_col   = col - coords.col_x;
        const f32 to_row   = row - coords.row_z;
        const f32 distance = sqrtf((to_col * to_col) + (to_row * to_row));

        // the speed he should be moving at, and the force that gets him there against his drag
        f32 speed = distance * slow_down;
        if (speed > tiles_per_s) speed = tiles_per_s;
        const f32 scale = (distance > 0.0f) ? ((speed * tile) / distance) : 0.0f;
        const f32 vel_x = to_col * scale;
        const f32 vel_z = to_row * scale;

        vec3 force = {0};
        force.x = mass * (((vel_x - vel.x) * response) + (vel_x * drag));
        force.z = mass * (((vel_z - vel.z) * response) + (vel_z * drag));
        (void)eng_entity_add_force(id, force);

        return(distance <= GAME_SCENE_INTRO_WALK_ARRIVE);
    }

    // lift is how far the box is off the floor, in tiles
    inline void
    game_scene_intro_box_place(
        game_scene_intro_box* box,
        const hnd_map         h_map,
        const f32             col,
        const f32             row,
        const f32             lift) {

        cmpnt_map_coords coords;
        coords.h_map = h_map;
        coords.col_x = col;
        coords.lvl_y = 0.0f;
        coords.row_z = row;

        cmpnt_position pos;
        bool did_place = eng_map_get_pos_from_coords(coords, pos);
        pos.y += ((GAME_SCENE_INTRO_BOX_QUAD_SIZE * 0.5f) + lift) * config::map_tile_unit_size;

        // the position goes after the map coordinates, which put it on the floor
        did_place &= eng_cmpnt_update_map_coords (box->id, coords);
        did_place &= eng_cmpnt_update_position   (box->id, pos);

        // the first time, it appears where it's put instead of sliding there
        if (!box->is_visible) {
            did_place &= eng_cmpnt_snap_position(box->id);
            box->is_visible = true;
        }
        assert(did_place);
        (void)did_place;
    }

    // true if the player pressed the action button close to the door, the press is used up
    // a press with the keys locked, like while the game is paused, doesn't count
    inline bool
    game_scene_intro_did_use_door(
        game_context* ctx) {

        game_scene_intro* intro = game_scene_intro_get_memory(ctx);

        const bool is_pressed = (ctx->is_action_pressed && !intro->rig.is_input_locked);
        if (!is_pressed) return(false);

        cmpnt_map_coords coords;
        const bool did_get_coords = eng_map_get_entity_coords(intro->map.eng_hnd, intro->rig.connor.id, coords);
        if (!did_get_coords) return(false);

        const f32  door_row = (f32)GAME_SCENE_INTRO_DOOR_ROW + 0.5f;
        const bool is_close = (
            coords.col_x <= GAME_SCENE_INTRO_ANSWER_COLS &&
            fabsf(coords.row_z - door_row) <= GAME_SCENE_INTRO_ANSWER_ROWS
        );
        if (!is_close) return(false);

        ctx->is_action_pressed = false;
        return(true);
    }

    // an invisible, immovable box where the open box is, the same as the furniture's
    // the scene owns it, so it's gone when the scene is
    inline bool
    game_scene_intro_box_spawn_solid(
        const hnd_map h_map) {

        const f32       tile = config::map_tile_unit_size;
        const entity_id id   = eng_entity_create("INTRO-BOX-SOLID");
        if (id == ENTITY_ID_INVALID) return(false);

        cmpnt_map_coords coords;
        coords.h_map = h_map;
        coords.col_x = GAME_SCENE_INTRO_BOX_COL;
        coords.lvl_y = 0.0f;
        coords.row_z = GAME_SCENE_INTRO_BOX_ROW - (GAME_SCENE_INTRO_BOX_SOLID_ROWS * 0.5f);

        cmpnt_bounds bounds;
        bounds.x      = 0.0f;
        bounds.y      = 0.0f;
        bounds.width  = GAME_SCENE_INTRO_BOX_SOLID_COLS   * tile;
        bounds.height = GAME_SCENE_INTRO_BOX_SOLID_HEIGHT * tile;
        bounds.depth  = GAME_SCENE_INTRO_BOX_SOLID_ROWS   * tile;

        cmpnt_position pos;
        bool did_spawn = eng_map_get_pos_from_coords(coords, pos);
        pos.y += bounds.height * 0.5f;

        // the position goes after the map coordinates, which put it on the floor
        did_spawn &= eng_entity_add_components(id,
            cmpnt_type_e_position   |
            cmpnt_type_e_map_coords |
            cmpnt_type_e_bounds     |
            cmpnt_type_e_immovable
        );
        did_spawn &= eng_cmpnt_update_map_coords (id, coords);
        did_spawn &= eng_cmpnt_update_position   (id, pos);
        did_spawn &= eng_cmpnt_update_bounds     (id, bounds);
        return(did_spawn);
    }

    // text_size is the size of the array, with the null terminator
    inline void
    game_scene_intro_open_dialog(
        const cchar* text,
        const u32    text_size) {

        const bool did_open = game_dialog_open(text, text_size - 1);
        assert(did_open);
        (void)did_open;
    }
};
