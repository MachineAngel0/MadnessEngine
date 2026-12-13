#ifndef LIGHTS_H
#define LIGHTS_H

#include "resource_types.h"


typedef struct Light_System
{
    //each type is an array of them
    Directional_Light* directional_lights;
    u32 directional_light_count;

    Point_Light* point_lights;
    u32 point_light_count;

    Spot_Light* spot_lights;
    u32 spot_light_count;

}Light_System;

Light_System* light_system_init(Asset_System* asset_system, Memory_System* memory_system);



void directional_light_init(Directional_Light* light);

void point_light_init(Point_Light* light);

void spot_light_init(Spot_Light* light);



#endif //LIGHTS_H
