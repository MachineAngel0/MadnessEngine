#ifndef VULKAN_LIGHTS_H
#define VULKAN_LIGHTS_H


Vulkan_Light_System* vulkan_light_system_init(Renderer* renderer);

void vulkan_light_system_update_upload_frame_dat(Renderer* renderer, Vulkan_Light_System* light_system, Render_Packet* render_packet,
                                                 Vulkan_Command_Buffer* command_buffer);


#endif //VULKAN_LIGHTS_H
