#ifndef RESOURCE_TYPES_H
#define RESOURCE_TYPES_H


#include <stdalign.h>

#include "filesystem.h"
#include "game_enums.h"
#include "hash_map.h"
#include "material_types.h"
#include "resource_import_types.h"
#include "ring_queue.h"
#include "runtime_registry.h"
#include "sprite_type.h"

#include "transforms.h"
#include "ui_chaos_structs_enums.h"
#include "ui_types.h"
#include "UUID.h"


///////////////// PATHS  //////////////////////

#define IMPORT_PATH_NO_SLASH "../z_assets"
#define IMPORT_PATH_SLASH "../z_assets/"

#define IMPORT_RESOURCE_PATH "../z_assets/asset_list"
#define IMPORT_TEXTURE_PATH "../z_assets/textures"
#define IMPORT_FONTS_PATH "../z_assets/msdf_fonts"
#define IMPORT_MESH_PATH "../z_assets/mesh"
#define IMPORT_AUDIO_PATH "../z_assets/audio"

#define ENGINE_PATH_NO_SLASH "../z_assets_engine"
#define ENGINE_PATH_SLASH "../z_assets_engine/"

#define ENGINE_RESOURCE_PATH "../z_assets_engine/asset_list/"
#define ENGINE_TEXTURE_PATH "../z_assets_engine/texture/"
#define ENGINE_FONTS_PATH "../z_assets_engine/fonts/"
#define ENGINE_MESH_PATH "../z_assets_engine/mesh/"
#define ENGINE_SK_MESH_PATH "../z_assets_engine/skinned_mesh/"
#define ENGINE_SHADER_PATH "../z_assets_engine/shader/"
#define ENGINE_SHADER_PATH_NO_SLASH "../z_assets_engine/shader"
#define ENGINE_MATERIAL_PATH "../z_assets_engine/material/"
#define ENGINE_MATERIAL_PATH_NO_SLASH "../z_assets_engine/material"
#define ENGINE_AUDIO_PATH "../z_assets_engine/audio/"
#define ENGINE_PARTICLE_PATH "../z_assets_engine/particle/"
#define ENGINE_PARTICLE_EFFECT_PATH "../z_assets_engine/particle/particle_effect"
#define ENGINE_PARTICLE_EMITTER_PATH "../z_assets_engine/particle/particle_emitter"

#define ENGINE_SCENE_PATH "../z_assets_engine/particle/particle_emitter"


#define ENGINE_TEXTURE_EXTENSION ".mtex"
#define ENGINE_FONTS_EXTENSION ".mfont"
#define ENGINE_MESH_EXTENSION ".mmesh"
#define ENGINE_SKMESH_EXTENSION ".mskin"
#define ENGINE_SHADER_EXTENSION ".mshade"
#define ENGINE_MATERIAL_EXTENSION ".mmat"
#define ENGINE_AUDIO_EXTENSION ".maudio"
#define ENGINE_PARTICLE_EFFECT_EXTENSION ".mparticle"
#define ENGINE_PARTICLE_EMITTER_EXTENSION ".memitter"

const char* source_asset_texture_ext[] = {
    ".png",
    ".jpeg",
    ".jpg",
};


const char* source_asset_mesh_ext[] = {
    ".gltf",
};

const char* source_asset_extension_c_string_array[] = {
    //texture
    ".png",
    ".jpeg",
    ".jpg",

    //NOTE: we dont actually want to handle this automatically
    // font
    // ".msdf"

    //mesh
    ".gltf"

    //audio
    ".wave"
    ".mp3"
    //TODO: add other stuff


};


MINLINE bool c_string_is_source_texture_extension(const char* path)
{
    for (u32 i = 0; i < ARRAY_SIZE(source_asset_texture_ext); i++)
    {
        if (c_string_path_is_extension(path, source_asset_texture_ext[i]))
        {
            return true;
        }
    }

    return false;
}


MINLINE bool c_string_is_engine_texture_extension(const char* path)
{
    return c_string_path_is_extension(path, ENGINE_TEXTURE_EXTENSION);
}

MINLINE bool c_string_is_source_asset_extension(const char* path)
{
    for (u32 i = 0; i < ARRAY_SIZE(source_asset_extension_c_string_array); i++)
    {
        if (c_string_path_is_extension(path, source_asset_extension_c_string_array[i]))
        {
            return true;
        }
    }

    return false;
}


///////////////// RESOURCES VERSIONS //////////////////////
#define TEXTURE_VERSION 1
#define FONTS_VERSION 1
#define MESH_VERSION 1
#define SKMESH_VERSION 1
#define SHADER_VERSION 1
#define MATERIAL_VERSION 1
#define MATERIAL_INSTANCE_VERSION 1
#define AUDIO_EXTENSION_VERSION 1
#define PARTICLE_EFFECT_VERSION 1
#define PARTICLE_EMITTER_VERSION 1

//
#define MAX_ASSETS_STRINGS 5000u

///////////////// RESOURCES COUNTS //////////////////////
#define MAX_MESH_COUNT 1024u

// TODO: this is likely to be way lower, since our game only loads in like 20 skinned models at any given time
#define MAX_SKINNED_MESH_COUNT 1024u

#define MAX_TRANSFORM_COUNT (MAX_MESH_COUNT + MAX_SKINNED_MESH_COUNT)

#define MAX_PARTICLE_COUNT 1000
#define MAX_PARTICLE_EMITTER_COUNT 100
#define MAX_PARTICLE_EFFECTS_COUNT 10


#define MATERIAL_BUFFER_SIZE (MB(4))
#define MATERIAL_FALLBACK_BLOB_SIZE 1024


//FONT/TEXT
//NOTE: this should realy be 40, but looks nicer as 32, im doing something wierd cause its casuing text padding
#define DEFAULT_FONT_CREATION_SIZE 32.0f
#define GLYPH_LENGTH 96u
#define GLYPH_START 32u
#define GLYPH_END 128u

#define MAX_MATERIAL_COUNT 100u
#define MAX_SHADER_COUNT 100u

#define MAX_SPRITE_COUNT 1024u
#define MAX_SPRITE_TRANSIENT_COUNT 1024u

