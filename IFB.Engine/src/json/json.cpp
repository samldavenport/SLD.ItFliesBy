#pragma once

#include <cassert>
#include <rapidjson/document.h>
#include "file-common.cpp"
#include "file-ro.cpp"
#include "ifb.hpp"
#include "memory-arena.cpp"
#include "rapidjson/allocators.h"
#include "rapidjson/encodings.h"
#include "eng-file.hpp"
#include "eng-json.hpp"
#include "eng-memory.hpp"

namespace ifb {

    //--------------------------------------------------------------------
    // DEFINITIONS 
    //--------------------------------------------------------------------
    
    struct json_allocator {
        hnd_arena memory;
        static constexpr bool kNeedFree = false;

        void*
        Malloc(size_t size) {
            void* mem = arena_push(memory, size);
            return(mem);
        }

        void*
        Realloc(
            void*  original_ptr,
            size_t original_size,
            size_t new_size) {

            if (new_size == 0) {
                return(NULL);
            }

            void* new_ptr = arena_push(memory, new_size);

            if (original_ptr) {
                
                const u32 move_size = original_size < new_size
                    ? original_size
                    : new_size;

                (void)memmove(
                    new_ptr,
                    original_ptr,
                    move_size
                );
            }

            return(new_ptr);
        }
           
        static void
        Free(void* ptr) {
            //NOP
        }
    };

    using json_dom_allocator    = rapidjson::MemoryPoolAllocator<json_allocator>; 
    using json_generic_document = rapidjson::GenericDocument<rapidjson::UTF8<>, json_dom_allocator, json_allocator>;
    using json_itr_base         = rapidjson::Value::ValueIterator;
    using json_obj_base         = rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<ifb::json_allocator>>;
    using json_arr_base         = rapidjson::GenericArray<true, json_obj_base>;

    struct json_doc {
        json_allocator        allocator;
        json_dom_allocator    dom_allocator;
        json_generic_document base;
    };

    struct json_obj : json_obj_base { };
    struct json_arr : json_obj_base { };
    struct json_itr;

    //--------------------------------------------------------------------
    // DOCUMENT METHODS 
    //--------------------------------------------------------------------
    
    IFB_INTERNAL json_doc*
    json_doc_create(
        const hnd_arena       a,
        const u32    json_cstr_length,
        const cchar* json_cstr_ptr) {

        assert(a                != NULL);
        assert(json_cstr_length != 0);
        assert(json_cstr_ptr    != NULL);
    
        auto doc = arena_push<json_doc>(a); 
        assert(doc != NULL);
  
        doc->allocator.memory = a;

        new (&doc->dom_allocator) json_dom_allocator(
            RAPIDJSON_ALLOCATOR_DEFAULT_CHUNK_CAPACITY,
            &doc->allocator
        );

        new (&doc->base)
        json_generic_document(
            &doc->dom_allocator,
            1024,
            &doc->allocator
        );  
      
        doc->base.Parse(json_cstr_ptr, json_cstr_length);

        // the getters expect an object at the root, so anything else fails here
        // the document's memory stays in the arena for the caller to revert
        if (doc->base.HasParseError() || !doc->base.IsObject()) {
            return(NULL);
        }

        return(doc);
    }
    
    IFB_INTERNAL void 
    json_doc_validate(
        const json_doc* doc) {

        assert(doc);
        assert(doc->base.IsObject());
    }

    IFB_INTERNAL const json_obj*
    json_doc_get_root(
        const json_doc* doc) {

        json_doc_validate(doc);

        // the document is the root value
        const json_obj_base* root = &doc->base;
        return((const json_obj*)root);
    }

    IFB_INTERNAL const json_obj*
    json_doc_get_obj(
        const json_doc* doc,
        const cchar*    name) {

        json_doc_validate(doc);
        assert(name);

        auto member = doc->base.FindMember(name);

        if (member == doc->base.MemberEnd()) return(NULL);
        if (!member->value.IsObject())       return(NULL);

        return((const json_obj*)&member->value);
    }

