#include "scene.h"

#include "debug_draw.h"

Scene* scene_init(Memory_System* memory_system)
{
    Scene* scene = memory_system_alloc(memory_system, sizeof(Scene), MEMORY_SUBSYSTEM_RESOURCE);

    scene->transforms = memory_system_alloc(memory_system, sizeof(Transform) * MAX_TRANSFORM_COUNT,
                                            MEMORY_SUBSYSTEM_RESOURCE);
    scene->world_transforms = memory_system_alloc(memory_system, sizeof(mat4s) * MAX_TRANSFORM_COUNT,
                                                  MEMORY_SUBSYSTEM_RESOURCE);



    scene->scene_mesh = memory_system_alloc(memory_system, sizeof(Scene_Mesh_Instance) * MAX_MESH_COUNT,
                                    MEMORY_SUBSYSTEM_RESOURCE);
    scene->scene_mesh_count = 0;


    scene->scene_skinned_mesh = memory_system_alloc(memory_system, sizeof(Scene_Skinned_Mesh_Instance) * MAX_SKINNED_MESH_COUNT,
                                    MEMORY_SUBSYSTEM_RESOURCE);
    scene->scene_skinned_mesh_count =0 ;


    scene->entity_id = 1;


    scene->transform_count = 0;
    for (int i = 0; i < MAX_TRANSFORM_COUNT; ++i)
    {
        transform_set_default(&scene->transforms[i]);
    }

    for (u32 i = 0; i < SCENE_UNIT_SPAWN_COUNT; i++)
    {
        Scene_Unit_Spawn_Info* spawn_info = &scene->unit_spawn_information[i];

        Madness_Capsule2* capsule2 = &spawn_info->capsule2;
        capsule2_default_init(capsule2);

    }



    //set the main camera to the free look camera

    MASSERT(scene);

    return scene;
}

bool scene_shutdown(Scene* scene, Memory_System* memory_system)
{
    MASSERT(scene);
    memory_system_memory_free(memory_system, scene->transforms, MEMORY_SUBSYSTEM_RESOURCE);
    memory_system_memory_free(memory_system, scene, MEMORY_SUBSYSTEM_RESOURCE);

    scene = NULL;
    return true;
}


void scene_update(Scene* scene, float dt)
{



    //generate the world space matrix, and that also takes care of all the local transforms
    //NOTE: might not be the most efficient updating transforms this way,
    // I should profile sorting by parents and then by children, and see if that is more efficient
    // also I technically should know the max children any given object should have (thats not a skeletal mesh and its bones)
    for (int i = 0; i < scene->transform_count; ++i)
    {
        scene->world_transforms[i] = transform_get_world(&scene->transforms[i]);
    }

    //TODO: move into a debug simulation function
    //debug draw
    for (u32 i = 0; i < SCENE_UNIT_SPAWN_COUNT; i++)
    {
        Scene_Unit_Spawn_Info* spawn_info = &scene->unit_spawn_information[i];
        debug_draw_capsule2(spawn_info->capsule2.transform.position, spawn_info->capsule2.transform.rotation, spawn_info->capsule2.radius,
                            spawn_info->capsule2.half_height, COLOR4_ORANGE);
    }


}

bool scene_get_new_transform(Scene* scene, Transform_Handle* transform_handle)
{
    MASSERT(scene);
    *transform_handle = (Transform_Handle){
        .handle = scene->transform_count,
        .gen = 0,
    };


    scene->transforms[scene->transform_count];
    scene->transform_count++;

    return true;
}

Transform* scene_get_transform(Scene* scene, Transform_Handle handle)
{
    //TODO: check generation
    return &scene->transforms[handle.handle];
}

void scene_set_main_camera(Scene* scene, const Camera_Handle camera_handle)
{
    scene->main_camera = camera_handle;
}


void scene_save(Scene* scene)
{
    FILE* fptr = fopen(string_to_c_string(scene->scene_name), "wb");


}

void scene_load(Scene* scene, String* scene_to_open)
{
    FILE* fptr = fopen(string_to_c_string(scene_to_open), "rb");

    if (!fptr)
    {
        WARN("SCENE LOAD: INVALID SCENE NAME");
        return;
    }


    scene->scene_name = string_duplicate(scene_to_open);

}



