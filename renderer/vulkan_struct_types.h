#ifndef VULKAN_STRUCT_TYPES_H
#define VULKAN_STRUCT_TYPES_H


#define VK_CHECK(expr)              \
{                                   \
    if(expr != VK_SUCCESS){         \
        FATAL("VULKAN ERROR CODE: %d", expr);\
    }\
}


#include "vulkan_enum_types.h"

#include "camera.h"
#include "../core/dsa/darray.h"
#include "input.h"
#include "../resource/resource_types.h"
#include "vulkan_struct_draw_types.h"

//RESOURCE COUNTS
#define MAX_VULKAN_COMMAND_BUFFERS 32
#define CUBEMAP_FACES_COUNT 6



typedef struct Vulkan_Depth_Bias
{
    float depth_bias_constant_factor; // = 1.25f;
    float depth_bias_slope_factor; // = 1.0f;
    float depth_bias_clamp; // = 0.05f;
} Vulkan_Depth_Bias;


typedef struct Vulkan_Texture
{
    VkImage texture_image;
    VkDeviceMemory texture_image_memory;
    VkImageView texture_image_view;
    VkSampler texture_sampler;
    // VkFormat texture_format; //TODO: should probably keep a copy of this

    u32 width;
    u32 height;
    VkDeviceSize image_size;
    u32 bindless_index;

    //idk if i would want this
    // enum vk_image_type{ VK_IMAGE_TYPE_TEXTURE, VK_IMAGE_TYPE_ATTACHMENT};
    // vk_image_type image_type;

    //TODO: probably ifdef this out for release builds
    VkDescriptorSet imgui_descriptor_set;
    bool ready_for_read_by_imgui;

} Vulkan_Texture;


typedef struct Vulkan_Texture_Cubemap
{

    VkImage texture_image;
    VkDeviceMemory texture_image_memory;

    VkImageView cubemap_image_view;
    VkImageView texture_face_image_view[6];

    VkSampler texture_sampler;
    // VkFormat texture_format; //TODO: should probably keep a copy of this

    u32 width;
    u32 height;
    VkDeviceSize image_size;
    u32 cubemap_bindless_index;

    //idk if i would want this
    // enum vk_image_type{ VK_IMAGE_TYPE_TEXTURE, VK_IMAGE_TYPE_ATTACHMENT};
    // vk_image_type image_type;

    //TODO: probably ifdef this out for release builds
    VkDescriptorSet imgui_descriptor_set[6];
    bool ready_for_read_by_imgui;
} Vulkan_Texture_Cubemap;


typedef struct Vulkan_Swapchain
{
    //also contains VKformat
    VkSurfaceFormatKHR surface_format;
    VkSwapchainKHR swapchain_handle;

    u32 image_count;
    VkImage* images;
    VkImageView* image_views;

    Vulkan_Texture depth_attachment;

    VkSemaphore* render_complete_semaphore; // render work is complete

} Vulkan_Swapchain;


typedef struct vulkan_swapchain_support_info
{
    VkSurfaceCapabilitiesKHR capabilities;
    u32 format_count;
    VkSurfaceFormatKHR* formats; //darray
    u32 present_mode_count;
    VkPresentModeKHR* present_modes; //darray
} Vulkan_Swapchain_Capabilities_Info;


typedef struct Vulkan_Physical_Device_Suitable
{
    VkPhysicalDevice physical_device;
    u32 physical_device_index;
} Vulkan_Physical_Device_Suitable;


typedef struct Vulkan_Physical_Device_Heuristic
{
    bool dedicated_transfer;
    s32 transfer_queue_index;

    bool dedicated_compute;
    s32 compute_queue_index;

    bool dedicated_transfer_compute_sharing;

    s32 graphics_queue;
    s32 present_queue;

    s32 score;
} Vulkan_Physical_Device_Heuristic;


typedef struct vulkan_physical_device_requirements
{
    bool graphics;
    bool present;
    bool compute;
    bool transfer;

    // darray
    const char** device_extension_names;

    bool sampler_anisotropy;
    bool discrete_gpu;
    bool integrated_gpu;
} Vulkan_Physical_Device_Requirements;

typedef struct vulkan_physical_device_queue_family_info
{
    u32 graphics_family_index;
    u32 present_family_index;
    u32 compute_family_index;
    u32 transfer_family_index;
} vulkan_physical_device_queue_family_info;