#define MAX_TEXTURE_COUNT 1024u
#define MAX_FONT_COUNT 16u

#define MAX_TEXTURE_MEMORY_CPU MB(512)
#define MAX_MESH_MEMORY_CPU MB(512)


///////////////// RESOURCES AND HANDLES //////////////////////

#define INVALID_HANDLE 0

typedef struct Texture_Handle
{
    u32 handle;
    u32 generation;
} Texture_Handle;


//Renderpass || translucency || Blend || Mesh Type
typedef u64 Shader_Sort_Key;

typedef u32 Shader_Pipeline_Hash;

typedef struct Material_Handle
{
    // Material_Key material_id;
    u32 handle;
    u32 generation;
} Material_Handle;


typedef struct Material_Record_Handle
{
    // Material_Key material_id;
    u32 handle;
    u32 generation;
} Material_Record_Handle;

typedef struct Shader_Handle
{
    u32 handle;
} Shader_Handle;

typedef struct Camera_Handle
{
    u32 handle;
} Camera_Handle;

typedef struct Transform_Handle
{
    u32 handle;
    u32 gen;
} Transform_Handle;

typedef struct Mesh_Handle
{
    u32 handle;
    u32 generation;
} Mesh_Handle;


typedef struct Skinned_Mesh_Handle
{
    u32 handle;
    u32 generation;
} Skinned_Mesh_Handle;


typedef struct Sprite_Handle
{
    u32 handle;
    u32 gen;
} Sprite_Handle;

typedef struct Animation_Handle
{
    u32 handle;
    u32 gen;
} Animation_Handle;

typedef struct Particle_Emitter_Handle
{
    u32 handle;
    u32 generation;
} Particle_Emitter_Handle;

typedef struct Particle_Effect_Handle
{
    u32 handle;
    u32 generation;
} Particle_Effect_Handle;

///////////////// ASSETS  //////////////////////

typedef enum Asset_Load_State
{
    ASSET_LOAD_STATE_UNLOADED,
    ASSET_LOAD_STATE_LOADING,
    ASSET_LOAD_STATE_UPLOADING,
    ASSET_LOAD_STATE_READY,
    ASSET_LOAD_STATE_FAILED,
    ASSET_LOAD_STATE_MAX,
} Asset_Load_State;

typedef enum Asset_Type
{
    ASSET_TEXTURE,
    ASSET_FONT,
    ASSET_SPRITE,
    ASSET_STATIC_MESH,
    ASSET_SKINNED_MESH,
    ASSET_AUDIO,
    ASSET_SHADER,
    ASSET_MATERIAL,
    ASSET_SCENE,
    ASSET_PARTICLE_EFFECT,
    ASSET_PARTICLE_EMITTER,

    ASSET_TYPE_MAX,
} Asset_Type;

const char* ASSET_TYPE_LUT[ASSET_TYPE_MAX] = {
    [ASSET_TEXTURE] = "ASSET_TEXTURE",
    [ASSET_FONT] = "ASSET_FONT",
    [ASSET_SPRITE] = "ASSET_SPRITE",
    [ASSET_STATIC_MESH] = "ASSET_STATIC_MESH",
    [ASSET_SKINNED_MESH] = "ASSET_SKINNED_MESH",
    [ASSET_AUDIO] = "ASSET_AUDIO",
    [ASSET_SHADER] = "ASSET_SHADER",
    [ASSET_MATERIAL] = "ASSET_MATERIAL_INSTANCE",
    [ASSET_SCENE] = "ASSET_SCENE",
    [ASSET_PARTICLE_EFFECT] = "ASSET_PARTICLE_EFFECT",
    [ASSET_PARTICLE_EMITTER] = "ASSET_PARTICLE_EMITTER",

};


typedef struct Asset_Record
{
    //meta data for our editor/debug builds
    MADNESS_UUID uuid;
    UUID_HASH hash; // hashes the engine_file
    Asset_Type type;
    // u64 file_timestamp;
    String* source_file; //256 in length max
    String* engine_path; //256 in length max
} Asset_Record;

typedef union Asset_Handles
{
    Texture_Handle texture_handle;

    Material_Handle material_handle;

    Shader_Handle shader_handle;

    Mesh_Handle mesh_handle;

    Skinned_Mesh_Handle skinned_handle;


    Sprite_Handle sprite_handle;

    Animation_Handle animation_handle;

    Particle_Emitter_Handle particle_emitter_handle;

    Particle_Effect_Handle particle_effect_handle;
} Asset_Handles;

typedef struct Asset_Runtime
{
    //runtime format for assets
    MADNESS_UUID uuid;
    UUID_HASH hash; //should change this into the uuid hash, it will be faster, and generally won't change
    s32 reference_count;
    Asset_Type type;
    String* engine_path; // should just be a reference, mainly for debugging
    // bool auto_release;

    u32 asset_idx;
    u32 asset_gen;
} Asset_Runtime;

///////////////// Texture  //////////////////////

typedef enum Texture_Type
{
    TEXTURE_TYPE_TEXTURE,
    TEXTURE_TYPE_FONT,
} Texture_Type;

typedef enum Texture_Format
{
    //TODO: when you figure it out properly
    TEXTURE_FORMAT_DEFAULT,
    // Texture_Format_Default,
} Texture_Format;

typedef enum Texture_Filter
{
    TEXTURE_FILTER_NEAREST,
    TEXTURE_FILTER_LINEAR,
} Texture_Filter;


typedef enum Texture_Wrap
{
    Texture_Wrap_Repeat,
    Texture_Wrap_Mirror_Repeat,
    Texture_Wrap_Clamp_Edge,
    Texture_Wrap_Clamp_Border,
    Texture_Wrap_Mirror_Clamp_To_Edge,
} Texture_Wrap;

typedef struct Texture_Sampler
{
    Texture_Filter mag;
    Texture_Filter min;
    Texture_Wrap u_wrap;
    Texture_Wrap v_wrap;
} Texture_Sampler;


//Texture

typedef struct Texture_Asset
{
    //TODO:
    u8 version;
    MADNESS_UUID uuid;

    Texture_Type type; // used to identify if we have are a font or a texture

    //
    u32 width;
    u32 height;
    u8 channels;

    //unused for rn
    Texture_Format format;
    Texture_Filter filter;
    Texture_Wrap wrap;
    Texture_Sampler sampler;
    bool create_sampler;

    u8* pixel_data;
} Texture_Asset;

