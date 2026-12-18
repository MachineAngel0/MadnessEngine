#include "camera.h"
#include "math_lib.h"


bool camera_system_init(Camera_System* camera_system, u32 camera_count, Transform_System* transform_system, Memory_System* memory_system)
{
    camera_system->camera_count = camera_count;
    camera_system->cameras =
        memory_system_alloc(memory_system, sizeof(Camera) * camera_count, MEMORY_SUBSYSTEM_RESOURCE);

    camera_system->default_invalid_handle = (Camera_Handle){.handle = 0};

    for (u32 i = 0; i < camera_system->camera_count; i++)
    {
        camera_init(&camera_system->cameras[i]);
        camera_system->cameras[i].is_free = true;
        camera_system->cameras[i].tag = CAMERA_TAG_NOTHING;

        camera_system->cameras[i].transform_handle = transform_system_acquire(transform_system);
        camera_system->cameras[i].transform = transform_system_get(transform_system, camera_system->cameras[i].transform_handle);
    }
    return true;
}

bool camera_system_shutdown(Camera_System* camera_system, Memory_System* memory_system)
{
    //TODO: hookit up and free the cameras
    MASSERT_FALSE()
    return true;
}

void camera_system_update(const Camera_System* camera_system, const float dt)
{
    for (u32 i = 0; i < camera_system->camera_count; i++)
    {
        camera_update(input_system, &camera_system->cameras[i], dt);
    }
}

Camera_Handle camera_system_acquire(const Camera_System* camera_system, bool uses_input)
{
    for (u32 i = 1; i < camera_system->camera_count; i++)
    {
        if (camera_system->cameras[i].is_free)
        {
            camera_init(&camera_system->cameras[i]);
            camera_system->cameras[i].is_free = false;
            camera_system->cameras[i].uses_input = uses_input;
            return (Camera_Handle){i};
        }
    }
    return (Camera_Handle){INVALID_HANDLE};
}

void camera_system_release(const Camera_System* camera_system, Camera_Handle handle)
{
    if (handle.handle == 0 ||
        handle.handle >= camera_system->camera_count)
    {
        M_ERROR("INVALID CAMERA HANDLE");
        return;
    }

    //TODO: maybe bump a generation here if needed
    Camera* camera = &camera_system->cameras[handle.handle];
    camera->is_free = true;
}

Camera* camera_system_get(const Camera_System* camera_system, const Camera_Handle handle)
{
    if (handle.handle == 0 ||
        handle.handle >= camera_system->camera_count)
    {
        M_ERROR("INVALID CAMERA HANDLE");
        return &camera_system->cameras[0];
    }


    return &camera_system->cameras[handle.handle];
}

void camera_render_ui_info(Camera* camera)
{
    ImGui_transform(camera->transform);
    ImGui_DragFloat("Pitch", &camera->transform->euler_angles.x);
    ImGui_DragFloat("Yaw", &camera->transform->euler_angles.y);


    ImGui_DragFloat("Rotation Speed", &camera->rotation_speed);
    ImGui_DragFloat("Move Speed", &camera->move_speed);

    ImGui_DragFloat("Fov", &camera->fov);
    ImGui_DragFloat("Z Near", &camera->znear);
    ImGui_DragFloat("Z Far", &camera->zfar);


    // mat4s projection;
    // mat4s view;

    ImGui_ComboChar("Camera Tag", (int*)&camera->tag, Camera_Tag_enum_string,
                    ARRAYSIZE(Camera_Tag_enum_string));


    ImGui_Text("is free: %s", camera->is_free ? "true" : "false");
    ImGui_Text("uses input: %s", camera->uses_input ? "true" : "false");
}


void camera_init(Camera* out_camera)
{
    // memset(out_camera, 0, sizeof(camera));

    // Default camera values
    const float MOVE_SPEED = 3.5f;
    const float SENSITIVITY = 500.0f;
    const float FOV = 90.0f;
    const float ZNEAR = 0.1f;
    const float ZFAR = 100.0f;

    out_camera->rotation_speed = SENSITIVITY;
    out_camera->move_speed = MOVE_SPEED;


    out_camera->fov = FOV;
    out_camera->znear = ZNEAR;
    out_camera->zfar = ZFAR;

    out_camera->projection = glms_mat4_identity();
    out_camera->view = glms_mat4_identity();

    // out_camera->pitch = 90.0f;
    // out_camera->yaw = 180.0f;


    out_camera->perspective_type = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE;
    out_camera->type = CAMERA_TYPE_FPS;
    out_camera->tag = CAMERA_TAG_NOTHING;


    // event_register(EVENT_MOUSE_MOVED, 50, camera_mouse_movement_event);
    // event_register(EVENT_MOUSE_WHEEL, 50, camera_mouse_movement_scroll_event);
    // event_register(EVENT_KEY_PRESSED, 50, camera_keyboard_event);
}