#define VULKAN_COMMAND_BUFFER_IMAGE_BARRIER_MAX_COUNT 64
#define VULKAN_COMMAND_BUFFER_BUFFER_BARRIER_MAX_COUNT 64
#define VULKAN_COMMAND_BUFFER_MEMORY_BARRIER_MAX_COUNT 8

typedef struct Vulkan_Command_Buffer
{
    // VkCommandPool command_pool;
    u32 id;
    VkCommandBuffer handle;
    Vulkan_Queue_Type queue_type;
    Vulkan_Command_Buffer_State state;

    //one per thread for nice work distribution, same threading access rules, dont share resources
    // VkCommandBuffer* secondary_buffers;
    // u32 secondary_count;

    //TODO: size for something decent, and if full just flush the barriers
    // you could do pool allocation or dynamic sizing, but probably not needed
    VkImageMemoryBarrier2 image_barrier[VULKAN_COMMAND_BUFFER_IMAGE_BARRIER_MAX_COUNT];
    u32 image_barrier_count;
    u32 image_barrier_count_max;
    VkBufferMemoryBarrier2 buffer_barrier[VULKAN_COMMAND_BUFFER_BUFFER_BARRIER_MAX_COUNT];
    u32 buffer_barrier_count;
    u32 buffer_barrier_count_max;
    VkMemoryBarrier2 memory_barrier[VULKAN_COMMAND_BUFFER_MEMORY_BARRIER_MAX_COUNT];
    u32 memory_barrier_count;
    u32 memory_barrier_count_max;
} Vulkan_Command_Buffer;

typedef struct Vulkan_Texture_Pending_Upload
{
    Madness_Texture* madness_texture;
    Vulkan_Texture* vulkan_texture;
    Vulkan_Command_Buffer* command_buffer;
    u64 timeline_semaphore_value;
    u64 bindless_index;
} Vulkan_Texture_Pending_Upload;

typedef struct Vulkan_Shader_Stage
{
    VkShaderModuleCreateInfo create_info;
    VkShaderModule handle;
    VkPipelineShaderStageCreateInfo shader_stage_create_info;
} Vulkan_Shader_Stage;


typedef struct Vulkan_Buffer
{
    // u64 total_size;
    // VkBufferUsageFlagBits usage;
    VkDeviceMemory memory;
    VkBuffer handle;

    //VkDeviceSize are typedefs for u64's
    u64 current_offset;
    u64 capacity;
    Vulkan_Buffer_Type type;
    u8* mapped_data; // optional
} Vulkan_Buffer;


typedef struct Vulkan_Transfer_Buffer_Pending_Upload
{
    VkDeviceSize staging_offset;
    VkDeviceSize size;
    // VkSemaphore semaphore;
    u64 semaphore_wait_value;
} Vulkan_Staging_Buffer_Pending_Upload;


typedef struct Vulkan_Shader_Pipeline
{
    VkPipelineLayout pipeline_layout;
    VkPipeline handle;
} Vulkan_Shader_Pipeline;



typedef struct Vulkan_SKMesh_Draw
{
    u32 transform_idx;
    u32 material_idk;
    u32 joint_idx;
    u32 weight_idx;
    u32 skinned_matrix_idx;
    u32 vertex_offset_count;
} Vulkan_Skinned_Draw;



typedef struct Mesh_Render_Record
{
    //passed in by the cpu mesh system, is a reference
    Madness_SubMesh* submesh_data;


    //data managed by the mesh system, to know where it is in the buffer and likely to change due to defragging
    u64* vertex_color_bytes_offset;
    u64* tangent_bytes_offset;
    u64* vertex_bytes_offset;
    u64* normal_bytes_offset;
    u64* uv_bytes_offset;
    u64* indices_bytes_offset;


    //indirect draw data
    u32* index_count; // how large is the data
    u32* vertex_count_offset; //in vec3
    u32* index_offset_count; //offset into the index buffer
    Index_Type* index_type;

    u32 mesh_id;
    u32 submesh_count;

    //when this hits zero the asset is ready for usage
    u8 pending_uploads;

    bool is_uploaded;
} Mesh_Render_Record;

