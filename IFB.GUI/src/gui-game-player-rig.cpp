#include "ifb-gui.hpp"
#include "ifb-game.hpp"
#include "ifb-engine.hpp"
#include "imgui.h"

namespace ifb {

    inline void gui_game_player_rig_jig (game_context* ctx);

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

            gui_game_player_rig_jig(game_ctx);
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
};
