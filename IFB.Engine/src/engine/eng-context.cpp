#pragma once

#include "audio-mngr.cpp"
#include "eng-events.hpp"
#include "eng-jobs.hpp"
#include "entity.cpp"
#include "ifb-config.hpp"
#include "ifb-engine.hpp"
#include "ifb-gui.hpp"
#include "ifb-profile.hpp"
#include "ifb.hpp"
#include "eng-context.hpp"
#include "imgui.h"
#include "eng-particle.hpp"
#include "particle-mngr.cpp"
#include "particle-update.cpp"
#include "physics-manager.cpp"
#include "random-table.cpp"
#include "renderer.cpp"
#include "scene-mngr.cpp"
#include "eng-tiled.hpp"
#include "eng-system.cpp"
#include "eng-asset.hpp"
#include "eng-sprite.hpp"
#include "ifb-platform.hpp"
#include "eng-entity.hpp"
#include "eng-file.hpp"
#include "eng-map.hpp"
#include "eng-memory.hpp"
#include "eng-physics.hpp"
#include "eng-random.hpp"
#include "eng-renderer.hpp"

namespace ifb {

    //--------------------------------------------------------------------
    // API METHOD DEFINITIONS
    //--------------------------------------------------------------------

    IFB_ENGINE_API eng_context*
    eng_context_create(
        const eng_mem_map* mem_map,
        fptr_eng_game      game_callback,
        fptr_eng_render    render_callback) {
	
        const auto& config       = config_instance();

        // stack memory
        global_stack_create_and_init(mem_map);

        // allocate global memory
        auto eng_ctx     = global_alloc<eng_context>      (); 
        auto sys_info    = global_alloc<eng_system_info>  ();
        auto game_ctx    = global_alloc<eng_game_context> (); 
        assert(
            eng_ctx     != NULL &&
            sys_info    != NULL
        );

        // set context properties        
        _eng_context                  = eng_ctx;
        _eng_context->mem_map         = mem_map;
        _eng_context->game_callback   = game_callback;
        _eng_context->render_callback = render_callback;
        _eng_context->game_ctx        = game_ctx;
        _eng_context->system          = sys_info;  
        _eng_context->keyboard        = keyboard_input_create(); 
        _eng_context->renderer        = renderer_create(); 
        _eng_context->file_mngr       = file_mngr_create(); 
        _eng_context->entity_mngr     = entity_mngr_create(); 
        _eng_context->memory_mngr     = memory_mngr_create(); 
        _eng_context->cmpnt_mngr      = cmpnt_mngr_create();  
        _eng_context->phys_mngr       = phys_mngr_create();
        _eng_context->map_mngr        = map_mngr_create();
        _eng_context->particle_mngr   = particle_mngr_create();
        _eng_context->random_table    = random_table_create();
        _eng_context->asset_mngr      = asset_mngr_create();
        _eng_context->sprite_mngr     = sprite_mngr_create();
        _eng_context->event_mngr      = event_mngr_create();
        _eng_context->job_dspchr      = job_dspchr_create();
        _eng_context->audio_mngr      = audio_mngr_create();
        _eng_context->scene_mngr      = scene_mngr_create();
        _eng_context->mem_map         = mem_map;


        assert(
            _eng_context->mem_map       != NULL &&
            _eng_context->game_callback != NULL &&
            _eng_context->game_ctx      != NULL &&
            _eng_context->system        != NULL &&
            _eng_context->system        != NULL &&
            _eng_context->keyboard      != NULL &&
            _eng_context->renderer      != NULL &&
            _eng_context->file_mngr     != NULL &&
            _eng_context->entity_mngr   != NULL &&
            _eng_context->memory_mngr   != NULL &&
            _eng_context->cmpnt_mngr    != NULL &&
            _eng_context->phys_mngr     != NULL &&
            _eng_context->particle_mngr != NULL &&
            _eng_context->random_table  != NULL &&
            _eng_context->asset_mngr    != NULL &&
            _eng_context->sprite_mngr   != NULL &&
            _eng_context->event_mngr    != NULL &&
            _eng_context->audio_mngr    != NULL &&
            _eng_context->scene_mngr    != NULL
        );

        return(_eng_context);
    }

