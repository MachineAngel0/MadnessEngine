#ifndef LIGHTS_H
#define LIGHTS_H

#include "resource_types.h"


#define LIGHT_DIRECTIONAL_MAX 2
#define LIGHT_SPOT_MAX 64
#define LIGHT_POINT_MAX 64


bool light_system_init(Light_System* light_system, Memory_System* memory_system);

Render_Packet_Lights light_system_generate_render_packet(Light_System* light_system);

void directional_light_init(Directional_Light* light);

void point_light_init(Point_Light* light);

void spot_light_init(Spot_Light* light);



#endif //LIGHTS_H
