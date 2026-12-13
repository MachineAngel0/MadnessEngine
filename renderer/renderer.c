#include "renderer.h"
#include "camera.h"
#include "debug_draw.h"
#include "vulkan_lights.h"
#include "vulkan_shader_system.h"
#include "vk_command_buffer.h"
#include "vk_descriptors.h"
#include "vk_image.h"
#include "vk_pipeline.h"
#include "vk_framegraph.h"
#include "vk_shader.h"
#include "vk_sync.h"
#include "maths/math_lib.h"
#include "pipelines/sprite_render.h"
#include "pipelines/ui_render.h"
#include "vulkan_mesh_system.h"
#include "vulkan_texture_system.h"
#include "pipelines/chaos_ui_render.h"
#include "pipelines/particle_render.h"
#include "profiler.h"
#include "logger.h"

bool renderer_on_key(const Event_Type code, String sender, String listener_inst, Event_Data context)
{
    /*
    if (code == EVENT_KEY_RELEASED)
    {
        uint16_t key_code = context.data.u16[0];
        FATAL("released key %hu", key_code);
    }*/
    return false;
}


Renderer* renderer_init(Platform_State* platform_state, Platform_Window_Config platform_config,
                        Memory_System* memory_system,
                        Input_System* input_system)
{
    MASSERT(platform_state);
    MASSERT(memory_system);
    MASSERT(input_system);
    MASSERT(event_system);

    PROFILE_ZONE(renderer_init)


    Renderer* renderer = memory_system_alloc(memory_system, sizeof(Renderer), MEMORY_SUBSYSTEM_RENDERER);
    memset(renderer, 0, sizeof(Renderer));


    //grab the input system if its valid
    if (input_system)
    {
        renderer->input_system = input_system;
    }


    event_register(EVENT_KEY_RELEASED, STRING("RENDERER"), renderer_on_key);


    //set up memory for the renderer
    u64 allocator_renderer_mem_size = MB(256);
    u64 frame_arena_mem_size = MB(256);
    u64 heap_mem_size = MB(16);


    void* renderer_system_mem = memory_system_alloc(memory_system, allocator_renderer_mem_size,
                                                    MEMORY_SUBSYSTEM_RENDERER);
    allocator_init(&renderer->allocator, renderer_system_mem, allocator_renderer_mem_size, "Renderer Persistent");

    void* frame_arena_mem = memory_system_alloc(memory_system, allocator_renderer_mem_size,
                                                MEMORY_SUBSYSTEM_RENDERER);
    allocator_init(&renderer->frame_allocator, frame_arena_mem, frame_arena_mem_size, "Renderer Frame");


    renderer->heap_allocator = memory_system_heap_allocator_create(memory_system, heap_mem_size,
                                                                   MEMORY_SUBSYSTEM_RENDERER, "RENDERER HEAP");


    // vulkan_context vk_context = renderer_internal.vulkan_context;


    camera_init(&renderer->main_camera);
    renderer->main_camera; // TODO: temp code
    renderer->main_camera.pos = (vec3s){-2.4f, 3.8f, 3.8f};

    renderer->main_camera.pitch = -25.0f;
    renderer->main_camera.yaw = 148.0f;


    renderer->is_init = false;
    renderer->draw_debug_axis = true;
    // vulkan_context vulkan_context;

    //get the size for the default window from the app config
    //if these aren't set we use 800/600 for default
    renderer->framebuffer_width = (platform_config.start_width != 0)
                                      ? platform_config.start_width
                                      : 600;
    renderer->framebuffer_height = (platform_config.start_height != 0)
                                       ? platform_config.start_height
                                       : 600;
    //set this as well
    renderer->framebuffer_width_new = renderer->framebuffer_width;
    renderer->framebuffer_height_new = renderer->framebuffer_height;


    renderer->mode = RENDER_MODE_NONE;
    renderer->light_type = Render_Lighting_Type_PBR;

    //TODO: dont really need rn and its only for host (cpu) memory
    // renderer->vk_allocator_callback = allocator_alloc(&renderer->allocator, sizeof(VkAllocationCallbacks));
    // vulkan_allocator_init(renderer);

    //create the instance
    if (!vulkan_instance_create(renderer))
    {
        M_ERROR("Failed to create vulkan instance!");
        return false;
    }
    // get surface from the platform layer, needed before device creation
    if (!platform_create_vulkan_surface(platform_state, renderer))
    {
        M_ERROR("Failed to find vulkan surface from platform!");
        return false;
    }

    //allow the window to resize at this point. NOTE: might want to move this to the end of init
    renderer->is_init = true;


    // Device creation
    if (!vulkan_device_create2(renderer))
    {
        M_ERROR("Failed to create vulkan device!");
        return false;
    }


    //NOTE: semaphores must be per swapchain image, fence is per frame in flight
    renderer->frame_idx = 0;
    renderer->current_frame_index = 0;
    renderer->max_frames_in_flight = VULKAN_MAX_FRAMES_IN_FLIGHT;
    // TODO: this has to be the minimum whatever the swapchain count it
    renderer->next_signal_value = renderer->max_frames_in_flight + 1;

    // Swapchain

    vulkan_swapchain_create(
        renderer,
        renderer->framebuffer_width,
        renderer->framebuffer_height,
        &renderer->swapchain);


    // vulkan_renderpass_create_new(renderer);


    // Create command buffers.
    renderer->queue_system = vulkan_queue_system_init(renderer);


    // Create Descriptor Pool
    renderer->descriptor_system = descriptor_pool_allocator_init(renderer);


    //BUFFER SYSTEM
    renderer->buffer_system = buffer_system_init(renderer,
                                                 renderer->max_frames_in_flight);

    renderer->pipeline_cache = vulkan_pipeline_cache_init(renderer);

    vulkan_frame_data_init(renderer);
    vulkan_render_list_init(renderer, &renderer->mesh_render_list, &renderer->skinned_render_list);


    // Texture System
    renderer->texture_system = vulkan_texture_system_init(renderer);
    //Shader System
    renderer->shader_system = vulkan_shader_system_init(renderer);
    // Light System
    renderer->vulkan_light_system = vulkan_light_system_init(renderer);

    //System specific draws
    // Mesh System
    renderer->mesh_system = vulkan_mesh_system_init(renderer);

    //Particle System
    renderer->particle_render = particle_renderer_init(renderer);

    // Sprite Backend
    renderer->sprite_renderer = sprite_render_init(renderer);

    // UI Backend
    renderer->ui_renderer = ui_render_init(renderer);
    renderer->cui_renderer = chaos_ui_render_init(renderer);

    madness_imgui_init(platform_state, renderer);


    //debug draw utility
    debug_draw_system_init(renderer, memory_system);


    //Pipelines
    ui_shader_create(renderer, &renderer->ui_pipeline, &renderer->ui_wireframe_pipeline, renderer->pipeline_cache);
    text_shader_create(renderer, &renderer->text_pipeline, renderer->pipeline_cache);
    sprite_shader_create(renderer, &renderer->sprite_pipeline, renderer->pipeline_cache);

    //predepth pipeline
    vulkan_pipeline_predepth_create(renderer, "depth_mesh", &renderer->predepth_mesh_pipeline);
    vulkan_pipeline_predepth_create(renderer, "depth_skinned_mesh", &renderer->predepth_skinned_mesh_pipeline);


    //Pipeline Cache
    vulkan_pipeline_cache_write_to_file(renderer, renderer->pipeline_cache);


    //SHADOW PASS TEXTURES
    VkFormat shadow_depth_format = VK_FORMAT_D32_SFLOAT; //; // VK_FORMAT_D32_SFLOAT_S8_UINT
    vulkan_texture_create_shadowmap(renderer, 2048 * 2, 2048 * 2, shadow_depth_format /*renderer->depth_format*/,
                                    &renderer->directional_shadow_texture);
    vulkan_pipeline_shadowmap_create(renderer, "shadow_directional", &renderer->directional_shadow_mesh_pipeline,
                                     shadow_depth_format,
                                     0.5f);
    renderer->directional_depth_bias = (Vulkan_Depth_Bias){
        .depth_bias_constant_factor = 1.25f,
        .depth_bias_slope_factor = 1.0f,
        .depth_bias_clamp = 0.05f,
    };


    //spotlight
    vulkan_texture_create_shadowmap(renderer, 1024, 1024, shadow_depth_format /*renderer->depth_format*/,
                                    &renderer->spot_light_shadow_texture);
    vulkan_pipeline_shadowmap_create(renderer, "shadow_spot_light", &renderer->spot_light_shadow_pipeline,
                                     shadow_depth_format,
                                     0.5f);

    //point light
    vulkan_texture_create_shadowmap_point_light(renderer, 1024, shadow_depth_format /*renderer->depth_format*/,
                                                &renderer->point_light_shadow_texture);
    vulkan_pipeline_shadowmap_create(renderer, "shadow_point_light", &renderer->point_light_shadow_pipeline,
                                     shadow_depth_format,
                                     0.5f);

    //point light
    // vulkan_texture_create_shadowmap(renderer, 1024, 1024, shadow_depth_format /*renderer->depth_format*/,
    //                             &renderer->point_light_shadow_texture);
    // vulkan_pipeline_shadowmap_create(renderer, "shadow_point_light", &renderer->point_light_shadow_pipeline, shadow_depth_format,
    //                              0.5f);


    INFO("VULKAN RENDERER INITIALIZED");


    PROFILE_ZONE_END(renderer_init)

    return renderer;
}