    IFB_INTERNAL const json_arr*
    json_doc_get_arr(
        const json_doc* doc,
        const cchar*    name) {

        json_doc_validate(doc);
        assert(name);

        auto member = doc->base.FindMember(name);
        
        if (member == doc->base.MemberEnd()) return(NULL);
        if (!member->value.IsArray())        return(NULL);

        return((const json_arr*)&member->value);
    }

    IFB_INTERNAL const cchar*
    json_doc_get_cstr(
        const json_doc* doc,
        const cchar*    name) {

        json_doc_validate(doc);
        assert(name);

        const bool can_get = (
            doc->base.HasMember(name) &&
            doc->base[name].IsString()
        );

        return(doc->base[name].GetString()); 
    }
   
    IFB_INTERNAL bool
    json_doc_get_bool(
        const json_doc* doc,
        const cchar*    name) {

        json_doc_validate(doc);
        assert(name);

        const bool is_bool = (
            doc->base.HasMember(name) &&
            doc->base[name].IsBool()
        );

        assert(is_bool);

        return(doc->base[name].GetBool());
    }  

    IFB_INTERNAL u32 
    json_doc_get_u32(
        const json_doc* doc,
        const cchar*    name) {

        assert(doc);
        assert(name);

        bool is_u32 = true;
        is_u32 &= doc->base.HasMember(name); 
        is_u32 &= doc->base[name].IsUint();
        assert(is_u32);

        return(doc->base[name].GetUint());
    }

    IFB_INTERNAL s32 
    json_doc_get_s32(
        const json_doc* doc,
        const cchar*    name) {

        assert(doc);
        assert(name);

        const bool is_s32 = (
            doc->base.HasMember(name) &&
            doc->base[name].IsInt()
        );

        assert(is_s32);

        return(doc->base[name].GetInt());
    } 

    IFB_INTERNAL u64 
    json_doc_get_u64(
        const json_doc* doc,
        const cchar*    name){

        assert(doc);
        assert(name);

        const bool can_get = (
            doc->base.HasMember(name) &&
            doc->base[name].IsInt64()
        );

        assert(can_get);

        return(doc->base[name].GetUint64());
    }

    IFB_INTERNAL s64 
    json_doc_get_s64(
        const json_doc* doc,
        const cchar*    name) {

        assert(doc);
        assert(name);

        const bool can_get = (
            doc->base.HasMember(name) &&
            doc->base[name].IsInt64()
        );

        assert(can_get);

        return(doc->base[name].IsInt64());
    }

    IFB_INTERNAL f32 
    json_doc_get_f32(
        const json_doc* doc,
        const cchar*    name) {

        assert(doc);
        assert(name);

        const bool can_get = (
            doc->base.HasMember(name) &&
            doc->base[name].IsFloat()
        );

        assert(can_get);

        return(doc->base[name].GetFloat());
    }

    IFB_INTERNAL f64 
    json_doc_get_f64(
        const json_doc* doc,
        const cchar*    name) {

        assert(doc);
        assert(name);

        const bool can_get = (
            doc->base.HasMember(name) &&
            doc->base[name].IsDouble()
        );

        assert(can_get);

        return(doc->base[name].GetDouble());
    }
    
    //--------------------------------------------------------------------
    // OBJECT METHODS 
    //--------------------------------------------------------------------
    
    IFB_INTERNAL const json_obj*
    json_obj_get_obj(
        const json_obj* obj,
        const cchar*       name) {

        assert(obj  != NULL);
        assert(name != NULL);

        auto member = obj->FindMember(name);

        if (member == obj->MemberEnd()) return(NULL);
        if (!member->value.IsObject())  return(NULL);

        return((const json_obj*)&member->value);
    }
    