    IFB_ENGINE_API void
    eng_context_startup(
        void) {

        const auto&        config   = config_instance();
        const eng_mem_map* mem_map  = _eng_context->mem_map;
        eng_system_info*   system   = _eng_context->system;
        renderer*          renderer = _eng_context->renderer;
   
        // start the platform context
        pfm_context_startup();

        _eng_context->seconds_per_frame = (1.0f / (f32)config.default_fps);
        _eng_context->frame_count       = 0;
        _eng_context->sim_accumulator_s = 0.0;
        _eng_context->sim_step_count    = 0;
        _eng_context->frame_timestamp   = 0;

        // refresh system info
        system_refresh_info();

        // open the window
        pfm_window_config window_cfg;
        window_cfg.title            = (char*)&config.window_title[0];
        window_cfg.init_dims.width  = config.window_start_width;
        window_cfg.init_dims.height = config.window_start_height;
        window_cfg.init_dims.x      = (system_get_primary_monitor_width()  / 2) - (window_cfg.init_dims.width  / 2); 
        window_cfg.init_dims.y      = (system_get_primary_monitor_height() / 2) - (window_cfg.init_dims.height / 2); 
        pfm_window_open(&window_cfg);
        
        // create memory reservations
        reservation* res_files      = reservation_create(mem_map->files);
        reservation* res_entities   = reservation_create(mem_map->entities);
        reservation* res_arenas     = reservation_create(mem_map->arenas);
        reservation* res_arenas_lg  = reservation_create(mem_map->arenas_large);
        reservation* res_renderer   = reservation_create(mem_map->rendering);
        reservation* res_components = reservation_create(mem_map->components);
        reservation* res_physics    = reservation_create(mem_map->physics);
        reservation* res_tiles      = reservation_create(mem_map->tiles);
        reservation* res_particles  = reservation_create(mem_map->particles);
        reservation* res_assets     = reservation_create(mem_map->assets);
        reservation* res_sprites    = reservation_create(mem_map->sprites);
        reservation* res_events     = reservation_create(mem_map->events);
        reservation* res_jobs       = reservation_create(mem_map->jobs);
        reservation* res_audio      = reservation_create(mem_map->audio);
        assert(res_files);
        assert(res_entities);
        assert(res_arenas);
        assert(res_arenas_lg);
        assert(res_renderer);
        assert(res_components);
        assert(res_physics);
        assert(res_tiles);
        assert(res_particles);
        assert(res_assets);
        assert(res_sprites);
        assert(res_events);
        assert(res_jobs);
        assert(res_audio);

        // the memory tool shows these
        memory_stats_register_reservation("Files",        res_files);
        memory_stats_register_reservation("Entities",     res_entities);
        memory_stats_register_reservation("Arenas",       res_arenas,    true);
        memory_stats_register_reservation("Arenas Large", res_arenas_lg, true);
        memory_stats_register_reservation("Renderer",     res_renderer);
        memory_stats_register_reservation("Components",   res_components);
        memory_stats_register_reservation("Physics",      res_physics);
        memory_stats_register_reservation("Tiles",        res_tiles);
        memory_stats_register_reservation("Particles",    res_particles);
        memory_stats_register_reservation("Assets",       res_assets);
        memory_stats_register_reservation("Sprites",      res_sprites);
        memory_stats_register_reservation("Events",       res_events);
        memory_stats_register_reservation("Jobs",         res_jobs);
        memory_stats_register_reservation("Audio",        res_audio);

        // start systems
        file_mngr_startup     (res_files);
        entity_mngr_startup   (res_entities);
        memory_mngr_startup   (res_arenas, res_arenas_lg);
        cmpnt_mngr_startup    (res_components);
        phys_mngr_startup     (res_physics);
        map_mngr_startup      (res_tiles);
        particle_mngr_startup (res_particles);
        asset_mngr_startup    (res_assets);
        sprite_mngr_startup   (res_sprites);
        event_mngr_startup    (res_events);
        job_dspchr_startup    (res_jobs);
        renderer_startup      (res_renderer);
        audio_mngr_startup    (res_audio);

        // needs the arenas, and has to be bound before any entity is created
        scene_mngr_startup    ();
    }

    IFB_ENGINE_API eng_context*
    eng_context_startup_headless(
        const eng_mem_map* mem_map) {

        global_stack_create_and_init(mem_map);

        auto eng_ctx  = global_alloc<eng_context>     ();
        auto sys_info = global_alloc<eng_system_info> ();
        assert(eng_ctx != NULL && sys_info != NULL);

        // everything else stays zeroed
        _eng_context              = eng_ctx;
        _eng_context->mem_map     = mem_map;
        _eng_context->system      = sys_info;
        _eng_context->file_mngr   = file_mngr_create();
        _eng_context->memory_mngr = memory_mngr_create();
        _eng_context->sprite_mngr = sprite_mngr_create();

        // the reservations need the page size
        system_refresh_info();

        reservation* mem_res_files        = reservation_create(mem_map->files); 
        reservation* mem_res_arenas       = reservation_create(mem_map->arenas);
        reservation* mem_res_arenas_large = reservation_create(mem_map->arenas_large);
        reservation* mem_res_sprites      = reservation_create(mem_map->sprites);

        file_mngr_startup   (mem_res_files);
        memory_mngr_startup (mem_res_arenas, mem_res_arenas_large);
        sprite_mngr_startup (mem_res_sprites);

        return(_eng_context);
    }

    inline void
    eng_context_frame_cap(void) {

        // the cap, in case the driver ignores vsync, otherwise vsync paces the frames and this never waits
        if (_eng_context->frame_timestamp != 0) {
            const u64 freq        = pfm_system_frequency();
            const u64 frame_ticks = (u64)((f64)_eng_context->seconds_per_frame * (f64)freq);
            IFB_PROFILE_SCOPE("Frame Cap");
            pfm_system_wait_until(_eng_context->frame_timestamp + frame_ticks);
        }
        _eng_context->frame_timestamp = pfm_system_timestamp();
    }