void renderer_update_global_ubo(Renderer* renderer, u64 current_frame_index)
{
    Global_Ubo ubo = {0};
    // quat q = quat_from_axis_angle(vec3_up(), deg_to_rad(90.0f) * clock->time_elapsed, true);
    // ubo.model = quat_to_rotation_matrix(quat_identity(), (vec3){0.0f, 0.0f, 0.0f});
    // glm::rotate(glm::mat4(1.0f), time * glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    // ubo.view = camera_get_view_matrix(&main_camera);
    ubo.view = camera_get_fps_view_matrix(&renderer->main_camera);
    // Perspective

    ubo.proj = camera_get_projection(&renderer->main_camera, renderer->framebuffer_width,
                                     renderer->framebuffer_height);

    if (renderer->use_orthographic_projection)
    {
        ubo.proj = glms_ortho(
            -20.0f, 20.0f, // left, right
            -20.0f, 20.0f, // bottom, top
            1.0f,
            96.f);

        ubo.proj.raw[1][1] *= -1.0f;
    }


    //directional light
    ubo.directional_lights_address = vulkan_buffer_get_frame_device_address(
        renderer, renderer->vulkan_light_system->directional_light_ssbo_handle);
    ubo.directional_lights_shadow_address = vulkan_buffer_get_frame_device_address(
        renderer, renderer->vulkan_light_system->directional_light_shadow_ssbo_handle);

    ubo.directional_shadow_map_index = renderer->directional_shadow_texture.bindless_index;
    ubo.directional_lights_count = renderer->vulkan_light_system->directional_light_count;

    //spot light
    ubo.spot_lights_address = vulkan_buffer_get_frame_device_address(
        renderer, renderer->vulkan_light_system->spot_light_ssbo_handle);
    ubo.spot_lights_shadow_address = vulkan_buffer_get_frame_device_address(
        renderer, renderer->vulkan_light_system->spot_light_shadow_ssbo_handle);

    ubo.spot_lights_count = renderer->vulkan_light_system->spot_light_count;
    ubo.spot_light_shadow_map_index = renderer->spot_light_shadow_texture.bindless_index;

    //point light
    ubo.point_lights_address = vulkan_buffer_get_frame_device_address(
        renderer, renderer->vulkan_light_system->point_light_ssbo_handle);

    ubo.point_lights_shadow_address = vulkan_buffer_get_frame_device_address(
        renderer, renderer->vulkan_light_system->point_light_shadow_ssbo_handle);

    ubo.point_lights_count = renderer->vulkan_light_system->point_light_count;
    ubo.point_light_shadow_map_index = renderer->point_light_shadow_texture.cubemap_bindless_index;


    ubo.camera_position = camera_get_world_position(&renderer->main_camera);
    ubo.screen_dimensions = (vec2s){renderer->framebuffer_width, renderer->framebuffer_height};
    ubo.time = platform_get_absolute_time();
    ubo.render_mode = renderer->mode;

    //global bda's
    //meshes
    ubo.vertex_buffer = vulkan_buffer_get_device_address(renderer, renderer->mesh_system->vertex_buffer_handle);
    ubo.normal_buffer = vulkan_buffer_get_device_address(renderer, renderer->mesh_system->normal_buffer_handle);
    ubo.tangent_buffer = vulkan_buffer_get_device_address(renderer, renderer->mesh_system->tangent_buffer_handle);
    ubo.uv_buffer = vulkan_buffer_get_device_address(renderer, renderer->mesh_system->uv_buffer_handle);
    ubo.joint_buffer = vulkan_buffer_get_device_address(renderer, renderer->mesh_system->joint_buffer_handle);
    ubo.weight_buffer = vulkan_buffer_get_device_address(renderer, renderer->mesh_system->weight_buffer_handle);
    ubo.skinned_matrix_buffer = vulkan_buffer_get_frame_device_address(
        renderer, renderer->skinned_matrix_buffer);
    ubo.transform_buffer = vulkan_buffer_get_frame_device_address(
        renderer, renderer->transform_buffer_handle);
    ubo.material_buffer = vulkan_buffer_get_frame_device_address(
        renderer, renderer->material_buffer);
    ubo.material_record_buffer = vulkan_buffer_get_frame_device_address(
        renderer, renderer->material_record_buffer);
    ubo.texture_table = vulkan_buffer_get_frame_device_address(
        renderer, renderer->texture_system->texture_table_buffer);

    // Copy the current matrices to the current frame's uniform buffer.
    // As we requested a host coherent memory type for the uniform buffer, the write is instantly visible to the GPU.
    Vulkan_Buffer* ubo_buffer = &renderer->buffer_system->global_ubo[renderer->current_frame_index];
    memcpy(ubo_buffer->mapped_data, &ubo,
           sizeof(Global_Ubo));
}