    IFB_INTERNAL const json_arr*
    json_obj_get_arr(
        const json_obj* obj,
        const cchar*    name) {

        assert(obj);
        assert(name);

        auto member = obj->FindMember(name);
        
        if (member == obj->MemberEnd()) return(NULL);
        if (!member->value.IsArray())   return(NULL);

        return((const json_arr*)&member->value);
    }
    
    IFB_INTERNAL const cchar* 
    json_obj_get_cstr(
        const json_obj* obj,
        const cchar*    name) {

        assert(obj  != NULL);
        assert(name != NULL);

        const bool can_get = (
            obj->HasMember(name) &&
            (*obj)[name].IsString()
        );
        if (!can_get) return(NULL);

        return((*obj)[name].GetString());
    }

    IFB_INTERNAL bool
    json_obj_get_bool(
        const json_obj* obj,
        const cchar*    name) {

        assert(obj  != NULL);
        assert(name != NULL);

        const bool can_get = (
            obj->HasMember(name) &&
            (*obj)[name].IsBool()
        );

        assert(can_get);

        return((*obj)[name].GetBool());
    } 

    IFB_INTERNAL u32 
    json_obj_get_u32(
        const json_obj* obj,
        const cchar*    name) {

        assert(obj  != NULL);
        assert(name != NULL);

        const bool can_get = (
            obj->HasMember(name) &&
            (*obj)[name].IsNumber()
        );

        assert(can_get);

        return((*obj)[name].GetUint());
    }

    IFB_INTERNAL bool
    json_obj_has_member(
        const json_obj* obj,
        const cchar*    name) {

        assert(obj  != NULL);
        assert(name != NULL);

        return(obj->HasMember(name));
    }

    IFB_INTERNAL bool
    json_obj_try_get_u32(
        const json_obj* obj,
        const cchar*    name,
        u32&            val) {

        assert(obj  != NULL);
        assert(name != NULL);

        auto member = obj->FindMember(name);
        if (member == obj->MemberEnd()) return(false);
        if (!member->value.IsUint())    return(false);

        val = member->value.GetUint();
        return(true);
    }

    IFB_INTERNAL bool
    json_obj_try_get_f32(
        const json_obj* obj,
        const cchar*    name,
        f32&            val) {

        assert(obj  != NULL);
        assert(name != NULL);

        // any number works, so 1 is as good as 1.0
        auto member = obj->FindMember(name);
        if (member == obj->MemberEnd()) return(false);
        if (!member->value.IsNumber())  return(false);

        val = (f32)member->value.GetDouble();
        return(true);
    }

    IFB_INTERNAL bool
    json_obj_try_get_cstr(
        const json_obj* obj,
        const cchar*    name,
        const cchar*&   val) {

        assert(obj  != NULL);
        assert(name != NULL);

        auto member = obj->FindMember(name);
        if (member == obj->MemberEnd()) return(false);
        if (!member->value.IsString())  return(false);

        val = member->value.GetString();
        return(true);
    }
    
    IFB_INTERNAL s32 
    json_obj_get_s32(
        const json_obj* obj,
        const cchar*    name) {

        assert(obj  != NULL);
        assert(name != NULL);

        const bool can_get = (
            obj->HasMember(name) &&
            (*obj)[name].IsNumber()
        );

        assert(can_get);
            
        return((*obj)[name].GetInt());
    }

    IFB_INTERNAL u64 
    json_obj_get_u64(
        const json_obj* obj,
        const cchar*    name) {
   
        assert(obj  != NULL);
        assert(name != NULL);

        const bool can_get = (
            obj->HasMember(name) &&
            (*obj)[name].IsNumber()
        );

        assert(can_get);

        return((*obj)[name].GetUint64());
    }

    IFB_INTERNAL s64
    json_obj_get_s64(
        const json_obj* obj,
        const cchar*    name) {

        assert(obj  != NULL);
        assert(name != NULL);

        const bool can_get = (
            obj->HasMember(name) &&
            (*obj)[name].IsNumber()
        );

        assert(can_get);

        return((*obj)[name].GetInt64());
    }

