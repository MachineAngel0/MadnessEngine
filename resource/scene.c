#include "scene.h"

#include "debug_draw.h"

Scene* scene_init(Asset_System* asset_system, Memory_System* memory_system)
{
    Scene* scene = memory_system_alloc(memory_system, sizeof(Scene), MEMORY_SUBSYSTEM_RESOURCE);


    scene->scene_mesh = memory_system_alloc(memory_system, sizeof(Scene_Mesh_Instance) * MAX_MESH_COUNT,
                                            MEMORY_SUBSYSTEM_RESOURCE);
    scene->scene_mesh_count = 0;


    scene->scene_skinned_mesh = memory_system_alloc(memory_system,
                                                    sizeof(Scene_Skinned_Mesh_Instance) * MAX_SKINNED_MESH_COUNT,
                                                    MEMORY_SUBSYSTEM_RESOURCE);
    scene->scene_skinned_mesh_count = 0;


    scene->entity_id = 1;


    for (u32 i = 0; i < SCENE_UNIT_SPAWN_COUNT; i++)
    {
        Scene_Unit_Battle_Spot* spawn_info = &scene->unit_battle_spot[i];

        Madness_Capsule2* capsule2 = &spawn_info->capsule2;
        capsule2_default_init(capsule2);
    }


    //set the main camera to the free look camera

    //TODO: i guess we want to load in the default scene
    // scene_load(asset_system, &(STRING("crash intended if you see this")));


    MASSERT(scene);

    return scene;
}

bool scene_shutdown(Scene* scene, Memory_System* memory_system)
{
    MASSERT(scene);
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
}


void scene_set_main_camera(Scene* scene, const Camera_Handle camera_handle)
{
    scene->main_camera = camera_handle;
}

#define TEST_SCENE_NAME "../scene/test_scene.mscene"

void scene_save(Asset_System* asset_system, Scene* scene)
{
    // FILE* fptr = fopen(string_to_c_string(scene->scene_name), "wb");


    FILE* fptr = fopen(TEST_SCENE_NAME, "wb");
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
    // scene->scene_name = string_duplicate(scene_to_open); //TODO: write scene name

    // fwrite(&scene->unit_battle_spot, sizeof(scene->unit_battle_spot), 1, fptr);

    light_system_serialize(&asset_system->light_system, fptr);


    // fwrite(&scene->camera, sizeof(u32), 1, fptr);
    // fwrite(&scene->scene_mesh_count, sizeof(u32), 1, fptr);
    // fwrite(&scene->scene_skinned_mesh_count, sizeof(u32), 1, fptr);

    //write out data


    fclose(fptr);
}

void scene_load(Asset_System* asset_system, String* scene_to_open)
{
    //TODO: probably want to generate default levels for all the ones we want plus some test levels
    //TODO: or we can just load the default level, and make sure that has some default data in it
    // const char* file_path = string_to_c_string_allocator(scene_to_open, asset_system->frame_allocator);
    // if (!filesystem_does_file_exist(file_path))
    // {

        // MASSERT_MSG_FALSE("INVALID SCENE NAME");
    // }

    // FILE* fptr = fopen(string_to_c_string(scene_to_open), "rb");
    FILE* fptr = fopen(TEST_SCENE_NAME, "rb");

    if (!fptr)
    {
        WARN("SCENE LOAD: INVALID SCENE NAME");
        return;
    }

    Scene_File_Header file_header = {0};
    fread(&file_header, sizeof(Scene_File_Header), 1, fptr);
    MASSERT(file_header.version == SCENE_FILE_VERSION);
    MASSERT(file_header.magic_number == SCENE_FILE_MAGIC_NUMBER);

    // scene->scene_name = string_duplicate(scene_to_open);


    Scratch_Allocator scratch_allocator = scratch_allocator_begin(asset_system->allocator);
    light_system_deserialize(&asset_system->light_system, fptr, &scratch_allocator);


    scratch_allocator_end(scratch_allocator);
    fclose(fptr);
}
