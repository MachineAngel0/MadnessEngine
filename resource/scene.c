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


    scene->transform_count = 1;
    scene->max_transform_count = MAX_TRANSFORM_COUNT;

    for (int i = 0; i < MAX_TRANSFORM_COUNT; ++i)
    {
        transform_set_default(&scene->transforms[i]);
    }

    for (u32 i = 0; i < SCENE_UNIT_SPAWN_COUNT; i++)
    {
        Scene_Unit_Battle_Spot* spawn_info = &scene->unit_battle_spot[i];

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




}

Transform_Handle scene_transform_acquire(Scene* scene)
{
    MASSERT(scene);
    if (scene->transform_count >= MAX_TRANSFORM_COUNT)
    {
        FATAL("OUT OF TRANSFORMS");
        return  (Transform_Handle){INVALID_HANDLE,INVALID_HANDLE};
    }

    Transform_Handle out_transform =  (Transform_Handle){
        .handle = scene->transform_count,
        .gen = 0,
    };

    transform_set_default(&scene->transforms[scene->transform_count]);
    scene->transform_count++;

    return out_transform;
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


void scene_save(Asset_System* asset_system, Scene* scene)
{
    FILE* fptr = fopen(string_to_c_string(scene->scene_name), "wb");
    if (!fptr)
    {
        WARN("SCENE SAVE: FAILED TO OPEN FILE");
        return;
    }


    Scene_File_Header file_header = {
        .version = SCENE_FILE_VERSION,
        .magic_number = SCENE_FILE_MAGIC_NUMBER,
    };

    fwrite(&file_header, sizeof(Scene_File_Header), 1, fptr);

    fwrite(&scene->unit_battle_spot, sizeof(scene->unit_battle_spot), 1, fptr);

    // fwrite(&scene->camera, sizeof(u32), 1, fptr);

    fwrite(&asset_system->light_system.directional_light_count, sizeof(u32), 1, fptr);
    fwrite(&asset_system->light_system.spot_light_count, sizeof(u32), 1, fptr);
    fwrite(&asset_system->light_system.point_light_count, sizeof(u32), 1, fptr);

    fwrite(&scene->scene_mesh_count, sizeof(u32), 1, fptr);
    fwrite(&scene->scene_skinned_mesh_count, sizeof(u32), 1, fptr);

    //write out data


    fclose(fptr);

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