typedef struct Skinned_Mesh_Render_Record
{
    //passed in by the cpu mesh system, is a reference
    Madness_SubMesh* submesh_data;
    Madness_Skinned_SubMesh* skinned_submesh_data;


    //data managed by the mesh system, to know where it is in the buffer and likely to change due to defragging
    u64* vertex_color_bytes_offset;
    u64* tangent_bytes_offset;
    u64* vertex_bytes_offset;
    u64* normal_bytes_offset;
    u64* uv_bytes_offset;
    u64* indices_bytes_offset;

    u64* joints_byte_offset;
    u64* weight_byte_offset;


    //just the offset divided by the stride of either the joint of weight
    //look up values into the skinned buffer, might not want to keep it here, we will see
    u64* joint_idx;
    u64* weight_idx;

    //indirect draw data
    u32* index_count; // how large is the data
    u32* vertex_count_offset; //in vec3
    u32* index_offset_count; //offset into the index buffer
    Index_Type* index_type;

    u32 mesh_id;
    u32 submesh_count;

    //when this hits zero the asset is ready for usage
    u8 pending_uploads;

    bool is_uploaded;
} Skinned_Mesh_Render_Record;



typedef struct Mesh_Unfinished_Upload
{
    u32 submesh_id;
    Vulkan_Mesh_Data_Type type;
    Buffer_Handle buffer_handle;
    u64 bytes;
    void* data;
} Mesh_Unfinished_Upload;


typedef struct Mesh_Gpu_Upload_Pending
{
    u32 submesh_id;
    Vulkan_Mesh_Data_Type type;
    u64 timeline_semaphore_value;
} Mesh_Gpu_Upload_Pending;




typedef struct Vulkan_Shader_Batch
{
    const char* shader_name;

    Shader_PSO shader_pso;

    //TODO: you should really just use shader_info
    // Shader_Info shader_info;

    Shader_Pipeline_Hash pipeline_hash;


    Vulkan_Shader_Pipeline pipeline;
    Vulkan_Shader_Pipeline wireframe_pipeline;

    // u32 pc_size;
    // void* pc_data;
} Vulkan_Shader_Batch;


#define AVAILABLE_TEXTURES 100
#define RENDERPASS_TEXTURES 20

typedef struct Vulkan_Shader_System
{
    Vulkan_Shader_Pipeline pipeline_references[AVAILABLE_TEXTURES];
    u32 pipeline_indexes;

    //idk if i need this
    Pipeline_Handle default_pipeline_handle;


    //TODO: I would look into this if sorting my draw calls starts to become an issue
    // https://realtimecollisiondetection.net/blog/?p=86

    //TODO: temp value for now, should probably be a dynamic array
    Vulkan_Shader_Batch shader_batch[MAX_SHADER_COUNT];
    u32 shader_batch_count;



    //the shader name is the lookup
    //we want the pointer to the shader batch,
    HASH_SET(Material_Key)* shader_batch_hash_set;




} Vulkan_Shader_System;


typedef struct vulkan_shader_default
{
    Vulkan_Shader_Pipeline default_shader_pipeline;

    //TODO: temporary for now
    VkDescriptorSetLayout descriptor_set_layout;

    VkDescriptorSet* descriptor_sets;
    u32 descriptor_set_count;
} vulkan_shader_default;

typedef struct vertex_3d
{
    vec3s position;
    vec3s color;
    vec2s padding;
} vertex_3d;

typedef struct vertex_tex
{
    // alignas(16) vec3 position;
    // alignas(16) vec3 color;
    // alignas(16) vec2 texture;
    vec3s position;
    vec3s color;
    vec2s texture;
} vertex_tex;


typedef struct vulkan_bindless_descriptors
{
    VkDescriptorSetLayout descriptor_set_layout;
    VkDescriptorSet* descriptor_sets; //darray, the number of max frames in use
    u32 descriptor_set_count;
    // Descriptor_Type descriptor_type; // uniform, textures, sbo
} vulkan_bindless_descriptors;


typedef struct global_descriptor_sets
{
    vulkan_bindless_descriptors uniform_descriptors;
    vulkan_bindless_descriptors texture_descriptors;
    vulkan_bindless_descriptors storage_descriptors;
} global_descriptor_sets;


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

