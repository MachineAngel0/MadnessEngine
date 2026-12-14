#include "lights.h"


bool light_system_init(Light_System* light_system, Memory_System* memory_system)
{
    //TODO: TEMP FOR NOW
    light_system->directional_light_count = 1;
    light_system->point_light_count = 1;
    light_system->spot_light_count = 1;

    light_system->directional_lights =
        memory_system_alloc(memory_system, sizeof(Directional_Light) * light_system->directional_light_count,
                            MEMORY_SUBSYSTEM_RESOURCE);

    light_system->spot_lights =
        memory_system_alloc(memory_system, sizeof(Spot_Light) * light_system->spot_light_count,
                            MEMORY_SUBSYSTEM_RESOURCE);

    light_system->point_lights =
        memory_system_alloc(memory_system, sizeof(Point_Light) * light_system->point_light_count,
                            MEMORY_SUBSYSTEM_RESOURCE);


    for (u32 point_light_idx = 0; point_light_idx < light_system->point_light_count; point_light_idx++)
    {
        point_light_init(&light_system->point_lights[point_light_idx]);
    }
    for (u32 directional_light_idx = 0; directional_light_idx < light_system->directional_light_count;
         directional_light_idx++)
    {
        directional_light_init(&light_system->directional_lights[directional_light_idx]);
    }

    for (u32 spot_light_idx = 0; spot_light_idx < light_system->spot_light_count;
         spot_light_idx++)
    {
        spot_light_init(&light_system->spot_lights[spot_light_idx]);
    }


    //TODO: remove later just some test lights for now
    light_system->directional_lights[0].color = (vec3s){1.0f, 0.0f, 0.5f};
    light_system->directional_lights[0].direction = (vec3s){-1.0f, -0.5f, -10.0f};
    light_system->directional_lights[0].orthobox_extent = 10.f;

    light_system->point_lights[0].color = (vec4s){1.0f, 1.0f, 0.0f, 0.0f};
    light_system->point_lights[0].position = (vec4s){4.0f, 0.0f, 1.0f, 0.0f};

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
    light->direction = glms_vec3_zero();
    light->color = glms_vec3_zero();

    light->diffuse = 0.5f;
    light->specular = 0.5f;
}

void point_light_init(Point_Light* light)
{
    light->position = glms_vec4_zero();
    light->color = glms_vec4_one();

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