typedef struct Madness_Texture
{
    u32 width;
    u32 height;
    u8 channels;
    Texture_Format format;
    u64 pixels_size;
    Texture_Type type; // used to identify if we have are a font
    // runtime only data
    u32 font_index;
} Madness_Texture;

typedef struct Texture_GPU_Upload
{
    Madness_Texture* madness_texture;
    u8* pixel_data;
    Heap_Allocator* texture_memory_allocator;
    u32 texture_index;
} Texture_GPU_Upload;

typedef struct Madness_Texture_Runtime
{
    u8 version;
    Madness_Texture texture;
    u8* pixel_data;
} Madness_Texture_Runtime;


typedef struct Madness_Glyph
{
    float width, height;
    float xoff, yoff;
    float advance;
    float u0, v0, u1, v1; // UV coordinates in atlas
} Madness_Glyph;


typedef struct Madness_Font
{
    //called Madness font cause a linux library uses the struct font
    // float font_creation_size; // the larger the more clear the text looks
    //NOTE: this will have to be larger if i support other languages or non standard characters
    Madness_Glyph glyphs[GLYPH_LENGTH]; //all ascii characters (that we would actually want to present) 128-32 = 96
} Madness_Font;

typedef struct Madness_Font_Runtime
{
    u8 version;
    Madness_Font font_texture;
    Madness_Texture texture;
    u8* pixel_data;
} Madness_Font_Runtime;


//////////////////////MATERIAL/SHADER/////////////////////////


typedef enum Shader_Renderpass_Type
{
    //only to be used internally and not by the material system
    Renderpass_Type_Predepth = BITFLAG(0),
    Renderpass_Type_Shadow = BITFLAG(1),
    Renderpass_Type_Color = BITFLAG(2), // this is for both opaque and transparent
    Renderpass_Type_Reserved1 = BITFLAG(3),
    Renderpass_Type_Reserved2 = BITFLAG(4),
    Renderpass_Type_Reserved3 = BITFLAG(5),
    Renderpass_Type_Reserved4 = BITFLAG(6),
    Renderpass_Type_Reserved5 = BITFLAG(7),
} Shader_Renderpass_Type;


typedef enum Shader_Blend_Mode
{
    // oqaque
    Shader_Blend_Mode_Default,

    Shader_Blend_Mode_Additive,
    Shader_Blend_Mode_Soft_Additive, // soft make it harder for white to blow out the screen

    Shader_Blend_Mode_Multiply,
    Shader_Blend_Mode_Multiply2x,
    //  Shader_Blend_Mode_SCREEN,

    //NOTE: these dont need sorting but may have artifacts
    Shader_Blend_Mode_Subtract,
    Shader_Blend_Mode_Reverse_Subtract,

    //  Shader_Blend_Mode_MIN,
    //  Shader_Blend_Mode_MAX,

    //NOTE: Requires sorting
    Shader_Blend_Mode_Alpha,
    Shader_Blend_Mode_PreMultiplied_Alpha,
} Shader_Blend_Mode;


typedef enum Mesh_PBR_Flags
{
    //Where's bitflag 0???
    MESH_PIPELINE_COLOR = BITFLAG(1),
    MESH_PIPELINE_NORMAL = BITFLAG(2),
    MESH_PIPELINE_EMISSIVE = BITFLAG(3),
    MESH_PIPELINE_ROUGHNESS = BITFLAG(4),
    MESH_PIPELINE_METALLIC = BITFLAG(5),
    MESH_PIPELINE_AO = BITFLAG(6),
    MESH_PIPELINE_ENUM_MAX,
} Mesh_PBR_Flags;

typedef struct PC_General
{
    // VkDeviceAddress draw_data_buffer;
    // VkDeviceAddress draw_data_buffer;
    // VkDeviceAddress extra_buffer;
    u64 draw_data_buffer;
    u64 extra_buffer;
} PC_General;

typedef struct PC_Point_Light
{
    VkDeviceAddress draw_data_buffer;
    u32 point_light_face_index;
    u32 bindless_texture_index;
} PC_Point_Light;


typedef struct PC_Sprite
{
    VkDeviceAddress sprite_data_ssbo;
    u32 padding0;
    u32 padding1;
} PC_Sprite;


typedef struct PC_Particle
{
    // VkDeviceAddress particle_render_data_buffer;
    // VkDeviceAddress particle_draw_buffer;
    u64 particle_render_data_buffer;
    u64 particle_draw_buffer;
} PC_Particle;


typedef struct Shader_PSO
{
    Path_String* shader_name;
    Shader_Blend_Mode blend_mode;
    bool two_sided;
} Shader_PSO;

typedef struct Shader_Asset
{
    //information about the material structure, think of it like the definition of a material/shader
    u32 version;
    MADNESS_UUID uuid;
    Shader_PSO shader_pipeline_state;
    //both below are u64
    Shader_Pipeline_Hash shader_pipeline_hash;
} Shader_Asset;

typedef struct Material_GPU_Definition
{
    u32 field_count;
    u32 struct_size;
    //arrays
    u64* name_hashes;
    u32* field_offsets;
    Reflection_Type* types;
} Material_GPU_Definition;

typedef struct Material_Definition
{
    u32 runtime_reflection_hash;
    Reflection_Runtime_Struct reflection_material_data;
    Material_GPU_Definition material_gpu_definition;
} Material_Definition;


typedef struct Material_Asset
{
    //NOTE: this is what needs to get edited at any given time, which eventually gets turned in the material struct
    //if this gets reloaded we need to find the material with the same material name and name
    MADNESS_UUID shader_uuid;
    MADNESS_UUID material_uuid;
    u32 reflection_hash;

    String* material_name; // name of the struct
    String* name; // custom name given by the user

    //cpu represention
    u64 data_size;
    void* data;

    //TODO: this might make sense and make it easy to add and remove textures, without fucking up the material
    //texture slot -> uuid
} Material_Asset;