typedef struct Light_System
{
    //each type is an array of them
    Directional_Light* directional_lights;
    u32 directional_light_count;

    Point_Light* point_lights;
    u32 point_light_count;

    Spot_Light* spot_lights;
    u32 spot_light_count;


    Buffer_Frame_Handle directional_light_ssbo_handle;
    Buffer_Frame_Handle directional_light_shadow_ssbo_handle;

    Buffer_Frame_Handle point_light_ssbo_handle;
    Buffer_Frame_Handle point_light_shadow_ssbo_handle;

    Buffer_Frame_Handle spot_light_ssbo_handle;
    Buffer_Frame_Handle spot_light_shadow_ssbo_handle;
} Light_System;


typedef struct Global_Ubo
{
    //this can basically be as largae as a i want, the max limit is 64 kib
    mat4s view;
    mat4s proj;


    VkDeviceAddress directional_lights_address;
    VkDeviceAddress directional_lights_shadow_address;
    u32 directional_shadow_map_index;
    u32 directional_lights_count;

    VkDeviceAddress spot_lights_address;
    VkDeviceAddress spot_lights_shadow_address;
    u32 spot_light_shadow_map_index;
    u32 spot_lights_count;



    VkDeviceAddress point_lights_address;
    VkDeviceAddress point_lights_shadow_address;
    u32 point_light_shadow_map_index;
    u32 point_lights_count;

    //camera
    vec4s camera_position;
    vec2s screen_dimensions;



    f32 time;
    Render_Mode render_mode;


    //global list of buffer resources

    //meshes
    VkDeviceAddress vertex_buffer;
    VkDeviceAddress normal_buffer;
    VkDeviceAddress uv_buffer;
    VkDeviceAddress tangent_buffer;

    //sk meshes
    VkDeviceAddress joint_buffer;
    VkDeviceAddress weight_buffer;
    VkDeviceAddress skinned_matrix_buffer;

    //global transforms
    VkDeviceAddress transform_buffer;

    //materials
    VkDeviceAddress material_buffer;
    VkDeviceAddress material_record_buffer;

    VkDeviceAddress texture_table;


} Global_Ubo;


typedef struct Descriptor_System
{
    VkDescriptorPool bindless_descriptor_pool;

    vulkan_bindless_descriptors uniform_descriptors;
    vulkan_bindless_descriptors texture_descriptors;
    vulkan_bindless_descriptors storage_descriptors;

    u32 uniform_count;
    u32 texture_count;
    u32 storage_count;
    u32 attachment_count;
} Descriptor_System;



typedef struct Vulkan_Texture_System
{
    Vulkan_Texture default_texture;
    Vulkan_Texture error_texture;

    Vulkan_Texture textures[MAX_TEXTURE_COUNT];
    // count up for now, releasing is another issue
    u32 available_texture_indexes;


    //meant to be textures internal to the renderer, like renderpass textures
#define VULKAN_INTERNAL_RENDERER_TEXTURES_COUNT 64u
    //they start from the offset of max texture count
    // Vulkan_Texture renderer_textures[VULKAN_INTERNAL_RENDERER_TEXTURES_COUNT];
    u32 renderer_texture_indexes;
    u32 renderer_texture_indexes_max;


    // maps a texture index to the texture slot
    // we do this so that textures that have not finished uploading yet will use the default or fallback texture
    // it also makes it easier to stream in mipmaps or texture levels
    //TODO: this should really be a
    Buffer_Frame_Handle texture_table_buffer;
    u32 texture_table[MAX_TEXTURE_COUNT]; // the texture index maps to the texture index we want to use either 0 or the actual index
    u64 texture_table_max_size;


    // hash_table* texture_file_to_handle; //TODO:
    // hash_table* texture_file_to_usage_count; or // hash_table* handle_to_usage_count

    //since textures could be read this frame, we wait a frame to delete them
    RING_QUEUE_TYPE(Vulkan_Texture)* texture_deletion_queue;


    //textures who's uploads we are waiting on
    ARRAY_TYPE(Vulkan_Texture_Pending_Upload)* texture_pending_array;

    //TODO: better tracking for this, like on free, and all the functions which create a texture
    u64 texture_memory_usage;

} Vulkan_Texture_System;