    IFB_INTERNAL f32 
    json_obj_get_f32(
        const json_obj* obj,
        const cchar*    name) {

        assert(obj  != NULL);
        assert(name != NULL);

        const bool can_get = (
            obj->HasMember(name) &&
            (*obj)[name].IsFloat()
        );

        assert(can_get);
            
        return((*obj)[name].GetFloat());
    }

    IFB_INTERNAL f64 
    json_obj_get_f64(
        const json_obj* obj,
        const cchar*    name) {

        assert(obj  != NULL);
        assert(name != NULL);

        const bool can_get = (
            obj->HasMember(name) &&
            (*obj)[name].IsDouble()
        );

        assert(can_get);

        return((*obj)[name].GetDouble());
    }

    //--------------------------------------------------------------------
    // ARRAY METHODS
    //--------------------------------------------------------------------
    
    IFB_INTERNAL u32
    json_arr_get_count(
        const json_arr* arr) {

        assert(arr && arr->IsArray());
        auto arr_base = arr->GetArray();

        return(arr_base.Size());
    }

    IFB_INTERNAL bool
    json_arr_try_get_s32(
        const json_arr* arr,
        const u32       index,
        s32&            val) {

        assert(arr && arr->IsArray());

        if (index >= json_arr_get_count(arr)) return(false);

        const auto& inst = (*arr)[index];
        if (!inst.IsInt()) return(false);

        val = inst.GetInt();
        return(true);
    }

    IFB_INTERNAL bool
    json_arr_try_get_f32(
        const json_arr* arr,
        const u32       index,
        f32&            val) {

        assert(arr && arr->IsArray());

        if (index >= json_arr_get_count(arr)) return(false);

        // any number works, so 1 is as good as 1.0
        const auto& inst = (*arr)[index];
        if (!inst.IsNumber()) return(false);

        val = (f32)inst.GetDouble();
        return(true);
    }

    IFB_INTERNAL bool
    json_arr_try_get_cstr(
        const json_arr* arr,
        const u32       index,
        const cchar*&   val) {

        assert(arr && arr->IsArray());

        if (index >= json_arr_get_count(arr)) return(false);

        const auto& inst = (*arr)[index];
        if (!inst.IsString()) return(false);

        val = inst.GetString();
        return(true);
    }
    
    IFB_INTERNAL const json_obj*
    json_arr_get_obj(
        const json_arr* arr,
        const u32       index) {
    
        assert(arr && arr->IsArray()); 

        const u32 count = json_arr_get_count(arr);
        assert(index < count);

        const auto&     inst   = (*arr)[index]; 
        const bool      is_obj = inst.IsObject(); 
        const json_obj* obj    = is_obj ? (json_obj*)&inst : NULL;

        return(obj);
    }

    IFB_INTERNAL const cchar*
    json_arr_get_cstr(
        const json_arr* arr,
        const u32       index) {

        assert(arr && arr->IsArray()); 

        const u32 count = json_arr_get_count(arr);
        assert(index < count);

        const auto& inst   = (*arr)[index]; 
        const bool  is_str = inst.IsString(); 

        assert(is_str);

        return(inst.GetString());
    }
    
    IFB_INTERNAL bool
    json_arr_get_bool(
        const json_arr* arr,
        const u32       index) {

        assert(arr && arr->IsArray()); 

        const u32 count = json_arr_get_count(arr);
        assert(index < count);

        const auto& inst    = (*arr)[index]; 
        const bool  is_bool = inst.IsBool(); 

        assert(is_bool);

        return(inst.GetBool());
    } 

    IFB_INTERNAL u32 
    json_arr_get_u32(
        const json_arr* arr,
        const u32       index) {

        assert(arr && arr->IsArray()); 

        const u32 count = json_arr_get_count(arr);
        assert(index < count);

        const auto& inst   = (*arr)[index]; 
        const bool  is_u32 = inst.IsUint(); 

        assert(is_u32);

        return(inst.GetUint());
    }

