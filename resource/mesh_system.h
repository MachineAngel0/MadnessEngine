#ifndef MESH_H
#define MESH_H
#include "animation_system.h"
#include "material_system.h"


Mesh_System* mesh_system_init(Asset_System* resource_system, Memory_System* memory_system);

bool mesh_system_shutdown(Mesh_System* mesh_system, Memory_System* memory_system);



#endif