typedef struct Buffer_System
{
    u32 frames_in_flight;

    //one for each frame in flight
    Vulkan_Buffer* global_ubo;
    u32 global_ubo_buffer_size;
    u32 global_ubo_count;

    //per frame staging buffer
    //NOTE: both the frame staging and per frame buffers buffers are reset every frame to the start,
    // so that data uploads start from the beggining, and prevents the user from forgetting to reset the offset to 0
    Vulkan_Buffer* per_frame_staging_buffers;
    u32 frame_staging_buffers_size;
    u32 frame_staging_buffer_count;

    //general per frame buffers, things like draw, transform, etc
    Vulkan_Buffer* per_frame_buffers;
    u32 frame_buffers_memory_usage;
    u32 frame_buffer_current_count;
    u32 frame_buffer_max_count;


    //array
    Vulkan_Buffer* static_buffers;
    u32 buffers_size; // total we have to be given out, nice for tracking mem usage
    u32 buffer_current_count; // current amount given out

    /*
    struct buffer_resize_request
    {
        Buffer_Handle old_buffer_handle;
        u32 old_size;
        Buffer_Handle new_buffer_handle;
        u32 new_size;
        u64 semaphore_wait_value;
    };*/
    // used for async resource uploads
    // we have one large buffer and we simply just make sure the ranges in use are not given out,
    // until the semaphores are finished
    Vulkan_Buffer upload_staging_buffer;
    ARRAY_TYPE(Vulkan_Staging_Buffer_Pending_Upload)* staging_upload_pending_array;
    Free_List* upload_staging_free_list;


    VkSemaphore timeline_transfer_upload_semaphore;

    u32 current_frame_index;

    //TODO: queries for size
    /*
    u64 temp = vulkan_context->device.properties.limits.maxStorageBufferRange;
    u64 temp1 = vulkan_context->device.properties.limits.maxUniformBufferRange;
    u64 temp3 = vulkan_context->device.properties.limits.maxMemoryAllocationCount;
    */
} Buffer_System;


typedef struct pipeline_cache_file_header
{
    //mpipe
    u32 magic; // an arbitrary magic header to make sure this is actually our file
    u32 data_size; // equal to *pDataSize returned by vkGetPipelineCacheData

    u32 vendor_id; // equal to VkPhysicalDeviceProperties::vendorID
    u32 device_id; // equal to VkPhysicalDeviceProperties::deviceID
    u32 driver_version; // equal to VkPhysicalDeviceProperties::driverVersion
    u32 driver_abi; // equal to sizeof(void*)

    u8 uuid[VK_UUID_SIZE]; // equal to VkPhysicalDeviceProperties::pipelineCacheUUID
} pipeline_cache_file_header;

typedef struct Vulkan_Pipeline_Cache
{
    VkPipelineCache handle;
} Vulkan_Pipeline_Cache;


typedef struct UI_Renderer
{
    Buffer_Handle ui_vertex_buffer_handle;
    Buffer_Handle ui_index_buffer_handle;
    Buffer_Frame_Handle ui_material_ssbo_handle;

    u64 draw_count;

    UI_Render_Packet* madness_ui_render_packet;


    //insanity ui
    Insanity_UI_Render_Packet* insanity_ui_render_packet;
    Buffer_Frame_Handle insanity_ui_material_ssbo_handle;
    u64 insanity_ui_draw_count;
} UI_Renderer_Backend;

typedef struct Chaos_UI_Backend
{
    Buffer_Handle ui_vertex_buffer_handle;
    Buffer_Handle ui_index_buffer_handle;

    Chaos_UI_Render_Packet* cui_render_packet;

    //material buffers
    Buffer_Frame_Handle cui_ssbo_handle;

    //pipelines
    Vulkan_Shader_Pipeline cui_pipeline;
    Vulkan_Shader_Pipeline cui_wireframe_pipeline;


    u64 chaos_ui_draw_count;
} Chaos_UI_Renderer_Backend;

typedef struct Sprite_Backend
{
    u16 sprite_indices[6];
    VkIndexType index_type;

    Buffer_Handle sprite_index_buffer;

    Buffer_Frame_Handle sprite_ssbo;
    u64 draw_count;


} Sprite_Renderer;