// processes input received from any keyboard-like input system. Accepts input parameter in the form of camera defined ENUM (to abstract it from windowing systems)
void camera_process_keyboard(Camera* cam, Camera_Movement movement_direction, float deltaTime)
{
    float velocity = cam->move_speed * deltaTime;
    float pitch = deg_to_rad(cam->transform->euler_angles.x);
    float yaw = deg_to_rad(cam->transform->euler_angles.y);

    float cos_pitch = cosf(pitch);
    float sin_pitch = sinf(pitch);
    float cos_yaw = cosf(yaw);
    float sin_yaw = sinf(yaw);

    // Standard FPS forward vector (left-handed)
    vec3s forward = {cos_pitch * sin_yaw, sin_pitch, cos_pitch * cos_yaw};
    forward = glms_vec3_normalize(forward);


    vec3s right = glms_vec3_normalize(glms_vec3_cross(GLMS_YUP, forward));

    if (movement_direction == CAMERA_MOVEMENT_FORWARD)
    {
        vec3s t = glms_vec3_scale(forward, velocity);
        cam->transform->position = glms_vec3_add(cam->transform->position, t);
    }
    if (movement_direction == CAMERA_MOVEMENT_BACKWARD)
    {
        vec3s t = glms_vec3_scale(forward, velocity);
        cam->transform->position = glms_vec3_sub(cam->transform->position, t);
    }
    if (movement_direction == CAMERA_MOVEMENT_LEFT)
    {
        vec3s t = glms_vec3_scale(right, velocity);
        cam->transform->position = glms_vec3_add(cam->transform->position, t);
    }
    if (movement_direction == CAMERA_MOVEMENT_RIGHT)
    {
        vec3s t = glms_vec3_scale(right, velocity);
        cam->transform->position = glms_vec3_sub(cam->transform->position, t);
    }

}


// processes input received from a mouse input system. Expects the offset value in both the x and y direction.
void camera_process_mouse_movement(Camera* cam, float dt, float x_offset, float y_offset, bool constrain_pitch)
{
    cam->transform->euler_angles.y -= x_offset * cam->rotation_speed * dt;
    cam->transform->euler_angles.x -= y_offset * cam->rotation_speed * dt;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (constrain_pitch)
    {
        cam->transform->euler_angles.x = clamp_f32(cam->transform->euler_angles.x, -89.0f, 89.0f);
    }

    // Don't clamp yaw; wrap it instead if desired.
    if (cam->transform->euler_angles.y >= 360.0f)
        cam->transform->euler_angles.y -= 360.0f;

    if (cam->transform->euler_angles.y < 0.0f)
        cam->transform->euler_angles.y += 360.0f;

    // DEBUG("PITCH: %f, YAW: %f", cam->pitch, cam->yaw);

}

// processes input received from a mouse scroll-wheel event. Only requires input on the vertical wheel-axis
void camera_change_fov(Camera* cam, float y_offset)
{
    cam->fov -= y_offset;
    if (cam->fov < 1.0f)
        cam->fov = 1.0f;
    if (cam->fov > 120.0f)
        cam->fov = 120.0f;
    DEBUG("FOV CHANGED: %f", cam->fov)
}


void camera_update(Input_System* input_system, Camera* cam, float dt)
{
    if (!cam->uses_input) { return; }

    if (input_is_key_pressed(KEY_W))
    {
        camera_process_keyboard(cam, CAMERA_MOVEMENT_FORWARD, dt);
    }
    if (input_is_key_pressed(KEY_S))
    {
        camera_process_keyboard(cam, CAMERA_MOVEMENT_BACKWARD, dt);
    }
    if (input_is_key_pressed(KEY_A))
    {
        camera_process_keyboard(cam, CAMERA_MOVEMENT_LEFT, dt);
    }
    if (input_is_key_pressed(KEY_D))
    {
        camera_process_keyboard(cam, CAMERA_MOVEMENT_RIGHT, dt);
    }


    if (input_is_key_pressed(KEY_LSHIFT))
    {
        s16 x;
        s16 y;
        input_get_mouse_change(&x, &y);
        camera_process_mouse_movement(cam, dt, x, y, true);
    }
    else
    {
        camera_process_mouse_movement(cam, dt, 0, 0, true);
    }


    if (input_key_released_unique(KEY_Z))
    {
        camera_change_fov(cam, -10.0f);
    }
    if (input_key_released_unique(KEY_X))
    {
        camera_change_fov(cam, 10.0f);
    }


    //marks it dirty and applies and euler angle changes
    transform_rotate_euler(cam->transform);



}

mat4s camera_get_view_matrix(Camera* cam)
{
    // glms_look()
    // mat4s temp_view = mat4_translation((vec3s){cam->pos.x, cam->pos.y, cam->pos.z + 1.0f});
    // return glms_mat4_inv(temp_view);
    //TODO:
    return glms_mat4_identity();
}

