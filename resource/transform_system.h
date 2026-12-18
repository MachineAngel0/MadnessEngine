#ifndef TRANSFORM_SYSTEM_H
#define TRANSFORM_SYSTEM_H

#include "resource_types.h"


bool transform_system_init(Transform_System* transform_system, Memory_System* memory_system)
{
    transform_system->transforms = memory_system_alloc(memory_system, sizeof(Transform) * MAX_TRANSFORM_COUNT,
                                        MEMORY_SUBSYSTEM_RESOURCE);
    transform_system->world_transforms = memory_system_alloc(memory_system, sizeof(mat4s) * MAX_TRANSFORM_COUNT,
                                                  MEMORY_SUBSYSTEM_RESOURCE);


    transform_system->transform_count = 1;
    transform_system->max_transform_count = MAX_TRANSFORM_COUNT;

    for (int i = 0; i < MAX_TRANSFORM_COUNT; ++i)
    {
        transform_set_default(&transform_system->transforms[i]);
    }
}

bool transform_system_deinit(Transform_System* transform_system, Memory_System* memory_system)
{
    memory_system_memory_free(memory_system, transform_system->transforms, MEMORY_SUBSYSTEM_RESOURCE);

}

void transform_system_update(Transform_System* transform_system)
{
    for (int i = 0; i < transform_system->transform_count; ++i)
    {
        transform_system->world_transforms[i] = transform_get_world(&transform_system->transforms[i]);
    }
}



Transform_Handle transform_system_acquire(Transform_System* transform_system)
{
    MASSERT(transform_system);
    if (transform_system->transform_count >= MAX_TRANSFORM_COUNT)
    {
        FATAL("OUT OF TRANSFORMS");
        return  (Transform_Handle){INVALID_HANDLE,INVALID_HANDLE};
    }

    Transform_Handle out_transform =  (Transform_Handle){
        .handle = transform_system->transform_count,
        .gen = 0,
    };

    transform_set_default(&transform_system->transforms[transform_system->transform_count]);
    transform_system->transform_count++;

    return out_transform;
}
Transform* transform_system_get(Transform_System* transform_system, Transform_Handle handle)
{
    //TODO: check generation
    return &transform_system->transforms[handle.handle];
}


#endif //TRANSFORM_SYSTEM_H