typedef struct Vulkan_Mesh_System
{
    Buffer_Handle vertex_buffer_handle;
    Buffer_Handle index_buffer_handle;
    Buffer_Handle normal_buffer_handle;
    Buffer_Handle uv_buffer_handle;
    Buffer_Handle tangent_buffer_handle;
    // Buffer_Handle vertex_color_handle; // TODO:

    //using these to test the global staging buffer
    Buffer_Handle joint_buffer_handle;
    Buffer_Handle weight_buffer_handle;


    //TODO: TEMP CODE, need a free list for this
    u32 vertex_offset_count;
    u32 index_offset_count;

    u32 joint_offset;
    u32 weight_offset;

    Mesh_Render_Record mesh_render_record[MAX_MESH_COUNT];
    u32 mesh_record_count;
    Skinned_Mesh_Render_Record skinned_render_record[MAX_SKINNED_MESH_COUNT];
    u32 skinned_record_count;

    //for uploads we still need to make, but haven't been able to
    //ex: not enough staging memory this frame
    ARRAY_TYPE(Mesh_Unfinished_Upload)* mesh_not_yet_uploaded_array;
    //for uploads, we are waiting on to finish
    ARRAY_TYPE(Mesh_Gpu_Upload_Pending)* mesh_submitted_pending_array;

    ARRAY_TYPE(Mesh_Unfinished_Upload)* skinned_not_yet_uploaded_array;
    ARRAY_TYPE(Mesh_Gpu_Upload_Pending)* skinned_submitted_pending_array;



} Vulkan_Mesh_System;

typedef struct Particle_Render
{
    //particle render data
    Buffer_Frame_Handle particle_render_data_buffer_handle;


    //draw buffer
    Buffer_Frame_Handle particle_draw_buffer_handle;


    Vulkan_Particle_Renderable* particle_draw;
    u32 particle_draw_count;

    Vulkan_Shader_Pipeline spherical_billboard_pipeline;
    Vulkan_Shader_Pipeline wireframe_spherical_billboard_pipeline;

} Particle_Render;

typedef struct Vulkan_Render_Thread
{
    //contains info for one thread

    //SPEC: one command pool per queue per thread
    //command buffers are only usable on the thread the pool spawned them from
    VkCommandPool pool;
    Vulkan_Command_Buffer command_buffer[MAX_VULKAN_COMMAND_BUFFERS];
} Vulkan_Render_Thread;

typedef struct Transfer_Command_Buffer_In_Flight
{
    Vulkan_Command_Buffer* command_buffer;
    VkSemaphore timeline_semaphore;
    u64 semaphore_value;
} Transfer_Command_Buffer_In_Flight;

typedef struct Vulkan_Transfer_Queue
{
    VkCommandPool pool;

    //these are aync resources flushed per frame
    //one command buffer is given out per frame, if any work, of any kind, is needed to be done
    Vulkan_Command_Buffer command_buffer[MAX_VULKAN_COMMAND_BUFFERS];
    u32 command_buffer_count;

    VkSemaphoreSubmitInfo signal_semaphore_info[100];
    uint32_t signal_semaphore_info_count;

    VkSemaphoreSubmitInfo wait_semaphore_info[100];
    uint32_t wait_semaphore_info_count;

    bool semaphore_incremented_this_frame;
    VkSemaphore timeline_semaphore;
    u64 semaphore_value;
    ARRAY_TYPE(Transfer_Command_Buffer_In_Flight)* transfer_command_buffer_in_flight;

    /* TODO:
    //ones we want to send to other systems
    VkSemaphoreSubmitInfo* wait_semaphore_to_graphics_transfer;
    uint32_t waitSemaphoreInfoCount;

    VkSemaphoreSubmitInfo* wait_semaphore_to_compute_transfer;
    uint32_t waitSemaphoreInfoCount_compute;
    */
} Vulkan_Transfer_Queue;

typedef struct Vulkan_Compute_Queue
{
    VkCommandPool pool;

    //per frame
    Vulkan_Command_Buffer* command_buffer;
    u8 command_buffer_count;


    VkSemaphoreSubmitInfo signal_semaphore[100];
    u32 signal_semaphore_count;
    VkSemaphoreSubmitInfo wait_semaphore[100];
    u32 wait_semaphore_count;


    /* NOTE: not gonna support async rn because i dont need it
    //aync commands
    Vulkan_Command_Buffer async_command_buffer[MAX_VULKAN_COMMAND_BUFFERS];

    const VkSemaphoreSubmitInfo* pSignalSemaphoreInfos;
    uint32_t signalSemaphoreInfoCount;

    //transfer operations
    const VkSemaphoreSubmitInfo* compute_frame_signal_semaphore;
    uint32_t wait_graphics_transfer;
    const VkSemaphoreSubmitInfo* compute_frame_wait_semaphore;
    uint32_t wait_transfer_transfer;*/
} Vulkan_Compute_Queue;


