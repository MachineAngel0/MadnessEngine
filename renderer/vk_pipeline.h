#ifndef VK_PIPELINE_H
#define VK_PIPELINE_H

#include "vk_shader.h"

#define SHADER_PATH "../renderer/shaders/"

//TODO: mutltisampling
//making the assumption that the shader will have both .vert and .frag, throw an error otherwise

//used in mesh and currently particles types (TODO: might move out the particles)
bool vulkan_pipeline_graphics_create(Renderer* renderer, const char* shader_name, Shader_Blend_Mode blend_mode,
                                     bool two_sided,
                                     Vulkan_Shader_Pipeline* out_pipeline,
                                     Vulkan_Shader_Pipeline* out_wire_frame_pipeline);

bool vulkan_pipeline_predepth_create(Renderer* renderer, const char* shader_name, Vulkan_Shader_Pipeline* out_pipeline);
bool vulkan_pipeline_shadowmap_create(Renderer* renderer, const char* shader_name, Vulkan_Shader_Pipeline* out_pipeline, VkFormat depth_format, float
                                      depth_bias);

void vulkan_pipeline_destroy(Renderer* renderer, Vulkan_Shader_Pipeline* pipeline);


bool vulkan_pipeline_compute_create(void);

const char* pipeline_cache_file_path_win32 = "../renderer/pipeline_cache_win32.bin";
const char* pipeline_cache_file_path_linux = "../renderer/pipeline_cache_linux.bin";

#define pipeline_cache_magic_number 79846

void vulkan_pipeline_cache_read_from_file(Renderer* renderer, Vulkan_Pipeline_Cache* pipeline_info,
                                          u8** pipeline_cache_data, size_t* pipeline_cache_size);

Vulkan_Pipeline_Cache* vulkan_pipeline_cache_init(Renderer* renderer);
bool vulkan_pipeline_cache_deinit(Renderer* renderer);

void vulkan_pipeline_cache_write_to_file(Renderer* renderer, Vulkan_Pipeline_Cache* pipeline_cache);


#endif
