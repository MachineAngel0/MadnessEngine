#ifndef CAMERA_H
#define CAMERA_H

#include "input.h"
#include "maths/math_types.h"
#include "resource_types.h"


// bool camera_mouse_movement_event(u16 code, void* sender, void* listener_inst, event_context context);
// bool camera_mouse_movement_scroll_event(u16 code, void* sender, void* listener_inst, event_context context);
// bool camera_keyboard_event(u16 code, void* sender, void* listener_inst, event_context context);


bool camera_system_init(Camera_System* camera_system, u32 camera_count, Transform_System* transform_system, Memory_System* memory_system);
bool camera_system_shutdown(Camera_System* camera_system, Memory_System* memory_system);

void camera_system_update(const Camera_System* camera_system, const float dt);

Camera_Handle camera_system_acquire(const Camera_System* camera_system, bool uses_input);
void camera_system_release(const Camera_System* camera_system, Camera_Handle handle);

Camera* camera_system_get(const Camera_System* camera_system, Camera_Handle handle);




void camera_init(Camera* out_camera);


// processes input received from any keyboard-like input system. Accepts input parameter in the form of camera defined ENUM (to abstract it from windowing systems)
void camera_process_keyboard(Camera* cam, Camera_Movement movement_direction, float deltaTime);


// processes input received from a mouse input system. Expects the offset value in both the x and y direction.
void camera_process_mouse_movement(Camera* cam, float dt, float x_offset, float y_offset, bool constrain_pitch);
// processes input received from a mouse scroll-wheel event. Only requires input on the vertical wheel-axis
void camera_change_fov(Camera* cam, float y_offset);


void camera_update(Input_System* input_syste, Camera* cam, float dt);

mat4s camera_get_view_matrix(Camera* cam);
mat4s camera_get_fps_view_matrix(Camera* cam);

vec4s camera_get_world_position(Camera* cam);

mat4s camera_get_projection(Camera* cam, float width, float height);

void camera_render_ui_info(Camera* camera);



//
typedef struct Camera_Look_At_Interpolation
{
    vec3s look_at_location;
    float time_left;
    float inter_speed;
    //TODO: interpolation/easing type
}Camera_Look_At_Interpolation;

void camera_look_at_instant(Camera* camera, vec3 look_at_location);
void camera_look_at(Camera* camera, vec3 look_at_location, float interpolation_duration);


//TODO:
void camera_serialize(Camera* camera);
void camera_deserialize(Camera* camera);

/*
void camera_update_view_matrix(camera* out_camera)
{

    mat4 rotM = mat4(1.0f);
    mat4 transM;
    glm_vec3_
    rotM = glm_rotate(rotM, glm_rad(out_camera->rotation) *  1.0f), vec3(1.0f, 0.0f, 0.0f));
    rotM = glm_rotate(rotM, glm_rad(rotation.y), vec3(0.0f, 1.0f, 0.0f));
    rotM = glm_rotate(rotM, glm_rad(rotation.z), vec3(0.0f, 0.0f, 1.0f));



    vec3 translation = position;

    transM = glm_translate(glm_mat4_identity, translation);

    matrices.view = rotM * transM;

    viewPos = glm::vec4(position, 0.0f) * glm::vec4(-1.0f, 1.0f, -1.0f, 1.0f);


}


//TODO:
// void camera_destroy()
// {
// }
// calculates the front vector from the Camera's (updated) Euler Angles



*/


#endif //CAMERA_H