typedef struct Vulkan_Graphics_Queue
{
    //SPEC: Only a single thread can be submitting to a given queue at any time.
    //so either a dedicated thread or a sync point for flushing the built up commands

    //SPEC: one command pool per queue family per thread

    Vulkan_Queue_Type type;
    VkCommandPool pool;


    //one per frame in flight
    Vulkan_Command_Buffer* graphics_command_buffer;
    u32 graphics_command_buffer_count;


    VkSemaphore* image_available_semaphore; // lets us know when an image is available
    VkSemaphore frame_complete_timeline_semaphore; // entire frame is complete


    //example: if the transfer and graphics are the same then, we simple dont do the transfer queue operations
    //might not be a bad idea to have something like this, helps synchronization
    // enum upload_intent{};

    //TODO: we can definelty just use a linked list with a pool allocator
    VkSemaphoreSubmitInfo wait_semaphore_info[100];
    u32 wait_semaphore_info_count;
    VkSemaphoreSubmitInfo signal_semaphore_info[100];
    u32 signal_semaphore_info_count;

    //above creates the submit info,
    //but it makes sense that the command buffers hold onto the info,
    //and queue just gather them up
    // VkSubmitInfo2 submit_info;
} Vulkan_Graphics_Queue;


typedef struct Vulkan_Queue_System
{
    // really good resource on command buffers and multithreading
    // https://docs.vulkan.org/samples/latest/samples/performance/command_buffer_usage/README.html


    //SPEC:
    // To record command buffers concurrently, the framework needs to manage resource pools per frame and per thread.
    // According to the Vulkan Spec:
    // A command pool must not be used concurrently in multiple threads.
    // The application must not allocate and/or free descriptor sets from the same pool in multiple threads simultaneously.


    // SPEC:
    // Resetting a command pool recycles all of the resources from all of the command buffers allocated from the command pool back to the command pool. All command buffers that have been allocated from the command pool are put in the initial state.
    // Any primary command buffer allocated from another VkCommandPool that is in the recording or executable state and has a secondary command buffer allocated from commandPool recorded into it, becomes invalid.
    //NOTE: basically for our per frame data, we should reset the pool,
    // but that also means our secondary level command buffers need to be reallocated

    //NOTE: we have two distinct categories, per frame and sync
    //both are submitted at the end of the frame, but the buffer lifetimes are different
    //per frame buffers are guaranteed to be accessible that frame


    VkQueue graphics_queue;
    VkCommandPool graphics_pool;
    s32 graphics_queue_index;
    Vulkan_Graphics_Queue graphics_render_queue;


    VkQueue transfer_queue;
    VkCommandPool transfer_pool;
    s32 transfer_queue_index;
    Vulkan_Transfer_Queue transfer_render_queue;

    Vulkan_Compute_Queue compute_render_queue;
    VkQueue compute_queue;
    VkCommandPool compute_pool;
    s32 compute_queue_index;

    ring_queue* queue_ownership_change_transfer_to_graphics;
    ring_queue* queue_ownership_change_transfer_to_compute;
    ring_queue* queue_ownership_change_compute_to_graphics;
} Vulkan_Queue_System;


typedef struct Vulkan_CPU_Allocator
{
    bool init;
    // VkAllocationCallbacks allocation_callbacks;
} Vulkan_CPU_Allocator;