    IFB_INTERNAL s32 
    json_arr_get_s32(
        const json_arr* arr,
        const u32       index) {

        assert(arr && arr->IsArray()); 

        const u32 count = json_arr_get_count(arr);
        assert(index < count);

        const auto& inst   = (*arr)[index]; 
        const bool  is_u32 = inst.IsInt(); 

        assert(is_u32);

        return(inst.GetInt());
    }

    IFB_INTERNAL u64 
    json_arr_get_u64(
        const json_arr* arr,
        const u32       index) {

        assert(arr && arr->IsArray()); 

        const u32 count = json_arr_get_count(arr);
        assert(index < count);

        const auto& inst   = (*arr)[index]; 
        const bool  is_u64 = inst.IsUint64(); 

        assert(is_u64);

        return(inst.GetUint64());
    }

    IFB_INTERNAL s64 
    json_arr_get_s64(
        const json_arr* arr,
        const u32       index) {

        assert(arr && arr->IsArray()); 

        const u32 count = json_arr_get_count(arr);
        assert(index < count);

        const auto& inst   = (*arr)[index]; 
        const bool  is_s64 = inst.IsInt64(); 

        assert(is_s64);

        return(inst.GetInt64());
    }

    IFB_INTERNAL f32 
    json_arr_get_f32(
        const json_arr* arr,
        const u32       index,
        f64&            val) {

        assert(arr && arr->IsArray()); 

        const u32 count = json_arr_get_count(arr);
        assert(index < count);

        const auto& inst   = (*arr)[index]; 
        const bool  is_f32 = inst.IsFloat(); 

        assert(is_f32);

        return(inst.GetFloat());
    }

    IFB_INTERNAL bool
    json_arr_get_f64(
        const json_arr* arr,
        const u32       index,
        f64&            val) {

        assert(arr && arr->IsArray()); 

        const u32 count = json_arr_get_count(arr);
        assert(index < count);

        const auto& inst   = (*arr)[index]; 
        const bool  is_f64 = inst.IsDouble(); 

        if (is_f64) {
            val = inst.GetDouble();
        }

        return(is_f64);
    }
   
    IFB_INTERNAL void
    json_test(
        void) {

        // get arena
        hnd_arena a = arena_alloc();
        assert(a != NULL);

        // read the json data
        const hnd_file json_hnd = file_ro_open_existing("test.json");
        const u32         size     = file_get_size(json_hnd);
        const cchar*      data     = file_read(json_hnd, size);    

        // create the document
        json_doc* doc = json_doc_create(a, size, data);
        u32 version = json_doc_get_u32(doc, "version");

        // read nested objects
        const json_obj* settings   = json_doc_get_obj(doc,      "settings");
        const json_obj* resolution = json_obj_get_obj(settings, "resolution");
        const json_obj* test_obj   = json_obj_get_obj(settings, "test-obj");
        assert(settings   != NULL);
        assert(resolution != NULL);
        assert(test_obj   == NULL);
       
        // get object values
        u32 width  = json_obj_get_u32(resolution, "width");
        u32 height = json_obj_get_u32(resolution, "height");
        assert(width  == 1920);
        assert(height == 1080);

        // get string
        const char* name = json_doc_get_cstr(doc, "name"); 

        // get array count
        const json_arr* items = json_doc_get_arr(doc, "items"); 
        assert(items);
        const u32 items_count = json_arr_get_count(items);
        assert(items_count == 2);

        // get the second element
        const json_obj* item_1 = json_arr_get_obj(items, 1);
        assert(item_1);

        // get the second element properties 
        const cchar* item_1_name = json_obj_get_cstr(item_1, "name");
        assert(item_1_name != NULL);

        
        file_close(json_hnd);
        arena_free(a);
   
    }
};
