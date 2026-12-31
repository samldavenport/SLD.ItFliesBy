#pragma once

#include "ifb-engine.hpp"
#include "ifb-game.hpp"
#include "ifb.hpp"

#include <cassert>

namespace ifb {

    // somewhere to go when the next scene doesn't exist yet
    // there's nothing in it, so there's no scene memory, player rig, or map

    IFB_GAME void
    game_scene_empty_enter(
        game_context*   ctx,
        const hnd_scene h_scene) {

        assert(ctx);
        assert(h_scene != INVALID_HANDLE);
        (void)ctx;
        (void)h_scene;
    }

    IFB_GAME void
    game_scene_empty_update_and_render(
        game_context* ctx) {

        assert(ctx);
        (void)ctx;
    }

    IFB_GAME void
    game_scene_empty_exit(
        game_context* ctx) {

        assert(ctx);
        (void)ctx;
    }
};
