#ifndef ENG_SPRITE_HPP
#define ENG_SPRITE_HPP

#include "ifb.hpp"
#include "ifb-config.hpp"
#include "eng-memory.hpp"

namespace ifb {

    //--------------------------------------------------------------------
    // DECLARATIONS 
    //--------------------------------------------------------------------
    
    struct sprite_mngr;
    struct sprite_list;
    struct sprite_list_node;
    struct sprite_atlas_builder;
    struct sprite_atlas;
    struct sprite_memory_block;
    struct sprite_memory;
    struct sprite_image_source;

    //--------------------------------------------------------------------
    // METHODS 
    //--------------------------------------------------------------------

    // sprite manager
    IFB_INTERNAL sprite_mngr*            sprite_mngr_create                           (void);
    IFB_INTERNAL void                    sprite_mngr_startup                          (reservation* res);
    IFB_INTERNAL hnd_sprite_atlas        sprite_mngr_load_atlas                       (const cchar* atlas_name_cstr);
    IFB_INTERNAL hnd_sprite_atlas        sprite_mngr_lookup_atlas                     (const cchar* atlas_name_cstr);
    IFB_INTERNAL bool                    sprite_mngr_unload_atlas                     (const hnd_sprite_atlas h_atlas);
    IFB_INTERNAL bool                    sprite_mngr_get_atlas_info                   (const hnd_sprite_atlas h_atlas, sprite_atlas_info& info);   
    IFB_INTERNAL hnd_sprite              sprite_mngr_lookup_sprite_handle             (const hnd_sprite_atlas h_atlas, const cchar*     sprite_name_cstr);
    IFB_INTERNAL u32                     sprite_mngr_lookup_sprite_index              (const hnd_sprite_atlas h_atlas, const cchar*     sprite_name_cstr);
    IFB_INTERNAL bool                    sprite_mngr_get_sprite_info_by_handle        (const hnd_sprite_atlas h_atlas, const hnd_sprite h_sprite, sprite_info& info);
    IFB_INTERNAL bool                    sprite_mngr_get_sprite_info_by_index         (const hnd_sprite_atlas h_atlas, const u32        i_sprite, sprite_info& info);
    IFB_INTERNAL image*                  sprite_mngr_get_sprite_image_by_handle       (const hnd_sprite_atlas h_atlas, const hnd_sprite h_sprite, const hnd_arena h_arena);
    IFB_INTERNAL image*                  sprite_mngr_get_sprite_image_by_index        (const hnd_sprite_atlas h_atlas, const u32        i_sprite, const hnd_arena h_arena);
    IFB_INTERNAL image*                  sprite_mngr_get_sprite_atlas_image_by_handle (const hnd_sprite_atlas h_atlas, const hnd_arena h_arena);
    IFB_INTERNAL sprite_memory*          sprite_mngr_get_memory                       (void);
    
    // sprite memory
    IFB_INTERNAL sprite_memory*          sprite_memory_create               (void);
    IFB_INTERNAL void                    sprite_memory_init                 (sprite_memory* mem, reservation* res);
    IFB_INTERNAL sprite_memory_block*    sprite_memory_alloc                (sprite_memory* mem);
    IFB_INTERNAL void                    sprite_memory_free                 (sprite_memory* mem, sprite_memory_block* block);
    IFB_INTERNAL u32                     sprite_memory_block_get_size_free  (sprite_memory_block* block);
    IFB_INTERNAL void*                   sprite_memory_block_push           (sprite_memory_block* block, const u32 size);
    IFB_INTERNAL void                    sprite_memory_block_reset          (sprite_memory_block* block);
    IFB_INTERNAL void*                   sprite_memory_block_push_all       (sprite_memory_block* block);
    
