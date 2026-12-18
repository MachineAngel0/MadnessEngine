#ifndef LIGHTS_H
#define LIGHTS_H

#include "resource_types.h"


#define LIGHT_DIRECTIONAL_MAX 2
#define LIGHT_SPOT_MAX 64
#define LIGHT_POINT_MAX 64

typedef struct Directional_Light_Handle
{
    u8 handle;
} Directional_Light_Handle;

typedef struct Point_Light_Handle
{
    u8 handle;
} Point_Light_Handle;

typedef struct Spot_Light_Handle
{
    u8 handle;
} Spot_Light_Handle;



bool light_system_init(Light_System* light_system, Memory_System* memory_system);

Render_Packet_Lights light_system_generate_render_packet(Light_System* light_system);

void directional_light_init(Directional_Light* light);

void point_light_init(Point_Light* light);

void spot_light_init(Spot_Light* light);


void light_system_serialize(Light_System* light_system, FILE* fptr);
void light_system_deserialize(Light_System* light_system, FILE* fptr, Scratch_Allocator* scratch);


Directional_Light_Handle directional_light_acquire(Light_System* light_system)
{
    if (light_system->directional_light_count >= light_system->max_directional_light_count)
    {
        return (Directional_Light_Handle){0};
    }

    directional_light_init(&light_system->directional_lights[light_system->directional_light_count]);

    light_system->directional_light_count++;

    return (Directional_Light_Handle){light_system->directional_light_count - 1};
}

void directional_light_release(Directional_Light_Handle handle);
Directional_Light* directional_light_get(Directional_Light_Handle handle);

Point_Light_Handle point_light_acquire(Light_System* light_system)
{
    if (light_system->point_light_count >= light_system->max_point_light_count)
    {
        return (Point_Light_Handle){0};
    }

    point_light_init(&light_system->point_lights[light_system->point_light_count]);

    light_system->point_light_count++;

    return  (Point_Light_Handle){light_system->point_light_count - 1};
}

void point_light_release(Point_Light_Handle handle);
Point_Light* point_light_get(Point_Light_Handle handle);

Spot_Light_Handle spot_light_acquire(Light_System* light_system)
{
    if (light_system->spot_light_count >= light_system->max_spot_light_count)
    {
        return (Spot_Light_Handle){0};
    }

    spot_light_init(&light_system->spot_lights[light_system->spot_light_count]);

    light_system->spot_light_count++;

    return (Spot_Light_Handle){light_system->spot_light_count - 1};
}

void spot_light_release(Spot_Light_Handle handle);
Spot_Light* spot_light_get(Spot_Light_Handle handle);


#endif //LIGHTS_H
