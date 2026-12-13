#ifndef VULKAN_RENDER_LIST_H
#define VULKAN_RENDER_LIST_H


#include "vulkan_buffer.h"
#include "vulkan_struct_draw_types.h"
#include "vulkan_struct_types.h"


void vulkan_render_list_init(Renderer* renderer, Vulkan_Mesh_Render_List* render_list,
                             Vulkan_Skinned_Mesh_Render_List* skinned_render_list)
{
    //the draw count is temporary
    render_list->indirect_buffer = vulkan_buffer_create_frame(renderer, renderer->buffer_system, BUFFER_TYPE_INDIRECT,
                                                              sizeof(VkDrawIndexedIndirectCommand) * MAX_MESH_COUNT);

    render_list->mesh_instance_draw_data = vulkan_buffer_create_frame(renderer, renderer->buffer_system,
                                                                      BUFFER_TYPE_STORAGE_GPU,
                                                                      sizeof(Mesh_GPU_Renderable) *
                                                                      MAX_MESH_COUNT);


    skinned_render_list->indirect_buffer = vulkan_buffer_create_frame(
        renderer, renderer->buffer_system, BUFFER_TYPE_INDIRECT,
        sizeof(VkDrawIndexedIndirectCommand) * MAX_SKINNED_MESH_COUNT);

    skinned_render_list->skinned_instance_draw_data = vulkan_buffer_create_frame(renderer, renderer->buffer_system,
        BUFFER_TYPE_STORAGE_GPU,
        sizeof(Mesh_GPU_Renderable) *
        MAX_SKINNED_MESH_COUNT);
}