typedef struct Renderer
{
    bool is_init;


    Camera main_camera;
    Render_Mode mode;
    Render_Lighting_Type light_type; //TODO: hookup to the global ubo

    bool draw_debug_axis;
    bool should_cull;
    bool wireframe_mode;
    bool use_orthographic_projection;
    bool use_frame_graph; //for testing remove when frame graph is done


    Allocator allocator; // total memory for the entire renderer
    Allocator frame_allocator;
    Heap_Allocator* heap_allocator;

    Input_System* input_system; //meant only to be used for debugging
    //general resources taken from the resource system
    Vulkan_Shader_System* shader_system;
    Sprite_Renderer* sprite_renderer;
    Vulkan_Mesh_System* mesh_system;
    Particle_Render* particle_render;

    //renderer systems
    Vulkan_Queue_System* queue_system;
    Buffer_System* buffer_system;
    Vulkan_Texture_System* texture_system;
    Light_System* light_system;
    Descriptor_System* descriptor_system;

    UI_Renderer_Backend* ui_renderer;
    Chaos_UI_Renderer_Backend* cui_renderer;

    //Per Frame Data
    Buffer_Frame_Handle skinned_matrix_buffer;
    Buffer_Frame_Handle transform_buffer_handle;
    Buffer_Frame_Handle material_buffer;
    Buffer_Frame_Handle material_record_buffer;

    Vulkan_Mesh_Render_List mesh_render_list;
    Vulkan_Skinned_Mesh_Render_List skinned_render_list;


    //pipelines
    Vulkan_Pipeline_Cache* pipeline_cache;

    Vulkan_Shader_Pipeline ui_pipeline;
    Vulkan_Shader_Pipeline ui_wireframe_pipeline;
    Vulkan_Shader_Pipeline text_pipeline;
    Vulkan_Shader_Pipeline sprite_pipeline;

    Vulkan_Shader_Pipeline predepth_mesh_pipeline;
    Vulkan_Shader_Pipeline predepth_skinned_mesh_pipeline;



    //lights
    //NOTE: each light needs a texture, for now ill limit it to a pool of texture's,
    // but i'll need a solution at some point
    //TODO: update the material pipeline, and set piepline states
    Vulkan_Texture directional_shadow_texture;
    Vulkan_Shader_Pipeline directional_shadow_mesh_pipeline;
    Vulkan_Depth_Bias directional_depth_bias;

    Vulkan_Texture spot_light_shadow_texture;
    Vulkan_Shader_Pipeline spot_light_shadow_pipeline;

    Vulkan_Texture_Cubemap point_light_shadow_texture;
    Vulkan_Shader_Pipeline point_light_shadow_pipeline; //this has to be a 3d cubemap



    ////// Instance and Device //////


    //Instance
    VkInstance instance;

    //Validation Layer
    VkAllocationCallbacks* vk_allocator_callback;
    // Vulkan_Allocator* vulkan_allocator;
    VkDebugUtilsMessengerEXT debug_messenger;


    //device
    VkPhysicalDevice physical_device;
    u32 physical_device_index;

    VkPhysicalDeviceDescriptorIndexingProperties descriptor_indexing_properties;
    VkPhysicalDeviceFeatures2 features2;
    VkPhysicalDeviceProperties2 properties2;
    VkPhysicalDeviceMemoryProperties2 physical_device_memory;

    ARRAY_TYPE(VkQueueFamilyProperties)* queue_family_properties;
    // Vulkan_Physical_Device_Heuristic device_heuristic; // copy

    s32 transfer_queue_index;
    s32 compute_queue_index;
    s32 graphics_queue_index;
    s32 present_queue_index;

    VkDevice logical_device;

    VkQueue transfer_queue;
    VkQueue compute_queue;
    VkQueue graphics_queue;
    VkQueue present_queue;


    VkCommandPool graphics_command_pool;
    VkCommandPool transfer_command_pool;
    VkCommandPool compute_command_pool;

    // debug labels loaded functions
    PFN_vkCmdBeginDebugUtilsLabelEXT debug_label_start;
    PFN_vkCmdEndDebugUtilsLabelEXT debug_label_end;

    ////// Swapchain and Surface //////

    VkFormat depth_format;
#define VULKAN_MAX_FRAMES_IN_FLIGHT 2 //
    u8 max_frames_in_flight;
    u32 frame_idx; // = 0;
    u64 next_signal_value; // = MaxFramesInFlight + 1;

    //used by the current frame
    u32 current_frame_index;
    u64 frame_signal_value;

    //Surface
    VkSurfaceKHR surface;
    // The framebuffer's current width and height.
    u32 framebuffer_width;
    u32 framebuffer_height;
    //temp values holder for our framebuffer values, checked once a frame if changed
    u32 framebuffer_width_new;
    u32 framebuffer_height_new;

    Vulkan_Swapchain_Capabilities_Info swapchain_capabilities;
    Vulkan_Swapchain swapchain;
    bool recreating_swapchain;
    bool recreate_swapchain;


    //IMGUI STUFF
    // VkDescriptorPool imgui_descriptor_pool;
} Renderer;


#endif //VULKAN_STRUCT_TYPES_H