typedef struct Madness_Material
{
    MADNESS_UUID material_uuid;

    Shader_Handle shader_handle;
    u32 reflection_hash;
    Shader_Sort_Key shader_key;

    Material_Record_Handle material_record_handle;

    String* material_name; // name of the struct
    String* name; // custom name given by the user
} Madness_Material;


////////////////// Lights //////////////////

typedef struct Directional_Light
{
    vec3s position; // just for debug, isn't used for anything
    vec3s direction;
    vec3s color;

    //strength values
    f32 diffuse;
    f32 specular;

    // doesn't actually need to be in the shader, could seperate
    f32 orthobox_extent;
} Directional_Light;

typedef struct Point_Light
{
    //point lights go out in all directions
    vec4s position;
    vec4s color;

    //light fall offs
    f32 constant;
    f32 linear;
    f32 quadratic;

    //strength values
    f32 diffuse;
    f32 specular;
    // f32 intensity;

    // range/raduis/far plane of shadow mapping, but we should do it for the light in general too
    f32 range;
    // f32 near_plane;


    f32 intensity; // TODO: does nothing rn
    f32 padding1;
} Point_Light;

typedef struct Spot_Light
{
    vec4s position;
    vec4s color;
    vec3s direction;

    f32 range;
    f32 angle_cut_off; // determines the lights fov and area of lighting
    f32 angle_outer_cut_off; // fall off value outside the cut off

    f32 constant;
    f32 linear;
    f32 quadratic;

    f32 diffuse;
    f32 specular;
} Spot_Light;

typedef struct Area_Light
{
    //TODO:
    vec3s position;
} Area_Light;

typedef enum Light_Type
{
    LIGHT_TYPE_DIRECTIONAL,
    LIGHT_TYPE_POINT,
    LIGHT_TYPE_SPOT,
    LIGHT_TYPE_AREA,
} Light_Type;

typedef struct Scene_Light
{
    Light_Type light_type;
    Transform_Handle transform_handle;
    vec4s color;
    f32 diffuse;
    f32 specular;

    union
    {
        Directional_Light directional_light;
        Point_Light point_light;
        Spot_Light spot_light;
    };
} Scene_Light;


///////////////// Particle  //////////////////////

typedef struct Particle
{
    //render data
    vec3s position;
    vec2s rotation;
    vec2s scale;
    vec4s color;

    //maybe material handle????

    //non render data
    f32 life_left;
    vec3s velocity;
    vec3s gravity;
    // f32* drag;
    u32 material_idx;
    Shader_Sort_Key shader_key;
} Particle;

typedef struct Particle_Mesh
{
    //render data
    f32* pos_x;
    f32* pos_y;
    f32* pos_z;

    f32* rot_x;
    f32* rot_y;
    f32* rot_z;

    f32* scale_x;
    f32* scale_y;
    f32* scale_z;

    Texture_Handle* texture_handle;
    vec2s* tex_offset;
    vec2s* tex_size;

    //not render data
    f32* lifetime_left;
    Mesh_Handle* mesh_handle;
} Particle_Mesh;

typedef struct Particle_Animation_vec3
{
    float time;
    vec3s value;
} Particle_Animation_vec3;

typedef struct Particle_Animation_vec2
{
    float time;
    vec2s value;
} Particle_Animation_vec2;

typedef struct Particle_Animation_float
{
    float time;
    float value;
} Particle_Animation_float;


// i guess we just fat struct the emitter for now
/*typedef struct Particle_Emitter
{
    vec3s Spawn_area;
    Particle_Animation_vec3 Color_over_lifetime;
    vec3s color_variance;
    Particle_Animation_float Scale_over_lifetime;
    float Scale_variance;
    Particle_Animation_float Emitter_wide_velocity_over_time;
    vec3s Per_particle_velocity_variance;
    vec3s Gravity;
    Particle_Animation_vec3 Emitter_wide_rotational_velocity_over_time;
    vec3s Per_particle_rotation_variance;
    vec3s Per_particle_rotation_rate_variance;
    Particle_Animation_float Emission_per_second;
    float Emitter_lifetime;
    float Particle_lifetime;
    float Particle_lifetime_variance;
    int Blend_mode;
    //(either 3D or 2D billboard)
    vec3s Facing_type_3D;
    vec3s Facing_type_2D;
    float Depth_softening;
    // Material intensity over lifetime (AnimatedValue);
    // Material intensity variance;
    Particle_Animation_vec2 UV_scrolling;
    vec2s UV_offsets;
    vec2s uv_variance;
    Texture_Handle Textures;
    // Animated Textures
    u32 Maximum_Particles;
    u32 Minimum_Particles;
    bool loop;
    bool toggle_visibility;
} Particle_Emitter;*/

//start simple, then we can use the complex_version

typedef struct Particle_Emitter_Data
{
    //lifetime
    f32 emission_rate;
    f32 spawn_trigger;
    f32 particle_lifetime;
    f32 particle_lifetime_variance;


    //properties
    vec4s particle_color;

    vec3s position_variance;


    vec3s scale;
    vec3s scale_variance;
    vec3s rotation;


    vec3s velocity;
    vec3s velocity_variance;

    vec3s gravity;
} Particle_Emitter_Data;


typedef struct Particle_Emitter
{
    //serializable data
    Particle_Emitter_Data data;
    String* name;
    MADNESS_UUID material_uuid;

    //runtime data
    Material_Handle material_handle;
    Shader_Sort_Key shader_key;

    Permutation_Mask permutation;
    Shader_Pipeline_Hash pipeline_hash;
    bool visible;


    vec3s position; // given to us by the effect

    bool in_use; // for the editor

    // u32 Maximum_Particles; // it would be good to have a limit for many reasons
    //particle type - mesh, quad, ribbon etc
    DYNAMIC_ARRAY_TYPE(u32)* particle;
} Particle_Emitter;

