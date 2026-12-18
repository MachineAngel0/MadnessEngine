#include "lights.h"


bool light_system_init(Light_System* light_system, Memory_System* memory_system)
{
    //TODO: TEMP FOR NOW
    light_system->directional_light_count = 0;
    light_system->point_light_count = 0;
    light_system->spot_light_count = 0;

    light_system->max_directional_light_count = LIGHT_DIRECTIONAL_MAX;
    light_system->max_point_light_count = LIGHT_POINT_MAX;
    light_system->max_spot_light_count = LIGHT_SPOT_MAX;

    light_system->directional_lights =
        memory_system_alloc(memory_system, sizeof(Directional_Light) * light_system->max_directional_light_count,
                            MEMORY_SUBSYSTEM_RESOURCE);

    light_system->spot_lights =
        memory_system_alloc(memory_system, sizeof(Spot_Light) * light_system->max_spot_light_count,
                            MEMORY_SUBSYSTEM_RESOURCE);

    light_system->point_lights =
        memory_system_alloc(memory_system, sizeof(Point_Light) * light_system->max_point_light_count,
                            MEMORY_SUBSYSTEM_RESOURCE);

    //idk if we actually need to do this, makes more sense to do when handing it out
    for (u32 point_light_idx = 0; point_light_idx < light_system->max_point_light_count; point_light_idx++)
    {
        point_light_init(&light_system->point_lights[point_light_idx]);
    }
    for (u32 directional_light_idx = 0; directional_light_idx < light_system->max_directional_light_count;
         directional_light_idx++)
    {
        directional_light_init(&light_system->directional_lights[directional_light_idx]);
    }

    for (u32 spot_light_idx = 0; spot_light_idx < light_system->max_spot_light_count;
         spot_light_idx++)
    {
        spot_light_init(&light_system->spot_lights[spot_light_idx]);
    }


    light_system->spot_lights[0].color = (vec4s){0.0f, 1.0f, 0.0f, 0.0f};
    light_system->spot_lights[0].position = (vec4s){2.0f, 5.0f, -6.0f, 0.0f};
    light_system->spot_lights[0].direction = (vec3s){-5.0f, -10.0f, 17.0f};


    INFO("LIGHT SYSTEM CREATED")

    return true;
}

Render_Packet_Lights light_system_generate_render_packet(Light_System* light_system)
{
    return (Render_Packet_Lights)
    {
        .directional_lights = light_system->directional_lights,
        .directional_light_count = light_system->directional_light_count,
        .point_lights = light_system->point_lights,
        .point_light_count = light_system->point_light_count,
        .spot_lights = light_system->spot_lights,
        .spot_light_count = light_system->spot_light_count,
    };
}


void directional_light_init(Directional_Light* light)
{

    light->diffuse = 0.5f;
    light->specular = 0.5f;

    light->color = (vec3s){1.0f, 0.0f, 0.5f};
    light->direction = (vec3s){-1.0f, -0.5f, -10.0f};
    light->orthobox_extent = 10.f;
}

void point_light_init(Point_Light* light)
{
    // light->position = glms_vec4_zero();
    // light->color = glms_vec4_one();

    light->color = (vec4s){1.0f, 1.0f, 0.0f, 0.0f};
    light->position = (vec4s){4.0f, 0.0f, 1.0f, 0.0f};

    light->diffuse = 0.5f;
    light->specular = 0.5f;

    // light->intensity = 1.0f;
    // light->radius = 1.0f;


    light->constant = 1.0f;
    light->linear = 0.09f;
    light->quadratic = 0.032f;

    light->range = 90.f;
}

void spot_light_init(Spot_Light* light)
{
    light->position = glms_vec4_zero();
    light->color = glms_vec4_one();
    light->direction = glms_vec3_zero();

    light->range = 90.f;
    light->diffuse = 0.5f;
    light->specular = 0.5f;

    light->angle_cut_off = 45.0f;
    light->angle_outer_cut_off = 60.0f;

    // light->intensity = 1.0f;
    // light->radius = 1.0f;


    light->constant = 1.0f;
    light->linear = 0.09f;
    light->quadratic = 0.032f;
}

void light_system_serialize(Light_System* light_system, FILE* fptr)
{
    MASSERT(fptr);

    fwrite(&light_system->directional_light_count, sizeof(u32), 1, fptr);
    fwrite(&light_system->spot_light_count, sizeof(u32), 1, fptr);
    fwrite(&light_system->point_light_count, sizeof(u32), 1, fptr);

    fwrite(light_system->directional_lights, sizeof(Directional_Light) * light_system->directional_light_count, 1,
           fptr);
    fwrite(light_system->spot_lights, sizeof(Spot_Light) * light_system->spot_light_count, 1, fptr);
    fwrite(light_system->point_lights, sizeof(Point_Light) * light_system->point_light_count, 1, fptr);
}

void light_system_deserialize(Light_System* light_system, FILE* fptr, Scratch_Allocator* scratch)
{
    u32 directional_light_count = 0;
    u32 spot_light_count = 0;
    u32 point_light_count = 0;
    fread(&directional_light_count, sizeof(u32), 1, fptr);
    fread(&spot_light_count, sizeof(u32), 1, fptr);
    fread(&point_light_count, sizeof(u32), 1, fptr);


    Directional_Light* temp_directional_light = allocator_alloc(scratch->allocator, sizeof(Directional_Light) * directional_light_count);
    Spot_Light* temp_spot_light = allocator_alloc(scratch->allocator, sizeof(Spot_Light) * spot_light_count);
    Point_Light* temp_point_light = allocator_alloc(scratch->allocator, sizeof(Point_Light) * point_light_count);

    fread(temp_directional_light, sizeof(Directional_Light) * directional_light_count,  1,
           fptr);
    fread(temp_spot_light, sizeof(Spot_Light) * spot_light_count, 1, fptr);
    fread(temp_point_light, sizeof(Point_Light) * point_light_count, 1, fptr);
    //TODO: has to be loaded into an abitrary slot
    for (u32 i = 0; i < directional_light_count ; i++)
    {
        const Directional_Light_Handle handle = directional_light_acquire(light_system);
        light_system->directional_lights[handle.handle] = temp_directional_light[i];
    }

    for (u32 i = 0; i < spot_light_count; i++)
    {
        const Spot_Light_Handle handle = spot_light_acquire(light_system);
        light_system->spot_lights[handle.handle] = temp_spot_light[i];

    }


    for (u32 i = 0; i < point_light_count; i++)
    {
        const Point_Light_Handle handle = point_light_acquire(light_system);
        light_system->point_lights[handle.handle] = temp_point_light[i];
    }
}
