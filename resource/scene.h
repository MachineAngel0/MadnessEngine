#ifndef SCENE_H
#define SCENE_H

#include "resource_types.h"



//should I keep two representations loaded? one that turns into the engine/editable asset and one thats for runtime?
typedef struct Scene_Mesh_Instance
{
    MADNESS_UUID source_mesh_uuid;
    MADNESS_UUID mesh_uuid;
    Mesh_Handle mesh_handle;

    //instance specific data
    Transform_Handle* transform;
    Material_Asset* material;
    Material_Handle* handle;
} Scene_Mesh_Instance;

typedef struct Scene_Mesh
{
    MADNESS_UUID* mesh_uuid;
    Mesh_Handle* mesh_handle;

    //instance specific data
    Transform* transform;
    Material_Asset* material; // should the prefab override the material? or should the mesh instance do that?
    Material_Handle* handle; // should the prefab override the material? or should the mesh instance do that?
} Scene_Mesh;



void scene_add_mesh()
{
}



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


    bool unimplemented;
};


Scene* scene_init(Memory_System* memory_system);

bool scene_shutdown(Scene* scene, Memory_System* memory_system);


bool scene_get_new_transform(Scene* scene, Transform_Handle* transform_handle, MADNESS_UUID asset_uuid);
Transform* scene_get_transform(Scene* scene, Transform_Handle handle);

void scene_update(Scene* scene, Asset_System* resource_system);

void scene_save(Scene* scene);
void scene_load(Scene* scene, String* scene_to_open);




#endif //SCENE_H