void renderer_update(Renderer* renderer, float delta_time, Render_Packet* render_packet)
{
    PROFILE_ZONE(renderer_update)

    MASSERT(renderer);


    //NOTE: only duplicate resources which are uploaded from the cpu to the gpu, not anything that lives on the gpu like textures
    // this includes, command buffers, sync objects, and cpu side uniform buffers
    // things that should not are, storage buffers, textures, descriptor sets, pipelines, render passes,


    /*
      At a high level, rendering a frame in Vulkan consists of a common set of steps:
      Wait for the frame we are on to finish
      Acquire an image from the swap chain
      Record a command buffer which draws the scene onto that image
      Submit the recorded command buffer
      Present the swap chain image
      */

    //semaphore orders queue operations (waiting happens on the GPU),
    //fences waits until all operations on the GPU are done, meant to sync CPU and GPU


    // first check if our swapchain is still valid
    if (renderer->recreate_swapchain)
    {
        // Wait for any operations to complete.
        vkDeviceWaitIdle(renderer->logical_device);
        recreate_swapchain(renderer);
        renderer->recreate_swapchain = false;
    }

    renderer->current_frame_index = renderer->frame_idx++ % renderer->max_frames_in_flight;
    renderer->frame_signal_value = renderer->next_signal_value++;
    const uint64_t frame_wait_value = renderer->frame_signal_value - renderer->max_frames_in_flight;

    // Wait for the execution of the frame - max_frame to complete on the cpu, making it available for use to for this frame
    timeline_semaphore_wait(renderer, &renderer->queue_system->graphics_render_queue.frame_complete_timeline_semaphore,
                            frame_wait_value);


    /* Acquire an image from the swap chain */
    // Pass along the semaphore that should signal when this completes.
    // This same semaphore will later be waited on by the queue submission to ensure this image is available.
    u32 image_index = 0;
    if (!vulkan_swapchain_acquire_next_image_index(
        renderer,
        &renderer->swapchain,
        UINT64_MAX,
        renderer->queue_system->graphics_render_queue.image_available_semaphore[renderer->current_frame_index],
        0,
        &image_index))
    {
        //if it fails it could mean that the swapchain is recreating itself
        return;
    }

    allocator_clear(&renderer->frame_allocator);

    if (input_key_released_unique(KEY_I))
    {
        renderer->wireframe_mode = !renderer->wireframe_mode;
    }

    //
    if (renderer->draw_debug_axis && app_is_debug_build())
    {
        const vec3s origin = GLMS_VEC3_ZERO;
        const float axis_length = 10.0f;

        const vec3s x_axis = {axis_length, 0.0f, 0.0f};
        const vec3s y_axis = {0.0f, axis_length, 0.0f};
        const vec3s z_axis = {0.0f, 0.0f, axis_length};

        debug_draw_line(origin, x_axis, (vec4s){1.0f, 0.0f, 0.0f, 1.0f});
        debug_draw_line(origin, y_axis, (vec4s){0.0f, 1.0f, 0.0f, 1.0f});
        debug_draw_line(origin, z_axis, (vec4s){0.0f, 0.0f, 1.0f, 1.0f});
    }


    // Begin recording commands.
    Vulkan_Command_Buffer* graphics_command_buffer = &renderer->queue_system->graphics_render_queue.
                                                                graphics_command_buffer[renderer->current_frame_index];

    vulkan_command_buffer_reset(graphics_command_buffer);
    vulkan_command_buffer_begin(graphics_command_buffer);

    vulkan_queue_frame_begin(renderer, renderer->current_frame_index);


    //steps:
    // 1. Process any semaphore values that have finished, adding them to our draw list
    // 2. make any buffer updates like material and transforms, skinned mesh etc,
    // 3. use remaining staging buffer space to upload new resources
    // 4. cull draw data
    // 5. build draw lists
    // 6. render

    //TODO: new implementation

    // vulkan_mesh_update_async_resources();
    // vulkan_texture_system_update_async_resources();

    // buffer_update (clears the per frame staging buffers)
    // lights  - per frame
    // transform - per frame
    // material - one buffer (dirty table)
    // texture table - one buffer (dirty table)
    // mesh and skinned (all of them) - (skinned calculation is once per frame, everything else is one buffer)
    // debug draw -  per frame

    // upload per frame data into buffers
    // upload our dirty flag tables into buffers

    // vulkan_mesh_upload_new_resources;
    // vulkan_texture_system_upload_new_resources;

    // mesh system and particle system create draw lists


    buffer_system_frame_start(renderer, renderer->current_frame_index);

    //async resources
    vulkan_mesh_system_update_async_resources(renderer, renderer->mesh_system);
    vulkan_texture_update_async_resources(renderer, render_packet, graphics_command_buffer);


    //frame data
    vulkan_upload_frame_data(renderer, render_packet, graphics_command_buffer);

    vulkan_light_system_update_upload_frame_dat(renderer, renderer->vulkan_light_system, graphics_command_buffer);


    //new data uploads
    vulkan_texture_system_upload_new_textures(renderer, render_packet);
    vulkan_mesh_system_upload_new_resources(renderer, renderer->mesh_system, render_packet);

    vulkan_shader_system_update(renderer, renderer->shader_system, render_packet);


    camera_update(renderer->input_system, &renderer->main_camera, delta_time);

    //at this point we should have everything needed for the ubo
    renderer_update_global_ubo(renderer, renderer->current_frame_index);


    ui_renderer_upload_frame_data(renderer->ui_renderer, renderer, render_packet, graphics_command_buffer);
    chaos_ui_renderer_upload_frame_data(renderer->cui_renderer, renderer, &render_packet->chaos_ui_render_packet,
                                        graphics_command_buffer);

    sprite_upload_draw_data(renderer, renderer->sprite_renderer, &render_packet->sprite_data_packet,
                            graphics_command_buffer);


    // We are ready to start preparing our draw data
    // vulkan_mesh_system_construct_draw_lists(renderer, render_packet, graphics_command_buffer,
                                            // &renderer->mesh_render_list);

    renderer_walk_scene_mesh(renderer, render_packet, &renderer->mesh_render_list, graphics_command_buffer);
    renderer_walk_scene_skinned_mesh(renderer, render_packet, &renderer->skinned_render_list, graphics_command_buffer);

    particle_renderer_upload_data_draw(renderer, renderer->particle_render,
                                       render_packet, graphics_command_buffer);

    debug_system_upload_frame_data(renderer);


    // sprite_upload_draw_data(renderer, renderer->sprite_renderer, &render_packets->sprite_data_packet,graphics_command_buffer);

    //TODO: remove at some point
    //NOTE: buffer copies not allowed in a render pass
    //do all our write transfer/cpu->gpu uploads first, then we put a barrier for them
    transfer_barrier_catch_all(renderer, graphics_command_buffer);


    // Dynamic state
    VkViewport default_viewport = {
        .x = 0.0f,
        .y = 0.0f,
        .width = (f32)renderer->framebuffer_width,
        .height = (f32)renderer->framebuffer_height,
        .minDepth = 0.0f,
        .maxDepth = 1.0f,
    };

    // Scissor
    VkRect2D default_scissor = {
        .offset = {.x = 0, .y = 0},
        .extent = {.width = renderer->framebuffer_width, .height = renderer->framebuffer_height},
    };

    //Depth Prepass//
    vulkan_command_buffer_debug_label_begin(renderer, graphics_command_buffer, "Depth Prepass");

    //transition depth attachment for writing
    image_insert_memory_barrier(graphics_command_buffer->handle,
                                renderer->swapchain.depth_attachment.texture_image,
                                VK_ACCESS_NONE,
                                VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
                                VK_IMAGE_LAYOUT_UNDEFINED,
                                VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
                                VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
                                VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
                                (VkImageSubresourceRange){
                                    VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT, 0, 1, 0, 1
                                }
    );

    // Set up the rendering attachment info

    VkRenderingAttachmentInfo predepth_attachment = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .imageView = renderer->swapchain.depth_attachment.texture_image_view,
        .imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, // clear the depth data
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE, // dont care after rendering
        .clearValue.depthStencil = {1.0f, 0.0f},
    };

    VkRenderingInfo predepth_rendering_info = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
        .renderArea = {
            .offset = {0, 0},
            .extent = {renderer->framebuffer_width, renderer->framebuffer_height}
        },
        .layerCount = 1,
        .colorAttachmentCount = 0,
        .pColorAttachments = NULL,
        .pDepthAttachment = &predepth_attachment,
    };

    vkCmdBeginRendering(graphics_command_buffer->handle, &predepth_rendering_info);
    vkCmdSetViewport(graphics_command_buffer->handle, 0, 1, &default_viewport);
    vkCmdSetScissor(graphics_command_buffer->handle, 0, 1, &default_scissor);


    /*
    ImGui_DragFloat("depthBiasConstantFactor", &renderer->directional_depth_bias.depth_bias_constant_factor);
    ImGui_DragFloat("depthBiasClamp", &renderer->directional_depth_bias.depth_bias_clamp);
    ImGui_DragFloat("depthBiasSlopeFactor", &renderer->directional_depth_bias.depth_bias_slope_factor);
    vkCmdSetDepthBias(graphics_command_buffer->handle,
                      renderer->directional_depth_bias.depth_bias_constant_factor,
                      renderer->directional_depth_bias.depth_bias_clamp,
                      renderer->directional_depth_bias.depth_bias_slope_factor);*/


    //draw geometry into depth buffer
    mesh_renderer_batch_draw_custom_pipeline(renderer, renderer->mesh_system,
                                             graphics_command_buffer,
                                             &renderer->predepth_mesh_pipeline,
                                             &renderer->mesh_render_list, "Predepth Mesh");

    mesh_renderer_skinned_batch_draw_custom_pipeline(renderer, renderer->mesh_system,
                                                     graphics_command_buffer,
                                                     &renderer->predepth_skinned_mesh_pipeline,
                                                     &renderer->skinned_render_list, "Predepth Skinned");


    vkCmdEndRendering(graphics_command_buffer->handle);
    vulkan_command_buffer_debug_label_end(renderer, graphics_command_buffer);


    //Depth Prepass END //

    //Shadow Pass Begin//
    vulkan_command_buffer_debug_label_begin(renderer, graphics_command_buffer, "Shadow Pass");

    //Directional light Shadow Map //
    image_insert_memory_barrier(graphics_command_buffer->handle,
                                renderer->directional_shadow_texture.texture_image,
                                0,
                                VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
                                VK_IMAGE_LAYOUT_UNDEFINED,
                                VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
                                //VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT maybe, this means all pipelines
                                VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT, // we are not waiting on anything for this write
                                VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                                VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
                                (VkImageSubresourceRange){
                                    //no stencil in this pass
                                    VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1
                                }
    );


    // Set up the rendering attachment info
    VkRenderingAttachmentInfo directional_shadow_depth_attachment = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .imageView = renderer->directional_shadow_texture.texture_image_view,
        .imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, // clear the image
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE, //keep for reading
        // .clearValue.color = {0.0f, 0.0f, 0.0f, 0.0f},
        .clearValue.depthStencil = {1.0f, 0}
    };


    VkRenderingInfo directional_shadow_pass_rendering_info = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
        .renderArea = {
            .offset = {0, 0},
            .extent = {renderer->directional_shadow_texture.width, renderer->directional_shadow_texture.height},
        },
        .layerCount = 1,
        .colorAttachmentCount = 0,
        .pColorAttachments = NULL,
        .pDepthAttachment = &directional_shadow_depth_attachment,
    };

    vkCmdBeginRendering(graphics_command_buffer->handle, &directional_shadow_pass_rendering_info);
    // Dynamic state
    VkViewport directional_shadow_map_viewport = {
        0.0f, 0.0f, (f32)renderer->directional_shadow_texture.width, (f32)renderer->directional_shadow_texture.height,
        0.0f, 1.0f
    };
    // Scissor
    VkRect2D directional_shadow_map_scissor = {
        .offset = {.x = 0, .y = 0},
        .extent = {
            .width = renderer->directional_shadow_texture.width, .height = renderer->directional_shadow_texture.height
        },
    };
    vkCmdSetViewport(graphics_command_buffer->handle, 0, 1, &directional_shadow_map_viewport);
    vkCmdSetScissor(graphics_command_buffer->handle, 0, 1, &directional_shadow_map_scissor);


    //draw mesh, draw skinned mesh
    mesh_renderer_batch_draw_custom_pipeline(renderer, renderer->mesh_system,
                                             graphics_command_buffer,
                                             &renderer->directional_shadow_mesh_pipeline,
                                             &renderer->mesh_render_list, "Shadow Directional Mesh");
    // mesh_renderer_skinned_batch_draw_custom_pipeline(renderer, renderer->mesh_system,
                                                     // graphics_command_buffer,
                                                     // &renderer->directional, // TODO: proper pipeline
                                                     // &renderer->skinned_render_list, "Shadow Directional Mesh");



    vkCmdEndRendering(graphics_command_buffer->handle);

    //Spot light Shadow Map //
    image_insert_memory_barrier(graphics_command_buffer->handle,
                                renderer->spot_light_shadow_texture.texture_image,
                                0,
                                VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
                                VK_IMAGE_LAYOUT_UNDEFINED,
                                VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
                                //VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT maybe, this means all pipelines
                                VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT, // we are not waiting on anything for this write
                                VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                                VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
                                (VkImageSubresourceRange){
                                    //no stencil in this pass
                                    VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1
                                }
    );

    VkRenderingAttachmentInfo spot_light_shadow_depth_attachment = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .imageView = renderer->spot_light_shadow_texture.texture_image_view,
        .imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, // clear the image
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE, //keep for reading
        // .clearValue.color = {0.0f, 0.0f, 0.0f, 0.0f},
        .clearValue.depthStencil = {1.0f, 0}
    };

    VkRenderingInfo spot_light_shadow_pass_rendering_info = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
        .renderArea = {
            .offset = {0, 0},
            .extent = {renderer->spot_light_shadow_texture.width, renderer->spot_light_shadow_texture.height},
        },
        .layerCount = 1,
        .colorAttachmentCount = 0,
        .pColorAttachments = NULL,
        .pDepthAttachment = &spot_light_shadow_depth_attachment,
    };

    vkCmdBeginRendering(graphics_command_buffer->handle, &spot_light_shadow_pass_rendering_info);

    // Dynamic state
    VkViewport spot_light_shadow_map_viewport = {
        0.0f, 0.0f, (f32)renderer->spot_light_shadow_texture.width, (f32)renderer->spot_light_shadow_texture.height,
        0.0f, 1.0f
    };
    // Scissor
    VkRect2D spot_light_shadow_map_scissor = {
        .offset = {.x = 0, .y = 0},
        .extent = {
            .width = renderer->spot_light_shadow_texture.width, .height = renderer->spot_light_shadow_texture.height
        },
    };
    vkCmdSetViewport(graphics_command_buffer->handle, 0, 1, &spot_light_shadow_map_viewport);
    vkCmdSetScissor(graphics_command_buffer->handle, 0, 1, &spot_light_shadow_map_scissor);


    mesh_renderer_batch_draw_custom_pipeline(renderer, renderer->mesh_system,
                                             graphics_command_buffer,
                                             &renderer->spot_light_shadow_pipeline,
                                             &renderer->mesh_render_list, "Shadow Spot Light Mesh");


    vkCmdEndRendering(graphics_command_buffer->handle);


    //Point Light Shadow Map //
    image_insert_memory_barrier(graphics_command_buffer->handle,
                                renderer->point_light_shadow_texture.texture_image,
                                0,
                                VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
                                VK_IMAGE_LAYOUT_UNDEFINED,
                                VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
                                //VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT maybe, this means all pipelines
                                VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT, // we are not waiting on anything for this write
                                VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                                VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
                                (VkImageSubresourceRange){
                                    //no stencil in this pass
                                    VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 6 // has to be 6
                                }
    );

    for (u32 face_index = 0; face_index < 6; face_index++)
    {
        VkRenderingAttachmentInfo point_light_shadow_depth_attachment = {
            .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
            .imageView = renderer->point_light_shadow_texture.texture_face_image_view[face_index],
            .imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, // clear the image
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE, //keep for reading
            // .clearValue.color = {0.0f, 0.0f, 0.0f, 0.0f},
            .clearValue.depthStencil = {1.0f, 0},
            .pNext = 0,
            // .clearValue =
            // .resolveImageLayout =
            // .resolveImageView =
            // .resolveMode = ::
        };

        VkRenderingInfo point_light_shadow_pass_rendering_info = {
            .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
            .renderArea = {
                .offset = {0, 0},
                .extent = {renderer->point_light_shadow_texture.width, renderer->point_light_shadow_texture.height},
            },
            .layerCount = 1,
            .colorAttachmentCount = 0,
            .pColorAttachments = NULL,
            .pDepthAttachment = &point_light_shadow_depth_attachment,
        };

        vkCmdBeginRendering(graphics_command_buffer->handle, &point_light_shadow_pass_rendering_info);

        // Dynamic state
        VkViewport point_light_shadow_map_viewport = {
            0.0f, 0.0f, (f32)renderer->point_light_shadow_texture.width,
            (f32)renderer->point_light_shadow_texture.height,
            0.0f, 1.0f
        };
        // Scissor
        VkRect2D point_light_shadow_map_scissor = {
            .offset = {.x = 0, .y = 0},
            .extent = {
                .width = renderer->point_light_shadow_texture.width,
                .height = renderer->point_light_shadow_texture.height
            },
        };
        vkCmdSetViewport(graphics_command_buffer->handle, 0, 1, &point_light_shadow_map_viewport);
        vkCmdSetScissor(graphics_command_buffer->handle, 0, 1, &point_light_shadow_map_scissor);


        PC_Point_Light pc_data = {
            .draw_data_buffer = vulkan_buffer_get_frame_device_address(
                renderer, renderer->mesh_render_list.mesh_instance_draw_data),
            .point_light_face_index = face_index,
            .bindless_texture_index = renderer->point_light_shadow_texture.cubemap_bindless_index,
        };


        mesh_renderer_batch_draw_custom_pipeline_and_push_constant(renderer, renderer->mesh_system,
                                                                   graphics_command_buffer,
                                                                   &renderer->point_light_shadow_pipeline,
                                                                   &renderer->mesh_render_list, &pc_data,
                                                                   sizeof(PC_Point_Light), "Shadow Point Light Mesh");
        vkCmdEndRendering(graphics_command_buffer->handle);
    }


    vulkan_command_buffer_debug_label_end(renderer, graphics_command_buffer);


    //change shadow pass textures from attachment, to read only
    image_insert_memory_barrier(
        graphics_command_buffer->handle, renderer->directional_shadow_texture.texture_image,
        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
        VK_ACCESS_SHADER_READ_BIT,

        VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
        VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,

        VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
        VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, //want to sample in all sorts of shaders

        (VkImageSubresourceRange){
            //no stencil in this pass
            VK_IMAGE_ASPECT_DEPTH_BIT /*| VK_IMAGE_ASPECT_STENCIL_BIT*/, 0, 1, 0, 1

        }
    );

    image_insert_memory_barrier(
        graphics_command_buffer->handle, renderer->spot_light_shadow_texture.texture_image,
        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
        VK_ACCESS_SHADER_READ_BIT,

        VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
        VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,

        VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
        VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, //want to sample in all sorts of shaders

        (VkImageSubresourceRange){
            //no stencil in this pass
            VK_IMAGE_ASPECT_DEPTH_BIT /*| VK_IMAGE_ASPECT_STENCIL_BIT*/, 0, 1, 0, 1

        }
    );


    image_insert_memory_barrier(
        graphics_command_buffer->handle, renderer->point_light_shadow_texture.texture_image,
        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
        VK_ACCESS_SHADER_READ_BIT,

        VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
        VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,

        VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
        VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, //want to sample in all sorts of shaders

        (VkImageSubresourceRange){
            //no stencil in this pass
            VK_IMAGE_ASPECT_DEPTH_BIT /*| VK_IMAGE_ASPECT_STENCIL_BIT*/, 0, 1, 0, 6

        }
    );


    //Shadow Pass END //


    //Lighting PASS//


    //transition depth to be read by the color pass
    image_insert_memory_barrier(
        graphics_command_buffer->handle, renderer->swapchain.depth_attachment.texture_image,
        VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
        VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT,

        VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
        VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL,

        VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
        VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT,
        //want to sample in all sorts of shaders

        (VkImageSubresourceRange){
            VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT, 0, 1, 0, 1
        }
    );

    // With dynamic rendering we need to explicitly add layout transitions by using barriers, this set of barriers prepares the color and depth images for output
    image_insert_memory_barrier(graphics_command_buffer->handle,
                                renderer->swapchain.images[image_index], 0,
                                VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
                                VK_IMAGE_LAYOUT_UNDEFINED,
                                VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL,
                                VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                                VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                                (VkImageSubresourceRange){VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1}
    );


    // Set up the rendering attachment info
    VkRenderingAttachmentInfo color_attachment = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .imageView = renderer->swapchain.image_views[image_index],
        .imageLayout = VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, // clear the image
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE, //keep for presenting
        .clearValue.color = {0.0f, 0.0f, 0.2f, 0.0f},
    };

    VkRenderingAttachmentInfo depth_attachment = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .imageView = renderer->swapchain.depth_attachment.texture_image_view,
        .imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL,
        .loadOp = VK_ATTACHMENT_LOAD_OP_LOAD, // load the depth from the predepth apss
        .storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE, //TODO: keep if we have later passes
        .clearValue.depthStencil = {1.0f, 0.0f},
    };

    VkRenderingInfo rendering_info = {
        .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
        .renderArea = {
            .offset = {0, 0},
            .extent = {renderer->framebuffer_width, renderer->framebuffer_height}
        },
        .layerCount = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments = &color_attachment,
        .pDepthAttachment = &depth_attachment,
    };
    vulkan_command_buffer_debug_label_begin(renderer, graphics_command_buffer, "Color Pass");
    vkCmdBeginRendering(graphics_command_buffer->handle, &rendering_info);


    vkCmdSetViewport(graphics_command_buffer->handle, 0, 1, &default_viewport);
    vkCmdSetScissor(graphics_command_buffer->handle, 0, 1, &default_scissor);


    //Do Bindings and Draw

    //TODO: WE CAN BIND THE DESCRIPTOR SETS BEFORE EVERYTHING AS LONG AS THE SET VALUES UP TO N ARE THE SAME
    // SET 0 GLOBAL UNIFORMS/STORAGE BUFFER: CAMERA LIGHTS ETC, VERTEX INDEX SKINNED BUFFERS
    // SET 1 GLOBAL TEXTURES: Textures
    // SET 2 NOTHING RN:

    mesh_renderer_batch_draw(renderer, renderer->mesh_system,
                             graphics_command_buffer, &renderer->mesh_render_list);

    mesh_renderer_skinned_batch_draw(renderer, renderer->mesh_system,
                                     graphics_command_buffer, &renderer->skinned_render_list);


    particle_renderer_batch_draw(renderer, renderer->particle_render, graphics_command_buffer);

    debug_system_draw(renderer, renderer->current_frame_index);


    sprite_renderer_draw(renderer, renderer->sprite_renderer, graphics_command_buffer);


    ui_renderer_madness_draw(renderer->ui_renderer, renderer, graphics_command_buffer, renderer->current_frame_index);
    ui_renderer_insanity_draw(renderer->ui_renderer, renderer, graphics_command_buffer, renderer->current_frame_index);
    chaos_ui_renderer_draw(renderer->cui_renderer, renderer, graphics_command_buffer, renderer->current_frame_index);

    madness_imgui_render(graphics_command_buffer);


    // Finish the current dynamic rendering section
    vkCmdEndRendering(graphics_command_buffer->handle);
    vulkan_command_buffer_debug_label_end(renderer, graphics_command_buffer);

    //COLOR PASS END//

    // This barrier prepares the color image for presentation, we don't need to care for the depth image
    image_insert_memory_barrier(graphics_command_buffer->handle,
                                renderer->swapchain.images[image_index],
                                VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
                                0,
                                VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL,
                                VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
                                VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                                VK_PIPELINE_STAGE_2_NONE,
                                (VkImageSubresourceRange){VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1});


    // Lighting Pass End //

    //Rendering End and Move onto Sumbit

    //TODO: probably gonna need at some point
    // vulkan_renderpass_UI_begin(&renderer_internal, command_buffer_current_frame, image_index);
    // ui_system_draw(&renderer_internal, UI_System_internal, command_buffer_current_frame);
    // vulkan_renderpass_UI_end(&renderer_internal, command_buffer_current_frame, image_index);


    //End DRAW COMMAND
    vulkan_command_buffer_end(graphics_command_buffer);


    vulkan_queue_frame_end(renderer, renderer->current_frame_index, image_index, renderer->frame_signal_value);

    // Give the image back to the swapchain.
    vulkan_swapchain_present_image(
        renderer,
        &renderer->swapchain,
        renderer->present_queue,
        renderer->swapchain.render_complete_semaphore[image_index],
        image_index);


    // Increment (and loop) the frame index.
    // renderer->current_frame = (renderer->current_frame + 1) % renderer->max_frames_in_flight;

    PROFILE_ZONE_END(renderer_update)
}