typedef struct Particle_Effect
{
    //the thing that manages the Particle_Emitters and their lifetimes

    //NOTE: for more particle emitter types you can use a union

    //TODO: temp count for testing, switch to a dynamic array later if needed,
    // or just max size them to something reasonable like 8
    //manage the emitters, when they start and stop
    MADNESS_UUID emmiter_uuid[4];
    u32 emitter_count;

    u32 emitters_start[4];
    u32 emitters_end[4];

    u32 effect_current_time;
    u32 effect_length;

    Transform transform;

    // emitter location offset in relation to the particle effects base tramsform
    vec3s emitter_position[4];


    String* name;

    //runtime data
    Particle_Emitter* emitters[4];

    bool infinite;
    bool is_visible;
} Particle_Effect;

///////////////// Camera  //////////////////////

typedef enum Camera_Movement
{
    CAMERA_MOVEMENT_FORWARD,
    CAMERA_MOVEMENT_BACKWARD,
    CAMERA_MOVEMENT_LEFT,
    CAMERA_MOVEMENT_RIGHT
} Camera_Movement;

typedef enum Camera_Perspective_Type
{
    CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
    CAMERA_PERSPECTIVE_TYPE_ORTHOGRPAHIC,
}Camera_Perspective_Type;

typedef enum Camera_Type
{
    //temp until we figure it out properly

    CAMERA_TYPE_FPS,
    CAMERA_TYPE_FREELOOK,
    CAMERA_TYPE_3D_PERSON,
    CAMERA_TYPE_FIXED,
    CAMERA_TYPE_ETC,
} Camera_Type;

typedef enum Camera_Tag
{
    //temp until we figure it out properly
    CAMERA_TAG_NOTHING,
    CAMERA_TAG_DECISION_SPOT,
    CAMERA_TAG_PLAYER_VIEW,
    CAMERA_TAG_ENEMY_VIEW,
    CAMERA_TAG_ALL_VIEW,
} Camera_Tag;


typedef struct Camera
{
    Transform_Handle transform_handle;
    Transform* transform; // euler rotations:  x - pitch, y - yaw, z - roll

    float rotation_speed;
    float move_speed;

    //perspective options
    float fov;
    float znear;
    float zfar;

    mat4s projection;
    mat4s view;


    Camera_Perspective_Type perspective_type;
    Camera_Type type;
    Camera_Tag tag;
    // OPTIMIZE: can pack into a bitflags, if more flags are needed
    bool is_free;
    bool uses_input; // there has to be a better way to determine this, it also depends on if the camera is bieng possessed by the player
} Camera;


///////////////// MESH  //////////////////////

typedef enum Index_Type
{
    INDEX_TYPE_U16,
    INDEX_TYPE_U32,
} Index_Type;


typedef struct Madness_SubMesh
{
    u64 tangent_bytes;
    u64 vertex_color_bytes;
    u64 vertex_bytes;
    u64 normal_bytes;
    u64 uv_bytes;
    u64 indices_bytes;

    u32 vertex_count; // this is also the count for basically every field except the index
    u32 index_count;
    Index_Type index_type;
} Madness_SubMesh;


typedef struct Madness_Mesh
{
    u32 submesh_count;
    MADNESS_UUID mesh_uuid; // just a single value
    Madness_SubMesh* mesh_data;
    MADNESS_UUID* material_uuid;
    Material_Handle* material_handles;
    //TODO:
    // Permutation_Mask* permutation; // set to a default from a dcc, but manually changed by us
} Madness_Mesh;


typedef enum Madness_Animation_Tag
{
    //TOD: we could just have this as a lookup table per character instead of in the animation asset, idk honestly
    MADNESS_ANIMATION_TAG_IDLE,
    MADNESS_ANIMATION_TAG_ATTACK,
    MADNESS_ANIMATION_TAG_DAMAGED,
    MADNESS_ANIMATION_TAG_DEATH,
    MADNESS_ANIMATION_TAG_REVIVE,
    MADNESS_ANIMATION_TAG_VICTORY,
    //custom ability based ones down below
} Madness_Animation_Tag;

typedef struct Madness_Animation
{
    GLTF_Animation_Data* animation_data; // pointer to the anim data
} Madness_Animation;

typedef struct Madness_Animation_Instance
{
    u32 animation_idx; // reference back to the animation data
    u32 joint_count;

    //generated every frame
    mat4s* gpu_matrix;
    u64 skinned_matrix_offset; // offset in the array

    //stored in memory
    vec3s* local_translation;
    versors* local_rotation;
    vec3s* local_scale;


    //current animation data
    u32 current_animation_index;
    float current_time;
    bool looping;
} Madness_Animation_Instance;


typedef struct Madness_Skinned_SubMesh
{
    u64 joint_bytes;
    u64 weight_bytes;
} Madness_Skinned_SubMesh;


typedef struct Madness_Skinned_Mesh
{
    u32 submesh_count;
    MADNESS_UUID skinned_mesh_uuid;
    Madness_SubMesh* mesh_data;
    MADNESS_UUID* material_uuids;
    Material_Handle* material_handles;
    // Madness_Mesh madness_mesh;
    //
    Madness_Skinned_SubMesh* skinned_mesh_data;
    GLTF_Animation_Data* animation_data;
} Madness_Skinned_Mesh;


// for loading in
typedef struct Madness_Mesh_GPU_Data
{
    vec4s* tangent;
    vec4s* vertex_color;
    vec3s* vertex;
    vec3s* normal;
    vec2s* uv;
    u8* indices;
} Madness_Mesh_GPU_Data;

typedef struct Madness_Skinned_GPU_Data
{
    vec4s* joints;
    vec4s* weights;
} Madness_Skinned_GPU_Data;

typedef struct Mesh_GPU_Upload
{
    u32 mesh_id;
    u32 submesh_count;
    Madness_SubMesh* submesh; // reference to an array
    Madness_Mesh_GPU_Data* gpu_data; // data you need to deallocate when done uploading

    Heap_Allocator* mesh_memory_allocator; // ref
} Mesh_GPU_Upload;

typedef struct Skinned_Mesh_GPU_Upload
{
    u32 mesh_id;

    u32 submesh_count;
    Madness_SubMesh* submesh; // reference to an array
    Madness_Mesh_GPU_Data* gpu_data; // array you need to deallocate when done

    Madness_Skinned_SubMesh* skinned_submesh_data; // reference to an array
    Madness_Skinned_GPU_Data* skinned_gpu_data; // data you need to deallocate when done uploading

    Heap_Allocator* mesh_memory_allocator; // ref
} Skinned_Mesh_GPU_Upload;