vec4s camera_get_world_position(Camera* cam)
{

    // (vec4s){cam->transform->position.x, cam->transform->position.y, cam->transform->position.z, 1.0};
    return transform_get_world_position(cam->transform);
}

mat4s camera_get_fps_view_matrix(Camera* cam)
{
    /*float pitch = deg_to_rad(cam->pitch);
    float yaw = deg_to_rad(cam->yaw);

    float cos_pitch = cosf(pitch);
    float sin_pitch = sinf(pitch);
    float cos_yaw = cosf(yaw);
    float sin_yaw = sinf(yaw);

    // Standard FPS forward vector (left-handed)
    vec3s forward = {cos_pitch * sin_yaw, sin_pitch, cos_pitch * cos_yaw};
    forward = glms_vec3_normalize(forward);

    // Compute right & up
    vec3s worldUp = glms_vec3_up();
    vec3s right = glms_vec3_normalize(glms_vec3_cross(forward, worldUp));
    vec3s camera_up = glms_vec3_cross(forward, right);

    // Build view matrix directly

    mat4s view = (mat4s){
        .raw[0] = (vec4s){.raw[0] = right.x, .raw[1] =camera_up.x, .raw[2] =forward.x, .raw[3] = 0.0f},
        .raw[1] = (vec4s){right.y, camera_up.y, forward.y, 0.0f},
        .raw[2] = (vec4s){right.z, camera_up.z, forward.z, 0.0f},
        .raw[3] = (vec4s){
            -glms_vec3_dot(right, cam->pos),
            -glms_vec3_dot(camera_up, cam->pos),
            -glms_vec3_dot(forward, cam->pos),
            1.0f
        }
    };

    return view;*/


    float pitch = deg_to_rad(cam->transform->euler_angles.x);
    float yaw = deg_to_rad(cam->transform->euler_angles.y);

    float cos_pitch = cosf(pitch);
    float sin_pitch = sinf(pitch);
    float cos_yaw = cosf(yaw);
    float sin_yaw = sinf(yaw);

    // Standard FPS forward vector (left-handed)
    vec3s forward = {cos_pitch * sin_yaw, sin_pitch, cos_pitch * cos_yaw};


    forward = glms_vec3_normalize(forward);


    // vec3s world_up = (vec3s){0.0f, 1.0f, 0.0f}; // GLM_YUP cast to vec3s
    vec4s pos = transform_get_world_position(cam->transform);
    vec3s target = glms_vec3_add(glms_vec4_copy3(pos)/*cam->transform->position*/, forward);
    return glms_lookat(glms_vec4_copy3(pos), target, GLMS_YUP);

    // vec3s target = glms_vec3_add(cam->transform->position/*cam->transform->position*/, forward);
    // return glms_lookat(cam->transform->position, target, GLMS_YUP);


}


mat4s camera_get_projection(Camera* cam, const float width, const float height)
{
    mat4s projection = glms_perspective(deg_to_rad(cam->fov), (float)(width / height), cam->znear, cam->zfar);
    projection.raw[1][1] *= -1.0f;
    return projection;
    // float fov = 1.5;
    // return mat4_orthographic(-10 * fov, 10 * fov, -10 * fov, 10 * fov, cam->znear, cam->zfar);
}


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








bool camera_mouse_movement_event(u16 code, void* sender, void* listener_inst, event_context context)
{
    if (code == EVENT_MOUSE_MOVED)
    {
        DEBUG("mouse moved");
        uint16_t x = context.data.u16[0];
        uint16_t y = context.data.u16[1];
        camera_process_mouse_movement(&camera_temp, x, y, true);
    }

    return false;
}

bool camera_mouse_movement_scroll_event(u16 code, void* sender, void* listener_inst, event_context context)
{
    if (code == EVENT_MOUSE_WHEEL)
    {
        DEBUG("mouse scrolled for camera");

        uint8_t y = context.data.u8[0];
        process_mouse_scroll(&camera_temp, y);
    }

    return false;
}

bool camera_keyboard_event(u16 code, void* sender, void* listener_inst, event_context context)
{
    if (code == EVENT_KEY_PRESSED)
    {

        uint16_t key_code = context.data.u16[0];
        float fake_delta = 1.0f;

        if (key_code == KEY_W)
        {
            camera_process_keyboard(&camera_temp, CAMERA_MOVEMENT_FORWARD, fake_delta); //TODO: false delta
            DEBUG("WWWWWWW");
        }
        if (key_code == KEY_S)
        {
            camera_process_keyboard(&camera_temp, CAMERA_MOVEMENT_BACKWARD, fake_delta); //TODO: false delta
        }
        if (key_code == KEY_A)
        {
            camera_process_keyboard(&camera_temp, CAMERA_MOVEMENT_LEFT, fake_delta); //TODO: false delta
        }
        if (key_code == KEY_D)
        {
            camera_process_keyboard(&camera_temp, CAMERA_MOVEMENT_RIGHT, fake_delta); //TODO: false delta
        }
    }

    return false;
}

*/
