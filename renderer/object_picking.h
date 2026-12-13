#ifndef OBJECT_PICKING_H
#define OBJECT_PICKING_H

#include "vulkan_struct_types.h"


//render our scene to a depth texture and color texture using a custom shader that takes ids and makes them into colors
//we read back the texture data from the gpu to the cpu, and get back the id of the picked item


typedef struct Picking_Request
{
    u64 timeline_semaphore_value;
} Picking_Request;

typedef struct Object_Picking_System
{
    Vulkan_Texture color_render_target;
    Vulkan_Texture depth_render_target;


    Vulkan_Buffer readback_buffer;

    u32 picked_object_id;
} Object_Picking_System;


typedef struct PC_Object_Picking
{
    bool nothing;
} PC_Object_Picking;

void object_picking_system_init(Renderer* renderer)
{



}


void object_picking_system_update(Renderer* renderer, Vulkan_Command_Buffer* command_buffer)
{

    //TODO: resize the buffers when the screen changes
    // ignore input when mouse position is outside the screen window
    // we dont want the object picking to happen if we are over a ui

    // bool imgui_captures_mouse = ImGui::GetIO().WantCaptureMouse;
    // if (mouse_clicked && !imgui_captures_mouse)
    // {
        // renderer_request_pick(renderer, mouse_x, mouse_y);
    // }


    //no need to anything if we dont have a mouse release
    if (!input_was_mouse_button_released(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    // input_get_mouse_pos(&->mouse_pos_x, &->mouse_pos_y);



}


#endif //OBJECT_PICKING_H