typedef struct Madness_Mesh_Runtime
{
    u32 version;
    u32 mesh_count;
    MADNESS_UUID mesh_uuid;
    MADNESS_UUID* material_uuid;

    Madness_SubMesh* submeshes;
    Madness_Mesh_GPU_Data* mesh_gpu_upload;
} Madness_Mesh_Runtime;

typedef struct Madness_Skinned_Mesh_Runtime
{
    u32 version;
    u32 mesh_count;

    MADNESS_UUID skinned_mesh_uuid;
    MADNESS_UUID* material_uuid;

    Madness_SubMesh* submeshes;
    Madness_Mesh_GPU_Data* mesh_gpu_upload;

    Madness_Skinned_SubMesh* skinned_submeshes;
    Madness_Skinned_GPU_Data* skmesh_gpu_upload;
    GLTF_Animation_Data* animation_data;
} Madness_Skinned_Mesh_Runtime;

typedef struct Shader_Material_Mapping
{
    String* shader_name[MAX_MATERIAL_COUNT];
    String* material_name[MAX_MATERIAL_COUNT];
    Material_Definition material_definition[MAX_MATERIAL_COUNT];
    u32 count;
} Shader_Material_Mapping;


///////////////// Systems  //////////////////////


typedef struct Camera_System
{
#define CAMERA_COUNT 32 // modify this later

    u32 camera_count;
    Camera* cameras;


    Camera_Handle default_invalid_handle;

    //NOTE: there aren't many cameras so a switch for each type would probably be fast enough
    // Camera lookat_cameras[10];
    // Camera fps_cameras[10];
    // Camera arcball_cameras[10];
} Camera_System;

typedef struct Shader_System
{
    Allocator* shader_asset_allocator;
    //for now all the push constants are going to be hardcoded, there shouldn't be much varation between them most likely
    Shader_Asset shader_asset[MAX_SHADER_COUNT];
    u32 shader_asset_count;

    Asset_Runtime runtime_asset[MAX_SHADER_COUNT];
    u32 runtime_asset_count;


    //TODO:
    // RING_QUEUE_TYPE(Shader_Asset)* new_shaders_pipeline_creation;
    // RING_QUEUE_TYPE(Shader_Asset)* shaders_to_hot_reload;

    //tells us the mapping between shader and material, as well as the material definition
    Shader_Material_Mapping shader_to_material_mapping;
    Allocator* shader_mapping_allocator;

    Reflection_Registry* material_reflection_registry;


    bool reload_shaders;

    //TODO:
    //Shader_Handle default_shader_handle;
} Shader_System;


typedef struct Material_Record
{
    u64 offset;
    u64 size;
} Material_Record;

typedef struct Light_System
{
    Directional_Light* directional_lights;
    u32 directional_light_count;
    u32 max_directional_light_count;

    Point_Light* point_lights;
    u32 point_light_count;
    u32 max_point_light_count;

    Spot_Light* spot_lights;
    u32 spot_light_count;
    u32 max_spot_light_count;

    //TODO: fallback for when we have invalid handles
    Directional_Light default_directional_lights;
    Point_Light default_point_lights;
    Spot_Light default_spot_lights;


}Light_System;

//SPRITE
typedef struct Sprite_System
{
    Allocator* allocator;
    Frame_Allocator* frame_allocator;


    Sprite sprites[4]; // literally just need one quad for a vertex buffer
    u16 sprite_indices[6];

    //TODO: use a sparse array to locate sprites so that we can use remove swap and keep array packed
    ARRAY_TYPE(Sprite_Data)* sprites_array;
    ARRAY_TYPE(Sprite_Data)* sprites_transient_array;
} Sprite_System;


typedef struct Texture_System
{
    //handle 0 is always the default texture, it should never be allowed to be modified
    Texture_Handle default_texture_handle;
    MADNESS_UUID default_texture_uuid;

    //Textures
    Madness_Texture textures[MAX_TEXTURE_COUNT];
    Madness_Font font_textures[MAX_FONT_COUNT];

    u32 in_use_textures_count;
    u32 max_textures;

    RING_QUEUE_TYPE(u32)* available_texture_queue;
    RING_QUEUE_TYPE(u32)* available_font_queue;


    //TODO: test both of these and see which performs better
    // HASH_MAP_TYPE(UUID_HASH, Texture_Handle)* hash_map_loaded_texture;
    // struct{uuid/hash, texture_handle} texture_cache;


    //loaded assets, indexed by the handle
    Asset_Runtime texture_asset[MAX_TEXTURE_COUNT];

    RING_QUEUE_TYPE(Texture_GPU_Upload)* texture_gpu_upload_queue;

    //this should be for things we want loaded right away, like on startup
    // RING_QUEUE_TYPE(Texture_GPU_Upload)* texture_gpu_upload_rn_queue;

    //textures to hot reload
    RING_QUEUE_TYPE(Texture_GPU_Upload)* texture_reload_queue;
} Texture_System;


typedef struct Scene_Mesh_Instance
{
    //load in the original mesh, load in the material if not already loaded, load in the custom material?

    MADNESS_UUID source_mesh_uuid;
    u32 mesh_index;
    u32 submesh_count;

    u32 entity_id;

    //instance specific data
    Transform_Handle transform_handle;
    Material_Handle* source_material_handles;
    Shader_Pipeline_Hash* pipeline_hash;

    /*
     * if i wanted skinned to be part of this
     * u32 skinned_mesh_index
     *  u32 skinned_matrix_count_offset;
     *  bool is skinned
     */

    //TODO: just working on the default with true instancing support, then add custom/override material support
    //editor data - TODO: we can always strip this if needed
    MADNESS_UUID mesh_override_uuid; // points to the data file, should mainly store overrides
    Material_Asset* material_override;
    Material_Handle* material_override_handles;
} Scene_Mesh_Instance;