//walk the scene graph
void renderer_walk_scene_mesh(Renderer* renderer, Render_Packet* render_packet, Vulkan_Mesh_Render_List* render_list,
                              Vulkan_Command_Buffer* command_buffer)
{
    PROFILE_ZONE(renderer_walk_scene_mesh)
    Scene* scene = render_packet->scene_packet.scene;

    u32 render_submesh_count = 0;
    for (u32 i = 0; i < scene->scene_mesh_count; i++)
    {
        const Scene_Mesh_Instance* scene_mesh_instance = &scene->scene_mesh[i];
        render_submesh_count += scene_mesh_instance->submesh_count;
    }

    render_list->mesh_renderable = allocator_alloc(&renderer->frame_allocator,
                                                   sizeof(Vulkan_Mesh_Renderable) * render_submesh_count);
    u32 render_item_count_preinstance = 0;
    for (u32 i = 0; i < scene->scene_mesh_count; i++)
    {
        const Scene_Mesh_Instance* scene_mesh_instance = &scene->scene_mesh[i];

        const Mesh_Render_Record* render_record = &renderer->mesh_system->mesh_render_record[scene_mesh_instance->
            mesh_index];

        //check if it's been uploaded and is valid for use
        if (!render_record->is_uploaded)
        {
            continue;
        }

        //TODO: check if material upload is valid yet, when we get around to that,
        //NOTE: YOU CAN JUST ASSUME MATERIALS and TEXTURES ARE VALID


        for (u32 submesh_idx = 0; submesh_idx < scene_mesh_instance->submesh_count; submesh_idx++)
        {
            Vulkan_Mesh_Renderable* render_inst = &render_list->mesh_renderable[render_item_count_preinstance++];

            *render_inst = (Vulkan_Mesh_Renderable){
                //TODO: each sort key should vary based on pass, as they are being added into the list
                // .shader_sort_key = sort_key_create_oqaque(mesh_instance->pipeline_hash[i], mesh_instance->permutation[i]),
                .pipeline_hash = scene_mesh_instance->pipeline_hash[submesh_idx],
                .render_pass_masks = 0,
                .mesh_idx = scene_mesh_instance->mesh_index,
                .submesh_idx = submesh_idx,
                .visible = true,
                .index_count = render_record->index_count[submesh_idx],
                .index_offset = render_record->index_offset_count[submesh_idx],
                .vertex_offset = render_record->vertex_count_offset[submesh_idx],
                .mesh_render_item = (Mesh_GPU_Renderable){
                    .material_idx = scene_mesh_instance->source_material_handles[submesh_idx].handle,
                    .transform_idx = scene_mesh_instance->transform_handle.handle,
                    .normal_offset = render_record->normal_bytes_offset[submesh_idx],
                    .uv_offset = render_record->uv_bytes_offset[submesh_idx],
                    .tangent_offset = render_record->tangent_bytes_offset[submesh_idx],
                }
            };
        }
    }


    //TODO: sort the meshes by sort key
    qsort(render_list->mesh_renderable, render_item_count_preinstance, sizeof(Vulkan_Mesh_Renderable),
          vulkan_mesh_sort_key);

    float color[4] = {1.0f, 0.0f, 0.0f, 1.0f};
    vulkan_command_buffer_debug_label_begin_color(renderer, command_buffer, "Mesh Generation", color);
    VkDrawIndexedIndirectCommand indirect_draw = {0};

    //TODO: definetly a better way to do this, mainly that we need to keep the data in a seperate array
    for (u32 i = 0; i < render_item_count_preinstance; i++)
    {
        //uploading into the instance buffer
        Vulkan_Mesh_Renderable* mesh_item = &render_list->mesh_renderable[i];
        vulkan_buffer_frame_staging_upload(
            renderer, render_list->mesh_instance_draw_data,
            command_buffer,
            &mesh_item->mesh_render_item,
            sizeof(Mesh_GPU_Renderable));
    }


    render_list->render_command = allocator_alloc(&renderer->frame_allocator,
                                                  sizeof(Vulkan_Render_Command) * render_item_count_preinstance);
    render_list->render_command_count = 0;


    u32 render_item_idx = 0;
    u32 instance_val = 0;
    while (render_item_idx < render_item_count_preinstance)
    {
        //TODO: check if material upload is valid yet, when we get around to that
        Vulkan_Mesh_Renderable* mesh_item = &render_list->mesh_renderable[render_item_idx];

        //TODO:
        // we have to check our pipeline first, when we hit a different one that is a new indirect draw and render command
        // we have one render command per pipeline
        // rn we only have a indirect call for each pipeline and mesh, not per pipeline

        while (instance_val < render_item_count_preinstance &&
            mesh_item->pipeline_hash == render_list->mesh_renderable[instance_val].pipeline_hash &&
            mesh_item->mesh_idx == render_list->mesh_renderable[instance_val].mesh_idx &&
            mesh_item->submesh_idx == render_list->mesh_renderable[instance_val].submesh_idx)
        {
            instance_val++;
        }

        indirect_draw = (VkDrawIndexedIndirectCommand){
            .indexCount = mesh_item->index_count,
            .firstIndex = mesh_item->index_offset,
            .vertexOffset = (s32)mesh_item->vertex_offset,
            .instanceCount = instance_val - render_item_idx,
            // .firstInstance = 0
            .firstInstance = render_item_idx
        };

        vulkan_buffer_frame_staging_upload(
            renderer, render_list->indirect_buffer,
            command_buffer,
            &indirect_draw,
            sizeof(VkDrawIndexedIndirectCommand));

        render_item_idx = instance_val;


        render_list->render_command[render_list->render_command_count].pipeline_hash = mesh_item->pipeline_hash;
        render_list->render_command[render_list->render_command_count].offset = render_list->render_command_count;
        render_list->render_command[render_list->render_command_count].range = 1;
        // TODO: TEMP should be the range for the entire pipeline, not per mesh and pipeline combination
        render_list->render_command_count++;
    }


    VkBufferMemoryBarrier2 mesh_draw_data_barrier = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2,
        .srcStageMask = VK_PIPELINE_STAGE_2_COPY_BIT,
        .srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,

        .dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
        .dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,

        .buffer = vulkan_buffer_get_frame(renderer, render_list->mesh_instance_draw_data)->handle,
        .offset = 0,
        .size = VK_WHOLE_SIZE,
    };


    VkBufferMemoryBarrier2 indirect_buffer_barrier = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2,
        .srcStageMask = VK_PIPELINE_STAGE_2_COPY_BIT,
        .srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,

        .dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
        VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT,
        .dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT | VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,

        .buffer = vulkan_buffer_get_frame(renderer, render_list->indirect_buffer)->handle,
        .offset = 0,
        .size = VK_WHOLE_SIZE,
    };


    vulkan_command_add_buffer_barrier(command_buffer, mesh_draw_data_barrier);
    vulkan_command_add_buffer_barrier(command_buffer, indirect_buffer_barrier);

    vulkan_command_buffer_debug_label_end(renderer, command_buffer);
    PROFILE_ZONE_END(renderer_walk_scene_mesh)
}