void renderer_shutdown(Renderer* renderer)
{
    // vulkan_context vk_context = renderer_internal.vulkan_context;


    vkDeviceWaitIdle(renderer->logical_device);


    debug_draw_system_deinit();


    // Destroy in the opposite order of creation.

    //queues and command buffers (you only need to free the command pools)
    vulkan_queue_system_deinit(renderer, renderer->queue_system);

    //memory resources (mesh and textures)

    vulkan_texture_system_deinit(renderer);
    vulkan_mesh_system_deinit(renderer);

    buffer_system_deinit(renderer);


    //Descriptors


    //Pipeline
    vulkan_pipeline_cache_deinit(renderer);


    // Swapchain
    vulkan_swapchain_destroy(renderer, &renderer->swapchain);

    DEBUG("Destroying Vulkan device...");
    vulkan_device_destroy2(renderer);

    DEBUG("Destroying Vulkan surface...");
    if (renderer->surface)
    {
        vkDestroySurfaceKHR(renderer->instance, renderer->surface, renderer->vk_allocator_callback);
        renderer->surface = 0;
    }

    DEBUG("Destroying Vulkan debugger...");
    if (renderer->debug_messenger)
    {
        PFN_vkDestroyDebugUtilsMessengerEXT func =
            (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(
                renderer->instance, "vkDestroyDebugUtilsMessengerEXT");
        func(renderer->instance, renderer->debug_messenger, renderer->vk_allocator_callback);
    }

    DEBUG("Destroying Vulkan instance...");
    vkDestroyInstance(renderer->instance, renderer->vk_allocator_callback);


    INFO("RENDERER SHUTDOWN");
}


void renderer_on_resize(Renderer* renderer, u32 width, u32 height)
{
    // vulkan_context vk_context = renderer_internal.vulkan_context;
    if (!renderer) return;


    if (!renderer->is_init)
    {
        INFO("cant resize window yet, not initialized");
        return;
    };

    //NOTE: doesn't actually resize anything here, just flags the renderer for a resize
    INFO("VULKAN RENDERER RESIZE HAS BEEN CALLED: new width: %d, height: %d", width, height);
    renderer->framebuffer_width_new = width;
    renderer->framebuffer_height_new = height;
    renderer->recreate_swapchain = true;

    // recreate_swapchain(renderer);
}
