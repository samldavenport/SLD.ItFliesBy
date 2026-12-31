#include "ifb-gui.hpp"
#include "ifb-game.hpp"
#include "ifb-engine.hpp"
#include "imgui.h"

namespace ifb {

    // how fast jig can be told to execute a maneuver, in tiles per second
    static constexpr u32 GUI_JIG_MANEUVER_SPEED_MIN = 1;
    static constexpr u32 GUI_JIG_MANEUVER_SPEED_MAX = 20;

    // how many times jig can be told to cross the screen
    static constexpr u32 GUI_JIG_ZOOMIES_COUNT_MIN = 1;
    static constexpr u32 GUI_JIG_ZOOMIES_COUNT_MAX = 20;

    // how many somersaults jig can be told to do, and how big, in tiles
    static constexpr u32 GUI_JIG_SOMERSAULT_COUNT_MIN  = 1;
    static constexpr u32 GUI_JIG_SOMERSAULT_COUNT_MAX  = 20;
    static constexpr f32 GUI_JIG_SOMERSAULT_RADIUS_MIN = 0.25f;
    static constexpr f32 GUI_JIG_SOMERSAULT_RADIUS_MAX = 3.0f;

    inline void gui_game_player_rig_jig          (game_context* ctx);
    inline void gui_game_player_rig_jig_navigate (game_context* ctx);
    inline void gui_game_player_rig_jig_zoomies  (game_context* ctx);
    inline void gui_game_player_rig_jig_somersault (game_context* ctx);

