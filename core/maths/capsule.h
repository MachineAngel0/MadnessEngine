#ifndef SPHERE_H
#define SPHERE_H

#include "math_types.h"
#include "math_lib.h"


//NOTE:
// r = radius
// d = diameter


MINLINE float capsule2_default_init(Madness_Capsule2* c)
{
    transform_set_default(&c->transform);
    c->radius = 1.0f;
    c->half_height = 1.0f;
}


#endif //SPHERE_H
