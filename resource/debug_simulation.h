#ifndef DEBUG_SIMULATION_H
#define DEBUG_SIMULATION_H

#include "debug_draw.h"
#include "math_lib.h"
#include "resource_types.h"


void debug_simulation_update(Asset_System* asset_system)
{
    //debug draw
    for (u32 i = 0; i < SCENE_UNIT_SPAWN_COUNT; i++)
    {
        Scene_Unit_Battle_Spot* spawn_info = &asset_system->scene->unit_battle_spot[i];

        vec4s capsule_color;
        switch (spawn_info->battle_spot_type)
        {
        case Battle_Spot_Type_PLAYER:
            capsule_color = COLOR4_GREEN;
            break;
        case Battle_Spot_Type_ENEMY:
            capsule_color = COLOR4_RED;
            break;
        case Battle_Spot_Type_DECISION_SPOT_PLAYER:
            capsule_color = COLOR4_MAGENTA;
            break;
        case Battle_Spot_Type_DECISION_SPOT_ENEMY:
            capsule_color = COLOR4_ORANGE;
            break;
        }

        debug_draw_capsule2(spawn_info->capsule2.transform.position, spawn_info->capsule2.transform.rotation, spawn_info->capsule2.radius,
                            spawn_info->capsule2.half_height, capsule_color);
    }


    //TODO: using our own file system we can check if we accidently left a file open

}



#endif //DEBUG_SIMULATION_H
