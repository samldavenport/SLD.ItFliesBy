#pragma once

#include "ifb-engine.hpp"
#include "ifb-game.hpp"
#include "ifb.hpp"

#include <cassert>

namespace ifb {

    struct game_scene_intro {
        hnd_scene h_scene;
    } static * _scene_intro;

    IFB_GAME void
    game_scene_intro_enter(
        game_context*   ctx,
        const hnd_scene h_scene) {

        assert(ctx);
        assert(h_scene != INVALID_HANDLE);
        assert(_scene_intro == NULL);

        auto intro = (game_scene_intro*)eng_scene_alloc(h_scene, sizeof(game_scene_intro));
        assert(intro != NULL);

        _scene_intro   = intro;
        intro->h_scene = h_scene;

        // the last scene's music fades out as this starts
        game_audio_set_music  (ctx, "INTRO-LOOP-AI-TMP");
        game_audio_play_music (ctx);
    }

    IFB_GAME void
    game_scene_intro_update_and_render(
        game_context* ctx) {

        assert(ctx);
        assert(_scene_intro);

        const hnd_scene h_scene = _scene_intro->h_scene;
        if (!eng_scene_is_updating(h_scene) &&
            !eng_scene_is_rendering(h_scene)) {
            return;
        }
    }

    IFB_GAME void
    game_scene_intro_exit(
        game_context* ctx) {

        assert(ctx);
        _scene_intro = NULL;
    }
};