void renderer_walk_scene_skinned_mesh(Renderer* renderer, Render_Packet* render_packet,
                                      Vulkan_Skinned_Mesh_Render_List* render_list,
                                      Vulkan_Command_Buffer* command_buffer)
{
    PROFILE_ZONE(renderer_walk_scene_skinned_mesh)

    Scene* scene = render_packet->scene_packet.scene;

    //TODO: use the growable dynamic array
    u32 render_submesh_count = 0;
    for (u32 i = 0; i < scene->scene_skinned_mesh_count; i++)
    {
        const Scene_Skinned_Mesh_Instance* scene_mesh_instance = &scene->scene_skinned_mesh[i];
        render_submesh_count += scene_mesh_instance->submesh_count;
    }
    render_list->skinned_mesh_renderable = allocator_alloc(&renderer->frame_allocator,
                                                           sizeof(Vulkan_Skinned_Renderable) * render_submesh_count);
    u32 render_item_count_preinstance = 0;
    for (u32 i = 0; i < scene->scene_skinned_mesh_count; i++)
    {
        const Scene_Skinned_Mesh_Instance* scene_mesh_instance = &scene->scene_skinned_mesh[i];

        const Skinned_Mesh_Render_Record* render_record = &renderer->mesh_system->skinned_render_record[
            scene_mesh_instance->skinned_mesh_index];

        //check if it's been uploaded and is valid for use
        if (!render_record->is_uploaded)
        {
            continue;
        }

        //TODO: check if material upload is valid yet, when we get around to that,
        //NOTE: YOU CAN JUST ASSUME MATERIALS and TEXTURES ARE VALID


        for (u32 submesh_idx = 0; submesh_idx < scene_mesh_instance->submesh_count; submesh_idx++)
        {
            Vulkan_Skinned_Renderable* render_inst = &render_list->skinned_mesh_renderable[render_item_count_preinstance
                ++];

            *render_inst = (Vulkan_Skinned_Renderable){
                //TODO: each sort key should vary based on pass, as they are being added into the list
                // .shader_sort_key = sort_key_create_oqaque(mesh_instance->pipeline_hash[i], mesh_instance->permutation[i]),
                .pipeline_hash = scene_mesh_instance->pipeline_hash[submesh_idx],
                .render_pass_masks = 0,
                .mesh_idx = scene_mesh_instance->skinned_mesh_index,
                .submesh_idx = submesh_idx,
                .visible = true,
                .index_count = render_record->index_count[submesh_idx],
                .index_offset = render_record->index_offset_count[submesh_idx],
                .vertex_offset = render_record->vertex_count_offset[submesh_idx],
                .skinned_render_item = (Skinned_GPU_Renderable){
                    .material_idx = scene_mesh_instance->source_material_handles[submesh_idx].handle,
                    .transform_idx = scene_mesh_instance->transform_handle.handle,
                    .normal_offset = render_record->normal_bytes_offset[submesh_idx],
                    .uv_offset = render_record->uv_bytes_offset[submesh_idx],
                    .tangent_offset = render_record->tangent_bytes_offset[submesh_idx],
                    .joint_idx = render_record->joint_idx[submesh_idx],
                    .weight_idx = render_record->weight_idx[submesh_idx],
                    .vertex_offset = render_record->vertex_count_offset[submesh_idx],
                    // .vertex_offset = render_record->vertex_bytes_offset[submesh_idx],
                    .skinned_matrix_idx = scene_mesh_instance->skinned_matrix_count_offset,

                }
            };
        }
    }

    PROFILE_ZONE(renderer_walk_scene_skinned_mesh_sort)
    qsort(render_list->skinned_mesh_renderable,
          render_item_count_preinstance,
          sizeof(Vulkan_Skinned_Renderable),
          vulkan_skinned_mesh_sort_key);
    PROFILE_ZONE_END(renderer_walk_scene_skinned_mesh_sort)

    float color[4] = {1.0f, 0.0f, 0.0f, 1.0f};
    vulkan_command_buffer_debug_label_begin_color(renderer, command_buffer, "Skinned Mesh Generation", color);
    VkDrawIndexedIndirectCommand indirect_draw = {0};


    //OPTIMIZE: this and the next loop are slow as fuck
    // for one, once we have the instance gpu data, we dont need to keep it around, just do a straight upload
    // submit a large batch for the staging upload instead of one per indirect draw upload
    PROFILE_ZONE(renderer_walk_scene_skinned_mesh_upload_gpu_instance_renderable)
    //TODO: definetly a better way to do this, mainly that we need to keep the data in a seperate array
    for (u32 i = 0; i < render_item_count_preinstance; i++)
    {
        //uploading into the instance buffer
        Vulkan_Skinned_Renderable* mesh_item = &render_list->skinned_mesh_renderable[i];
        vulkan_buffer_frame_staging_upload(
            renderer, render_list->skinned_instance_draw_data,
            command_buffer,
            &mesh_item->skinned_render_item,
            sizeof(Skinned_GPU_Renderable));
    }
    PROFILE_ZONE_END(renderer_walk_scene_skinned_mesh_upload_gpu_instance_renderable)


    render_list->render_command = allocator_alloc(&renderer->frame_allocator,
                                                  sizeof(Vulkan_Render_Command) * render_item_count_preinstance);
    render_list->render_command_count = 0;


    PROFILE_ZONE(renderer_walk_scene_skinned_mesh_upload_indirect_draw)
    u32 render_item_idx = 0;
    u32 instance_val = 0;
    while (render_item_idx < render_item_count_preinstance)
    {
        //TODO: check if material upload is valid yet, when we get around to that
        Vulkan_Skinned_Renderable* mesh_item = &render_list->skinned_mesh_renderable[render_item_idx];

        //TODO:
        // we have to check our pipeline first, when we hit a different one that is a new indirect draw and render command
        // we have one render command per pipeline
        // rn we only have a indirect call for each pipeline and mesh, not per pipeline

        while (instance_val < render_item_count_preinstance &&
            mesh_item->pipeline_hash == render_list->skinned_mesh_renderable[instance_val].pipeline_hash &&
            mesh_item->mesh_idx == render_list->skinned_mesh_renderable[instance_val].mesh_idx &&
            mesh_item->submesh_idx == render_list->skinned_mesh_renderable[instance_val].submesh_idx)
        {
            instance_val++;
        }

        indirect_draw = (VkDrawIndexedIndirectCommand){
            .indexCount = mesh_item->index_count,
            .firstIndex = mesh_item->index_offset,
            .vertexOffset = (s32)mesh_item->vertex_offset,
            .instanceCount = instance_val - render_item_idx,
            // .firstInstance = 0
            .firstInstance = render_item_idx
        };

        vulkan_buffer_frame_staging_upload(
            renderer, render_list->indirect_buffer,
            command_buffer,
            &indirect_draw,
            sizeof(VkDrawIndexedIndirectCommand));

        render_item_idx = instance_val;

        render_list->render_command[render_list->render_command_count].pipeline_hash = mesh_item->pipeline_hash;
        render_list->render_command[render_list->render_command_count].offset = render_list->render_command_count;
        render_list->render_command[render_list->render_command_count].range = 1;
        // TODO: TEMP should be the range for the entire pipeline, not per mesh and pipeline combination
        render_list->render_command_count++;
    }
    PROFILE_ZONE_END(renderer_walk_scene_skinned_mesh_upload_indirect_draw)


    VkBufferMemoryBarrier2 mesh_draw_data_barrier = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2,
        .srcStageMask = VK_PIPELINE_STAGE_2_COPY_BIT,
        .srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,

        .dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
        .dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,

        .buffer = vulkan_buffer_get_frame(renderer, render_list->skinned_instance_draw_data)->handle,
        .offset = 0,
        .size = VK_WHOLE_SIZE,
    };


    VkBufferMemoryBarrier2 indirect_buffer_barrier = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2,
        .srcStageMask = VK_PIPELINE_STAGE_2_COPY_BIT,
        .srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,

        .dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
        VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT,
        .dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT | VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,

        .buffer = vulkan_buffer_get_frame(renderer, render_list->indirect_buffer)->handle,
        .offset = 0,
        .size = VK_WHOLE_SIZE,
    };


    vulkan_command_add_buffer_barrier(command_buffer, mesh_draw_data_barrier);
    vulkan_command_add_buffer_barrier(command_buffer, indirect_buffer_barrier);

    vulkan_command_buffer_debug_label_end(renderer, command_buffer);
    PROFILE_ZONE_END(renderer_walk_scene_skinned_mesh)
}


#endif //VULKAN_RENDER_LIST_H