    inline void
    eng_context_update_time_and_sys_info(
        const f64 step_s) {

        system_refresh_info();
        
        // the real time since the last frame, capped so a breakpoint or a window drag doesn't become a pile of steps
        // the first frame has nothing to measure from, so it runs one step to have something to draw
        system_update_time();
        if (_eng_context->frame_count == 0) {
            _eng_context->sim_accumulator_s = step_s;
        }
        else {
            _eng_context->sim_accumulator_s += (f64)system_get_delta_time_s();
        }
    }

    inline void
    eng_context_frame_start(
        void) {

        IFB_PROFILE_SCOPE("Frame Start");
        ++_eng_context->frame_count;
        asset_mngr_update        ();
        pfm_window_frame_start   ();
        pfm_window_process_events();
        random_table_update      ();
        audio_mngr_frame_start   ();
    }
    
    inline void
    eng_context_simulate(
        const f64 step_s) {

        IFB_PROFILE_SCOPE("Simulate");

        for (
            u32 step_count = 0;
            (
                step_count < config::sim_max_steps &&
                _eng_context->sim_accumulator_s >= step_s 
            );
            ++step_count
        ) {
        
            IFB_PROFILE_SCOPE("Sim Step");
            // where everything is before this step moves it, to draw from
            cmpnt_positions_begin_step();
            renderer_begin_step();

            // scene requests from the last step take effect here, before anything runs
            scene_mngr_frame_start();

            // the game marks its entities and pushes its immediate quads again every step
            renderer_immediate_reset();
            entity_clear_drawn();

            _eng_context->game_callback(
                _eng_context->game_ctx
            );

            // simulate physics
            phys_mngr_simulate(config::sim_step_s);

            // handle events
            event_mngr_update();

            // update particles, the emitters on entities go where the physics put them
            particle_mngr_follow_entities();
            particle_mngr_update_emitters(config::sim_step_s * 1000.0f);

            _eng_context->sim_accumulator_s -= step_s;
                ++_eng_context->sim_step_count;
        }
        
        // too far behind to catch up, the game slows down for a moment instead of falling further behind
        if (_eng_context->sim_accumulator_s >= step_s) {
            _eng_context->sim_accumulator_s = 0.0;
        }
    }

    inline void
    eng_context_frame_render(
        const f64 step_s) {

        IFB_PROFILE_SCOPE("Render");

        // how far this frame is into the next step
        const f32 alpha = (f32)(_eng_context->sim_accumulator_s / step_s);

        // render graphics
        renderer_draw_buffers(alpha);

        _eng_context->render_callback();

        // before the swap, which can block on vsync
        audio_mngr_frame_end();

        // render frame
        pfm_window_frame_render();

        // the frame is on screen, tracy measures frames from here to here
        IFB_PROFILE_FRAME();
    }

    IFB_ENGINE_API bool 
    eng_context_run(void) {

        IFB_PROFILE_FUNCTION();

        // each call is one frame: input, as many fixed simulation steps as the time since the last frame needs, then a draw
        // the game, physics, and particles always move by config::sim_step_s, however fast or slow the frames are,
        // and the frame is drawn between the last two steps so motion stays smooth when the two rates don't line up

        const f64 step_s = (f64)config::sim_step_s;

        eng_context_frame_cap                ();
        eng_context_update_time_and_sys_info (step_s);
        eng_context_frame_start              ();
        eng_context_simulate                 (step_s);
        eng_context_frame_render             (step_s);

        // check if quit received
        const bool quit = pfm_window_quit_received();
        return (quit ? false : true);
    }
    
    IFB_ENGINE_API void
    eng_context_shutdown(
        void) {

        //TODO(SLD): many of the managers are missing their shutdown implementations

        // stop the workers first, their jobs can use the other systems
        job_dspchr_shutdown();

        // the audio device needs COM, so this goes before the platform
        // and its voices unpin their sounds, so it goes before the assets
        audio_mngr_shutdown();

        asset_mngr_shutdown();

        // shut down the platform context
        pfm_context_shutdown();
    }

    //--------------------------------------------------------------------
    // INTERNAL METHOD DEFINITIONS
    //--------------------------------------------------------------------

    // the number of frames started since startup, one per draw, so it goes up at the display's rate
    // the game callback runs once per simulation step, which can be zero or several times in one frame,
    // and sees the same count each time in a frame
    IFB_ENG_INTERNAL u64
    eng_context_get_frame_count(
        void) {

        assert(_eng_context);
        return(_eng_context->frame_count);
    }

    IFB_ENGINE_API ImGuiContext*
    eng_context_get_imgui(
        void) {

        ImGuiContext* ctx = ImGui::GetCurrentContext();
        assert(ctx);
        return(ctx);
    }

    IFB_ENGINE_API ImPlotContext*
    eng_context_get_implot(
        void) {

        ImPlotContext* ctx = ImPlot::GetCurrentContext();
        assert(ctx);
        return(ctx);
    }
};
