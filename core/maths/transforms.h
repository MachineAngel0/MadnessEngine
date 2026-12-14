#ifndef TRANSFORMS_H
#define TRANSFORMS_H

#include "math_types.h"


typedef struct Transform
{
    vec3s position; //literally no need to create a vec2 version of this
    vec3s euler_angles;
    versors rotation;
    vec3s scale;
    mat4s local;
    bool is_dirty;
    struct Transform* parent;
} Transform;







//create operations
MAPI Transform* transform_from_position_rotation_scale(vec3s position, versors rotation, vec3s scale,
                                                       Allocator* arena);
MAPI Transform* transform_create(Allocator* arena);
MAPI void transform_set_default(Transform* transform);

//attachment
MAPI void transform_set_parent(Transform* child_transform, Transform* parent);


MAPI Transform* transform_from_position(vec3s position, Allocator* arena);
MAPI Transform* transform_from_rotation(versors rotation, Allocator* arena);

MAPI Transform* transform_from_scale(vec3s scale, Allocator* arena);


//set operations
MAPI void transform_set_position(Transform* t, vec3s position);
MAPI void transform_set_rotation(Transform* t, versors rotation);
MAPI void transform_set_scale(Transform* t, vec3s scale);
MAPI void transform_set_from_transform(Transform* transform_to_set, const Transform* transform_to);


//perform operation
MAPI void transform_translate(Transform* t, vec3s position);
MAPI void transform_rotate(Transform* t, versors rotation);
MAPI void transform_rotate_euler(Transform* t);
MAPI void transform_scale(Transform* t, vec3s scale);
MAPI mat4s transform_set_local_internal(Transform* t);

//

mat4s transform_get_local(Transform* t);

mat4s transform_get_world(Transform* t);

vec4s transform_get_world_position(Transform* t);
versors transform_get_world_rotation(Transform* t);
vec3s transform_get_world_rotation_euler(Transform* t);
// vec3s transform_get_world_scale(Transform* t);

void transform_world_decompose(Transform* t, vec4s* translation,  mat4s* rotation, vec3s* scale);

void transform_mark_dirty(Transform* t);


vec3s transform_get_world_forward(Transform* t);


void transform_serialize(Transform* t, FILE* fptr)
{
    MASSERT(fptr)

    fwrite(t->euler_angles.raw, sizeof(vec3s), 1, fptr);
    fwrite(t->local.raw, sizeof(mat4s), 1, fptr);
    fwrite(t->position.raw, sizeof(vec3s), 1, fptr);
    fwrite(t->rotation.raw, sizeof(versor), 1, fptr);
    fwrite(t->scale.raw, sizeof(vec3s), 1, fptr);
}

void transform_deserialize(Transform* out_t, FILE* fptr)
{
    fread(out_t->euler_angles.raw, sizeof(vec3s), 1, fptr);
    fread(out_t->local.raw, sizeof(mat4s), 1, fptr);
    fread(out_t->position.raw, sizeof(vec3s), 1, fptr);
    fread(out_t->rotation.raw, sizeof(versor), 1, fptr);
    fread(out_t->scale.raw, sizeof(vec3s), 1, fptr);
}


#endif //TRANSFORMS_H