    // sprite atlas
    IFB_INTERNAL sprite_atlas*           sprite_atlas_create                     (void);
    IFB_INTERNAL void                    sprite_atlas_destroy                    (sprite_atlas* atlas);
    IFB_INTERNAL bool                    sprite_atlas_build                      (sprite_atlas* atlas, sprite_atlas_builder* builder);
    IFB_INTERNAL bool                    sprite_atlas_save_to_file               (sprite_atlas* atlas, const cchar* path);
    IFB_INTERNAL bool                    sprite_atlas_load_from_file             (sprite_atlas* atlas, const cchar* path); 
    IFB_INTERNAL sprite_atlas*           sprite_atlas_load_from_asset_db         (sprite_atlas* atlas, const cchar* name);
    IFB_INTERNAL u32                     sprite_atlas_get_sprite_count           (const sprite_atlas* atlas);
    IFB_INTERNAL const image*            sprite_atlas_get_image                  (const sprite_atlas* atlas);
    IFB_INTERNAL bool                    sprite_atlas_get_sprite_info            (const sprite_atlas* atlas, const u32 index, sprite_atlas_sprite_info& info);
    IFB_INTERNAL bool                    sprite_atlas_get_sprite_by_name         (const sprite_atlas* atlas, const cchar*     name);
    IFB_INTERNAL bool                    sprite_atlas_get_sprite_by_handle       (const sprite_atlas* atlas, const hnd_sprite hnd);
    IFB_INTERNAL bool                    sprite_atlas_get_sprite_by_index        (const sprite_atlas* atlas, const u32        index);

    // sprite builder
    IFB_INTERNAL sprite_atlas_builder*   sprite_atlas_builder_create             (void);
    IFB_INTERNAL void                    sprite_atlas_builder_destroy            (sprite_atlas_builder* builder);
    IFB_INTERNAL void                    sprite_atlas_builder_reset              (sprite_atlas_builder* builder);
    IFB_INTERNAL void                    sprite_atlas_builder_set_list           (sprite_atlas_builder* builder, sprite_list* list);
    IFB_INTERNAL void                    sprite_atlas_builder_set_source         (sprite_atlas_builder* builder, const sprite_image_source& source);
    IFB_INTERNAL const asset_name*       sprite_atlas_builder_get_sprite_name    (sprite_atlas_builder* builder, const hnd_asset h_asset);
    IFB_INTERNAL bool                    sprite_atlas_builder_pack_sprites       (sprite_atlas_builder* builder);
    IFB_INTERNAL const image*            sprite_atlas_builder_get_image          (sprite_atlas_builder* builder);
    IFB_INTERNAL const sprite_list*      sprite_atlas_builder_get_sprite_list    (sprite_atlas_builder* builder);
    IFB_INTERNAL u32                     sprite_atlas_builder_get_sprite_offset  (sprite_atlas_builder* builder, const u32 index);

    // sprite list
    IFB_INTERNAL sprite_list*            sprite_list_create                      (const hnd_arena h_arena);
    IFB_INTERNAL bool                    sprite_list_add                         (sprite_list* list, const cchar* asset_img_name, const hnd_arena h_arena);
    IFB_INTERNAL bool                    sprite_list_push                        (sprite_list* list, const hnd_asset h_asset, const u32 width, const u32 height, const hnd_arena h_arena);
    IFB_INTERNAL bool                    sprite_list_remove                      (sprite_list* list, const cchar* asset_img_name);
    IFB_INTERNAL const sprite_list_node* sprite_list_get_first                   (const sprite_list* list); 
    IFB_INTERNAL u32                     sprite_list_get_count                   (const sprite_list* list);
    IFB_INTERNAL const sprite_list_node* sprite_list_get_next                    (const sprite_list_node* node);
    IFB_INTERNAL hnd_asset               sprite_list_get_img_asset_hnd           (const sprite_list_node* node);
    IFB_INTERNAL const dimensions_2d&    sprite_list_get_img_dims                (const sprite_list_node* node);
    IFB_INTERNAL hnd_sprite_atlas        sprite_list_save_to_atlas               (const sprite_list* list, const cchar* atlas, const hnd_arena h_arena);

    //--------------------------------------------------------------------
    // DEFINITIONS 
    //--------------------------------------------------------------------

    // where the atlas builder gets its images, both return NULL if there's no image by that handle
    // what they return only has to be good until the next call
    struct sprite_image_source {
        void*              ctx;
        const asset_image* (*get_image) (void* ctx, const hnd_asset h_asset);
        const asset_name*  (*get_name)  (void* ctx, const hnd_asset h_asset);
    };

    struct sprite_list_node {
        sprite_list_node* next;
        hnd_asset         h_img_asset;
        dimensions_2d     img_dims;
    };

    struct sprite_list {
        sprite_list_node* first; 
        sprite_list_node* last; 
    };
    
    struct sprite_atlas {
        sprite_memory_block* mem_block;
        const image*         img;
        struct {
            hnd_sprite*      array_handles;
            asset_name*      array_name;
            dimensions_2d*   array_dims;
            u32*             array_offset;
            u32              sprite_count;
        } header;
    };
};
#endif //ENG_SPRITE_HPP