    IFB_INTERNAL void
    gui_game_player_rig(
        bool&               is_open,
        game_context* game_ctx) {

        const game_player_rig* player_rig = game_ctx->player_rig;
        const game_map*        map        = game_ctx->map;

        if (!is_open) return;

        // the active scene doesn't have one, or the game is between scenes
        if (player_rig == NULL || map == NULL) {
            if (ImGui::Begin(_gui_str->menu_game_item_player_rig, &is_open)) {
                ImGui::TextUnformatted("The active scene has no player rig");
            }
            ImGui::End();
            return;
        }

        if (ImGui::Begin(_gui_str->menu_game_item_player_rig, &is_open)) {

            ImGui::SeparatorText("Connor");
          
            const u32 col_property = 0;
            const u32 col_value    = 1;

            // get map coordinates
            cmpnt_map_coords coords;
            const bool did_find = eng_map_get_entity_coords(
                map->eng_hnd,
                player_rig->connor.id,
                coords
            );

            if (ImGui::BeginTable("tbl-player-rig-connor", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
               

                // entity id
                ImGui::TableNextRow        ();
                ImGui::TableSetColumnIndex (col_property);
                ImGui::TextUnformatted     ("Entity ID");
                ImGui::TableSetColumnIndex (col_value);
                ImGui::Text                ("%08X", player_rig->connor.id.val);

                // map coordinates
                ImGui::TableNextRow        ();
                ImGui::TableSetColumnIndex (col_property);
                ImGui::TextUnformatted     ("Map Coordinates");
                ImGui::TableSetColumnIndex (col_value);
                if (did_find) {
                    ImGui::Text            ("Row: %.2f, Col: %.2f", coords.row_z, coords.col_x);
                }
                else {
                    ImGui::TextUnformatted ("N/A");
                }
                
                

                ImGui::EndTable();
            }

            if (player_rig->has_jig) {
                gui_game_player_rig_jig            (game_ctx);
                gui_game_player_rig_jig_navigate   (game_ctx);
                gui_game_player_rig_jig_zoomies    (game_ctx);
                gui_game_player_rig_jig_somersault (game_ctx);
            }
            else {
                ImGui::SeparatorText   ("Jig");
                ImGui::TextUnformatted ("The active scene's player rig doesn't have Jig");
            }
        }
        ImGui::End();
    }

    inline void
    gui_game_player_rig_jig(
        game_context* ctx) {

        ImGui::SeparatorText("Jig");

        // the game's functions are static to the game, so the gui sets the fields directly
        game_jig& jig = ctx->player_rig->jig;
        ImGui::Checkbox("Is Following", &jig.is_following);
        ImGui::Checkbox("Is Facing",    &jig.is_facing);
    }

    inline void
    gui_game_player_rig_jig_navigate(
        game_context* ctx) {

        ImGui::SeparatorText("Jig Navigate");

        // where he's told to go, it starts on the center of the first tile
        static f32 row_z = 0.5f;
        static f32 col_x = 0.5f;
        static u32 speed = 3;

        game_jig&     jig   = ctx->player_rig->jig;
        const hnd_map h_map = ctx->map->eng_hnd;

        u32 map_rows = 0;
        u32 map_cols = 0;
        const bool has_map = eng_map_get_dimensions(h_map, map_rows, map_cols);

        ImGui::InputFloat   ("Row",   &row_z, 1.0f, 1.0f, "%.2f");
        ImGui::InputFloat   ("Col",   &col_x, 1.0f, 1.0f, "%.2f");
        ImGui::SliderScalar ("Speed", ImGuiDataType_U32, &speed, &GUI_JIG_MANEUVER_SPEED_MIN, &GUI_JIG_MANEUVER_SPEED_MAX, "%u tiles/s", ImGuiSliderFlags_AlwaysClamp);

        // keep him on the map, the maps aren't all the same size
        if (has_map) {
            if (!(row_z >= 0.0f))       row_z = 0.0f;
            if (!(col_x >= 0.0f))       col_x = 0.0f;
            if (row_z > (f32)map_rows)  row_z = (f32)map_rows;
            if (col_x > (f32)map_cols)  col_x = (f32)map_cols;
        }

        // this turns following and facing off, the checkboxes above turn them back on
        ImGui::BeginDisabled(!has_map);
        if (ImGui::Button("Navigate")) {
            jig.navigate_request.map_coords.h_map = h_map;
            jig.navigate_request.map_coords.col_x = col_x;
            jig.navigate_request.map_coords.lvl_y = 0.0f;
            jig.navigate_request.map_coords.row_z = row_z;
            jig.navigate_request.speed            = speed;
            jig.navigate_request.is_requested     = true;
        }
        ImGui::EndDisabled();

        const bool is_navigating = (jig.maneuver.type.val == game_jig_maneuver_e_navigate_to);
        ImGui::SameLine();
        ImGui::TextUnformatted(is_navigating ? "Navigating" : "Not navigating");
    }

    inline void
    gui_game_player_rig_jig_zoomies(
        game_context* ctx) {

        ImGui::SeparatorText("Jig Zoomies");

        static u32 count = 3;
        static u32 speed = 10;

        game_jig& jig = ctx->player_rig->jig;

        // the navigate section has a speed too, so these need their own ids
        ImGui::PushID("jig-zoomies");

        ImGui::SliderScalar ("Count", ImGuiDataType_U32, &count, &GUI_JIG_ZOOMIES_COUNT_MIN,  &GUI_JIG_ZOOMIES_COUNT_MAX,  "%u",         ImGuiSliderFlags_AlwaysClamp);
        ImGui::SliderScalar ("Speed", ImGuiDataType_U32, &speed, &GUI_JIG_MANEUVER_SPEED_MIN, &GUI_JIG_MANEUVER_SPEED_MAX, "%u tiles/s", ImGuiSliderFlags_AlwaysClamp);

        // this turns following and facing off until he's done
        if (ImGui::Button("Zoomies")) {
            jig.zoomies_request.count        = count;
            jig.zoomies_request.speed        = speed;
            jig.zoomies_request.is_requested = true;
        }

        // the takeoff is 0, then the crossings, then the way back
        const u32 finished = jig.maneuver.accum;
        ImGui::SameLine();
        if      (jig.maneuver.type.val != game_jig_maneuver_e_zoomies) ImGui::TextUnformatted ("Not zooming");
        else if (finished == 0)                                        ImGui::TextUnformatted ("Taking off");
        else if (finished <= jig.maneuver.data.zoomies.count)          ImGui::Text            ("Crossing %u of %u", finished, jig.maneuver.data.zoomies.count);
        else                                                           ImGui::TextUnformatted ("Heading back");

        ImGui::PopID();
    }

    inline void
    gui_game_player_rig_jig_somersault(
        game_context* ctx) {

        ImGui::SeparatorText("Jig Somersault");

        static u32 count  = 2;
        static u32 speed  = 5;
        static f32 radius = 0.75f;

        game_jig& jig = ctx->player_rig->jig;

        // the other sections have a count and speed too, so these need their own ids
        ImGui::PushID("jig-somersault");

        ImGui::SliderScalar ("Count",  ImGuiDataType_U32, &count, &GUI_JIG_SOMERSAULT_COUNT_MIN, &GUI_JIG_SOMERSAULT_COUNT_MAX, "%u",         ImGuiSliderFlags_AlwaysClamp);
        ImGui::SliderScalar ("Speed",  ImGuiDataType_U32, &speed, &GUI_JIG_MANEUVER_SPEED_MIN,   &GUI_JIG_MANEUVER_SPEED_MAX,   "%u tiles/s", ImGuiSliderFlags_AlwaysClamp);
        ImGui::SliderFloat  ("Radius", &radius, GUI_JIG_SOMERSAULT_RADIUS_MIN, GUI_JIG_SOMERSAULT_RADIUS_MAX, "%.2f tiles", ImGuiSliderFlags_AlwaysClamp);

        // this turns following and facing off until he's done
        if (ImGui::Button("Somersault")) {
            jig.somersault_request.count        = count;
            jig.somersault_request.speed        = speed;
            jig.somersault_request.radius       = radius;
            jig.somersault_request.is_requested = true;
        }

        ImGui::SameLine();
        if (jig.maneuver.type.val == game_jig_maneuver_e_somersault) ImGui::Text("Somersault %u of %u", jig.maneuver.accum + 1, jig.maneuver.data.somersault.count);
        else                                                         ImGui::TextUnformatted("Not somersaulting");

        ImGui::PopID();
    }
};