typedef struct Scene_Skinned_Mesh_Instance
{
    //load in the original mesh, load in the material if not already loaded, load in the custom material?

    MADNESS_UUID source_mesh_uuid;
    u32 skinned_mesh_index;
    u32 submesh_count;

    u32 entity_id;


    //instance specific data
    Animation_Handle animation_handle;
    u32 skinned_matrix_count_offset;
    Transform_Handle transform_handle;
    Material_Handle* source_material_handles;
    Shader_Pipeline_Hash* pipeline_hash;

    //TODO: just working on the default with true instancing support, then add custom/override material support
    //editor data - TODO: we can always strip this if needed
    MADNESS_UUID mesh_override_uuid; // points to the data file, should mainly store overrides
    Material_Asset* material_override;
    Material_Handle* material_override_handles;
} Scene_Skinned_Mesh_Instance;


typedef enum Battle_Spot_Type
{
    Battle_Spot_Type_PLAYER,
    Battle_Spot_Type_ENEMY,
    Battle_Spot_Type_DECISION_SPOT_PLAYER,
    Battle_Spot_Type_DECISION_SPOT_ENEMY,
} Battle_Spot_Type;

typedef struct Scene_Unit_Battle_Spot
{
    // bool lock_position;//TODO: would be a nice to have

    Battle_Spot_Type battle_spot_type; // mainly for debug and can be used for faster querying
    Character_Name unit_name_to_set_position; // which unit this spot is for

    //NOTE: stores the transform and these are not parented to anything and do not need to be part of the transform array
    Madness_Capsule2 capsule2;
} Scene_Unit_Battle_Spot;


typedef struct Transform_System{

    Transform* transforms;
    u32 max_transform_count;
    u32 transform_count;

    mat4s* world_transforms; //the count is the same as the transform_count
}Transform_System;

typedef enum Scene_Type
{
    SCENE_TYPE_GAME,
    SCENE_TYPE_EDITOR,
}Scene_Type;

typedef struct Scene
{
    //TODO: have multiple scenes, its a nice thing to have


    String* scene_name;

    //we reserve 0 for invalid id,
    //we might also want to give ranges to each type like 0-1024 for meshes, and 1024-2048 for skinned, if we multithread
    u32 entity_id;



    //an array of every mesh, that gets walked by the renderer
    //we can remove by doing a remove swap, order is not important, since it gets sorted later
    Scene_Mesh_Instance* scene_mesh;
    u32 scene_mesh_count;

    Scene_Skinned_Mesh_Instance* scene_skinned_mesh;
    u32 scene_skinned_mesh_count;

    //TODO: we dont need it rn but could be useful
    // since we know static doesn't change we can cache the transforms
    // Transform* static_transform;
    // Transform* dynamic_transform;



    Camera_Handle main_camera; //camera used by the renderer

    //DEBUG SCENE

#define SCENE_UNIT_SPAWN_COUNT 8
    Scene_Unit_Battle_Spot unit_battle_spot[SCENE_UNIT_SPAWN_COUNT];
} Scene;


typedef struct Scene_System
{
    Scene* scene;
    u32 scene_count;

    // Scene* editor_scene;
    // Scene* runtime_scene;

    //for the renderer to know what to render
    u32 current_scene_idx;
}Scene_System;


typedef struct Mesh_System
{
    //TODO: at some point im gonna need a free list cpu side, if i am to dynamically remove and add meshes,
    // fragmentation would also be a concern, unless i pool size, or split the pool into many different pool sizes

    //mesh_asset (has all the data) -> mesh_parent_instance (contains pointers to all the submeshes, is the thing we want the game to manipulate, also allows us to make material changes quickly)
    //-> mesh_instance (inside the material batches)

    //TODO:
    Mesh_Handle default_mesh_handle;
    Skinned_Mesh_Handle default_skinned_mesh_handle;

    //mesh
    Madness_Mesh madness_mesh[MAX_MESH_COUNT];
    u32 madness_mesh_count;


    //skinned
    Madness_Skinned_Mesh madness_skinned_mesh[MAX_SKINNED_MESH_COUNT];
    u32 madness_sk_mesh_count;


    // data*, offset, byte_size ->for all the types
    RING_QUEUE_TYPE(Mesh_GPU_Upload)* mesh_ring_queue;
    RING_QUEUE_TYPE(Skinned_Mesh_Upload_Data)* skinned_mesh_ring_queue;


    Asset_Runtime mesh_asset[MAX_MESH_COUNT];
    Asset_Runtime skinned_asset[MAX_SKINNED_MESH_COUNT];
} Mesh_System;


typedef struct Animation_System
{
    Frame_Allocator* frame_allocator;

    Array* skinned_matrix_array; // sent to the gpu

    size_t skinned_matrix_offset_count2; //counts in mat4s

    //this is tied to the lifetime of the skinned mesh
    Madness_Animation animation_data[MAX_SKINNED_MESH_COUNT];
    u32 animation_count;

    //this is the individual data of any given instance
    Madness_Animation_Instance animation_instance[MAX_SKINNED_MESH_COUNT
        /*can in theory be more but problem for later*/];
    u32 animation_instance_count;
} Animation_System;


typedef struct Particle_System
{
    //defaults/fallbacks TODO:
    Particle_Effect* default_effect;
    Particle_Effect_Handle default_effect_handle;
    //
    Particle_Emitter* default_emitter;
    Particle_Emitter_Handle default_emitter_handle;


    //TODO: change the available effects and emitters to dynamic arrays to save on memory

    //TODO: reserve the particle effect and emitter 0 slots for defaults/invalid handles

    Particle_Effect* particle_effects;
    u32 particle_effects_count_max;

    ring_queue* free_effects_queue;

    ARRAY_TYPE(u32)* active_effects;


    Particle_Emitter* emitters;
    u32 emitter_count_max;

    ring_queue* free_emitters_queue;

    ARRAY_TYPE(u32)* active_emitters; // used for the editor, but could be useful despite that


    //OPTIMIZE: read/consume buffers, agnis square enix article, for compute updates
    //NOTE: for multithreading, we can have each thread manage their own particles pools,
    // each emitter/system(up to me how fine grain i want to be) belongs to a thread and only updated on that thread
    Particle* particles;
    u32 particles_count;

    u32* dead_particles;
    u32 dead_particles_available;
    u32 dead_particles_count;


    Asset_Runtime particle_emitter_asset[MAX_PARTICLE_EMITTER_COUNT];
    Asset_Runtime particle_effect_asset[MAX_PARTICLE_EFFECTS_COUNT];


    //TODO: might want to look into ways to use a pool allocator or different allocations methods
    Heap_Allocator* heap_allocator;
    Allocator* allocator;
} Particle_System;

