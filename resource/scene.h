#ifndef SCENE_H
#define SCENE_H

#include "resource_types.h"


//should I keep two representations loaded? one that turns into the engine/editable asset and one thats for runtime?

//TODO: a first pass should no worry about the individual overrides but to get a working verision up that supports instancing properly

//TODO: this should be editable, overwriting the material and position mainly


struct Scene_File
{
    //basically gather everything that is active and dump its meta data into the scene file and then load it back up
    //how we structure our scene
    // lights
    // meshes (dynamic and static)
    // particles
    u32 directional_light_count;
    u32 spot_light_count;
    u32 point_light_count;

    Directional_Light* directional_light;
    Spot_Light* spot_light;
    Point_Light* point_light;

    MADNESS_UUID* meshes;
    MADNESS_UUID* skinned_meshes;


    //an array of every mesh, that gets walked by the renderer
    //we can remove by doing a remove swap, order is not important, since it gets sorted later
    Scene_Mesh_Instance* scene_mesh;
    u32 count;
};


Scene* scene_init(Memory_System* memory_system);

bool scene_shutdown(Scene* scene, Memory_System* memory_system);


bool scene_get_new_transform(Scene* scene, Transform_Handle* transform_handle);
Transform* scene_get_transform(Scene* scene, Transform_Handle handle);

void scene_update(Scene* scene, Asset_System* resource_system);

void scene_save(Scene* scene);
void scene_load(Scene* scene, String* scene_to_open);


void scene_add_mesh(Asset_System* asset_system, Scene* scene, Madness_Mesh* madness_mesh, u32 mesh_index, Mesh_Handle* mesh_handle)
{
    //TODO: free list
    Scene_Mesh_Instance* scene_mesh_to_fill = &scene->scene_mesh[scene->scene_mesh_count];
    mesh_handle->handle = scene->scene_mesh_count;
    mesh_handle->generation = 0;
    scene->scene_mesh_count++;

    //source mesh data
    scene_mesh_to_fill->source_mesh_uuid = madness_mesh->mesh_uuid;
    scene_mesh_to_fill->mesh_index = mesh_index;
    scene_mesh_to_fill->submesh_count = madness_mesh->submesh_count;

    //instance data
    scene_get_new_transform(scene, &scene_mesh_to_fill->transform_handle);
    //TODO: idk about a copy that seems a little weird
    scene_mesh_to_fill->source_material_handles = madness_mesh->material_handles;


    //TODO: figure out proper allocation
    scene_mesh_to_fill->pipeline_hash = allocator_alloc(asset_system->allocator,
                                                        sizeof(Shader_Pipeline_Hash) * scene_mesh_to_fill->
                                                        submesh_count);
    for (size_t submesh_idx = 0; submesh_idx < madness_mesh->submesh_count; submesh_idx++)
    {
        scene_mesh_to_fill->pipeline_hash[submesh_idx] = material_system_get_shader_asset(
            asset_system, scene_mesh_to_fill->source_material_handles[submesh_idx])->shader_pipeline_hash;
    }

    //TODO: overrides
    // MADNESS_UUID mesh_override_uuid; // points to the data file, should mainly store overrides
    // Material_Asset* material_override;
    // Material_Handle* material_override_handles;
}

void scene_remove_mesh(Asset_System* asset_system, Scene* scene, Mesh_Handle mesh_handle)
{
    //ordering matters so leave a hole, or use a specific allocator for it and then free the whole thing instead
}



Scene_Mesh_Instance* scene_get_mesh(Asset_System* asset_system, Mesh_Handle mesh_handle)
{
    //TODO: check generation
    return &asset_system->scene->scene_mesh[mesh_handle.handle];
}


void scene_add_skinned_mesh(Asset_System* asset_system, Scene* scene,
                              Madness_Skinned_Mesh* madness_skinned_mesh, u32 mesh_idx, Skinned_Mesh_Handle* skinned_mesh_handle)
{
    //TODO: free list
    Scene_Skinned_Mesh_Instance* scene_mesh_to_fill = &scene->scene_skinned_mesh[scene->scene_skinned_mesh_count];
    skinned_mesh_handle->handle = scene->scene_skinned_mesh_count;
    skinned_mesh_handle->generation;
    scene->scene_skinned_mesh_count++;


    //source mesh data
    scene_mesh_to_fill->source_mesh_uuid = madness_skinned_mesh->skinned_mesh_uuid;
    scene_mesh_to_fill->skinned_mesh_index = mesh_idx;
    scene_mesh_to_fill->submesh_count = madness_skinned_mesh->submesh_count;

    //instance data
    scene_get_new_transform(scene, &scene_mesh_to_fill->transform_handle);
    scene_mesh_to_fill->source_material_handles = madness_skinned_mesh->material_handles;

    animation_acquire_instance(asset_system, mesh_idx, &scene_mesh_to_fill->animation_handle,
                     &scene_mesh_to_fill->skinned_matrix_count_offset);



    //TODO: figure out proper allocation
    scene_mesh_to_fill->pipeline_hash = allocator_alloc(asset_system->allocator,
                                                   sizeof(Shader_Pipeline_Hash) * scene_mesh_to_fill->
                                                   submesh_count);
    for (size_t submesh_idx = 0; submesh_idx < madness_skinned_mesh->submesh_count; submesh_idx++)
    {
        scene_mesh_to_fill->pipeline_hash[submesh_idx] = material_system_get_shader_asset(
            asset_system, scene_mesh_to_fill->source_material_handles[submesh_idx])->shader_pipeline_hash;
    }

    //TODO: overrides
    // MADNESS_UUID mesh_override_uuid; // points to the data file, should mainly store overrides
    // Material_Asset* material_override;
    // Material_Handle* material_override_handles;
}


#endif //SCENE_H