typedef struct Material_System2
{
    Allocator* material_allocator;

    //the asset and material use the same handles for simplicity
    Material_Asset material_assets[MAX_MATERIAL_COUNT]; // only kept loaded during development, TODO: heap allocate
    Madness_Material materials[MAX_MATERIAL_COUNT];
    u32 material_count;


    Material_Record material_record[MAX_MATERIAL_COUNT];
    u64 material_record_count;

    uint8_t* material_buffer;
    u64 material_buffer_offset;
    u64 material_buffer_max_byte_size;

    //fallback
    Material_Handle default_handle;
    u8 default_data_blob[MATERIAL_FALLBACK_BLOB_SIZE]; //passed back as data to be edited, but will do nothing


    Asset_Runtime runtime_asset[MAX_MATERIAL_COUNT];
    u32 runtime_asset_count;
} Material_System2;


typedef struct Asset_Viewer
{
    const char* asset_path;
    Texture_Handle handle;
}Asset_Viewer;



//RENDER PACKET

//these are all just references to the data, they do not own anything
typedef struct Render_Packet_3D_Scene
{
    //geometry data for indirect draws
    Scene* scene;

    Camera* render_camera; // camera which the renderer uses for culling and rendering

    mat4s* world_space_matrix_array;
    u32 world_space_matrix_count;

    ARRAY_TYPE(mat4)* skinned_matrix;
} Render_Packet_3D_Scene;


typedef struct Render_Packet_Lights
{
    Directional_Light* directional_lights;
    u32 directional_light_count;

    Point_Light* point_lights;
    u32 point_light_count;

    Spot_Light* spot_lights;
    u32 spot_light_count;

} Render_Packet_Lights;

typedef struct Render_Packet_Material
{
    u8* material_buffer;
    u64 material_buffer_byte_size;

    Material_Record* material_records;
    u64 material_records_count;
    u64 material_records_byte_size;
} Render_Packet_Material;


typedef struct Render_Packet_Shaders
{
    //TODO: we should have a dirty bit for generating any new batches
    Shader_Asset* shader_assets;
    u32 shader_asset_count;

    bool reload_shaders;
} Render_Packet_Shaders;


typedef struct Render_Packet_UI
{
    UI_Render_Packet madness_ui_render_packet;
    Insanity_UI_Render_Packet insanity_ui_render_packet;
    u8 do_not_touch;
} Render_Packet_UI;


typedef struct Render_Packet_Sprite
{
    const char* system_name;
    ARRAY_TYPE(Sprite_Data)* sprite_data;
    ARRAY_TYPE(Sprite_Data)* sprite_data_transient;
} Render_Packet_Sprite;

typedef struct Render_Packet_Particle
{
    Particle* particles;
    u32 particle_count;

    Particle_Emitter* emitters;
    u32 emitter_count;
} Render_Packet_Particle;

typedef struct Render_Packet
{
    //just references
    RING_QUEUE_TYPE(Mesh_Upload_Data)* mesh_queue;
    RING_QUEUE_TYPE(Skinned_Mesh_Upload_Data)* skinned_mesh_queue;
    RING_QUEUE_TYPE(Texture_GPU_Upload)* texture_upload_queue;


    //FOR RENDERING

    //rn we just have one of each,
    Render_Packet_Sprite sprite_data_packet;

    Render_Packet_UI ui_data_packet;
    Chaos_UI_Render_Packet chaos_ui_render_packet;

    Render_Packet_3D_Scene scene_packet;
    Render_Packet_Lights lights_packet;
    Render_Packet_Particle particle_packet;

    Render_Packet_Material material_packet;
    Render_Packet_Shaders shaders_packet;
} Render_Packet;


typedef struct Asset_Registry
{
    Allocator* asset_record_allocator;

    DYNAMIC_ARRAY_TYPE(Asset_Record)* asset_record;

    //OPTIMIZE: a hash would make way more sense for this, profile to be sure
    // HASH_TABLE_TYPE(Asset_Runtime)* path_to_mesh_asset;


    //metadata tables
    DYNAMIC_ARRAY_TYPE(Texture_MetaData)* texture_table;
    Allocator* texture_table_allocator;

    // DYNAMIC_ARRAY_TYPE(Mesh_MetaData)* mesh_table;
    // DYNAMIC_ARRAY_TYPE(Mesh_MetaData)* skinned_mesh_table;
    // DYNAMIC_ARRAY_TYPE(Material_MetaData)* material_table;
    // DYNAMIC_ARRAY_TYPE(Shader_MetaData)* shader_table;
} Asset_Registry;


typedef struct Asset_System
{
    //the asset system is just a container for all the system,
    //gather the cpu-gpu resources and send them to renderer

    //Systems
    // TODO: might change this into a pool allocator, or even segregated list allocator
    Heap_Allocator* heap_allocator;
    Frame_Allocator* frame_allocator;
    Allocator* allocator;
    Allocator* scratch_allocator;


    //half a gig should be good for now
    //only specifically for pixel data
    //TODO: also hope to god it doesn't fragment badly, otherwise we will need to defrag this
    // alternative is to simply just wait until memory is available for use,
    // or maybe a cache system to evict, but doesn't make sense, since we will literally need that thing in the world
    Heap_Allocator* texture_allocator;
    Heap_Allocator* mesh_allocator;

    Reflection_Registry* global_reflection_registry; // ref
    Reflection_Registry* material_reflection_registry; // ref

    Material_System2* material_system;
    Shader_System* shader_system;

    Texture_System* texture_system;

    Sprite_System* sprite_system;
    Mesh_System* mesh_system;

    Camera_System camera_system;
    Light_System light_system;

    Transform_System transform_system;

    Scene* scene;

    Animation_System* animation_system;

    Particle_System* particle_system;


    //Render Packet
    Render_Packet* render_packet;

    Asset_Registry* asset_registry;
} Asset_System;


#endif //RESOURCE_TYPES_H
