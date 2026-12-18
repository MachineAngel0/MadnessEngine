#include "madness_pulse_app.h"

#include "ability.h"
#include "madness_pulse_game.h"
#include "madness_txt.h"
#include "ui_madness.h"
#include "ui_insanity.h"
#include "ui_chaos.h"
#include "profiler.h"
#include "sprite_system.h"
#include "../app_types.h"
#include "clock.h"
#include "filesystem.h"
#include "../resource/asset_system.h"
#include "../platform/audio.h"
#include "../resource/mesh_system.h"
#include "../resource/particle_system.h"
#include "../resource/animation_system.h"
#include "job_system.h"
#include "scene.h"
#include "../resource/madness_shader_graph.h"


bool application_on_resized(const Event_Type code, String sender, String listener_inst, Event_Data context);
bool application_on_event(const Event_Type code, String sender, String listener_inst, const Event_Data context);


bool resource_convert_event(const Event_Type code, String sender, String listener_inst, Event_Data context);
bool texture_reload_event(const Event_Type code, String sender, String listener_inst, Event_Data context);


static Madness_Pulse_Application* app_internal;

bool madness_pulse_run(Madness_Pulse_Application* madness_pulse_app)
{
    app_internal = madness_pulse_app;
    Application_Core* application_core = &madness_pulse_app->application_core;
    Renderer_Plugin* renderer_plugin = &madness_pulse_app->renderer_plugin;


    print_toolchain();


    Platform_Window_Config platform_config;
    platform_config_use_defaults(&platform_config);
    platform_config.name = "Madness Engine Editor";


    u64 memory_request_size = GB(4);
    memory_system_init(&app_internal->application_core.memory_system, memory_request_size);
    INFO("APPLICATION MEMORY SUCCESSFULLY ALLOCATED")
    clock_init(&app_internal->application_core.clock);

    Madness_txt* madness_txt = madness_txt_init(&app_internal->application_core.memory_system);
    madness_txt_test_schema(madness_txt);


    //TODO: testing lexer/parser stuff
    //TODO: make sure the lexer free's its data
    // Reflection_System* reflection_system = reflection_system_init(&app_internal->application_core.memory_system);
    // reflection_game_data(reflection_system);


    Reflection_Registry* global_reflection_registry = reflection_registry_init(
        &app_internal->application_core.memory_system);
    //reflection runtimes
    generate_runtime_enums_madness_pulse_game(global_reflection_registry);
    generate_runtime_structs_madness_pulse_game(global_reflection_registry);

    // generate_runtime_enums_madness_pulse_game(global_reflection_registry);
    // generate_runtime_structs_madness_pulse_game(global_reflection_registry);

    generate_runtime_enums_resources(global_reflection_registry);
    generate_runtime_structs_resources(global_reflection_registry);
    generate_runtime_enums_material(global_reflection_registry);
    generate_runtime_structs_material(global_reflection_registry);
    generate_runtime_structs_material(global_reflection_registry);
    //
    reflection_registry_load_meta_data(global_reflection_registry, Reflection_Runtime_Meta_Data_File_Path);
    reflection_registry_runtime_load_data_from_txt(global_reflection_registry);
    //
    Reflection_Registry* material_reflection_registry = reflection_registry_init(
        &app_internal->application_core.memory_system);
    generate_runtime_enums_material(material_reflection_registry);
    generate_runtime_structs_material(material_reflection_registry);


    Heal_Component heal_comp_write = {
        .heal_amount = 10.8f,
        .heal_only_if_dead = false
    };
    reflection_registry_to_txt_format(global_reflection_registry, "Heal_Component", "1", &heal_comp_write,
                                      "../z_assets/abilities/abilities.yaml");
    Heal_Component heal_comp_read = {0};
    reflection_registry_read_from_txt_format(global_reflection_registry, "Heal_Component", "1", &heal_comp_read,
                                             "../z_assets/abilities/abilities.yaml");


    app_internal->application_core.is_running = true;

    // Initialize subsystems.
    application_core->event_system = event_init(&application_core->memory_system);
    application_core->input_system = input_init(&application_core->memory_system);

    job_system_init(&application_core->memory_system);

    //register events needed for this application
    event_register(EVENT_APP_QUIT, STRING("application"), application_on_event);
    event_register(EVENT_APP_RESIZE, STRING("application"), application_on_resized);
    event_register(EVENT_HOT_RELOAD_TEXTURE, STRING("asset system"), texture_reload_event);
    event_register(EVENT_RESOURCE_CONVERT, STRING("asset system"), resource_convert_event);

    // event_register(EVENT_HOT_RELOAD_TEXTURE, STRING("asset system"), );

    //start the platform
    if (!platform_startup(
        &application_core->plat_state,
        platform_config))
    {
        MASSERT_FALSE();
    }

    // Madness_Window main_window = {0};
    // if (!platform_create_window(&application_core->plat_state,
    //                             platform_config, &main_window))
    // {
    //     MASSERT_FALSE();
    // }


    //Renderer
    renderer_plugin->renderer = renderer_init(&application_core->plat_state,
                                              platform_config, &application_core->memory_system,
                                              application_core->input_system);
    //asset system
    application_core->asset_system = asset_system_init(&application_core->memory_system, global_reflection_registry,
                                                       material_reflection_registry);
    application_core->audio_system = audio_system_init(&application_core->memory_system,
                                                       application_core->asset_system);
    //UI
    insanity_ui_init(&application_core->memory_system, application_core->input_system,
                     application_core->asset_system);

    madness_ui_init(&application_core->memory_system,
                    application_core->input_system,
                    application_core->asset_system);

    chaos_ui_init(&application_core->memory_system,
                  application_core->input_system,
                  application_core->asset_system);

    Madness_Shader_Graph* shader_graph = madness_shader_graph_init(&application_core->memory_system);


    //NOTE: got moved into the renderer, so we could see renderpass textures
    // madness_imgui_init(&application_core->plat_state, renderer_plugin->renderer);

    Mesh_Handle mesh_handle_cube;
    Mesh_Handle mesh_handle_cube2;
    Mesh_Handle mesh_handle_floor;
    // asset_load_mesh_path(application_core->asset_system, "../z_assets_engine/mesh/cube_gltf/Cube.mmesh", &mesh_handle);
    // asset_load_mesh_path(application_core->asset_system, "../z_assets_engine/mesh/damaged_helmet_gltf/DamagedHelmet.mmesh", &mesh_handle);
    // asset_load_mesh_path(application_core->asset_system, "../z_assets_engine/mesh/floor_test/floor_test.mmesh",
    // &mesh_handle);

    asset_load_mesh_path(application_core->asset_system, "../z_assets_engine/mesh/cube_gltf/Cube.mmesh",
                         &mesh_handle_cube);
    asset_load_mesh_path(application_core->asset_system, "../z_assets_engine/mesh/cube_gltf/Cube.mmesh",
                         &mesh_handle_cube2);
    asset_load_mesh_path(application_core->asset_system, "../z_assets_engine/mesh/floor_test/floor_test.mmesh",
                         &mesh_handle_floor);


    Skinned_Mesh_Handle sk_mesh_handle;
    asset_load_skmesh_path(application_core->asset_system, "../z_assets_engine/skinned_mesh/CesiumMan/CesiumMan.mskin",
                           &sk_mesh_handle);

    // Skinned_Mesh_Handle mesh_handle_mc;
    // asset_load_skmesh_path(application_core->asset_system, "../z_assets_engine/skinned_mesh/MC/MC4.2_6.mskin",
    //                        &mesh_handle_mc);

    // asset_load_mesh_path(application_core->asset_system, "../z_assets_engine/mesh/FlightHelmet_gltf/FlightHelmet.mmesh", &mesh_handle);
    // asset_load_mesh_path(application_core->asset_system,
    // "../z_assets_engine/mesh/blender_test_scene/Test_Scene_For_Engine.mmesh",
    // &mesh_handle);


    // Skinned_Mesh_Handle skinned_handle;
    // asset_load_skmesh(
    //     application_core->asset_system,
    //     "../z_assets_engine/skinned_mesh/CesiumMan/CesiumMan.mskin", &skinned_handle);
    //
    // Skinned_Mesh_Handle mc_skinned_handle;
    // asset_load_skmesh(application_core->asset_system, "../z_assets_engine/skinned_mesh/MC/MC4.2_6.mskin",
    //                   &mc_skinned_handle);

    /*asset_load_texture_path(application_core->asset_system, "../z_assets_engine/test_particle.mtex");


    /*asset_converter_gltf_mesh(application_core->asset_system, "../z_assets/models/FlightHelmet_gltf/FlightHelmet.gltf");
    asset_load_mesh_path(application_core->asset_system, "../z_assets_engine/mesh/FlightHelmet.mmesh");*/

    /*

    asset_converter_gltf_mesh(application_core->asset_system, "../z_assets/models/MC_Test/MC4.2_6.gltf");
    Madness_SkMesh_Handle handle3 ={0};
    asset_load_skmesh_path(application_core->asset_system, "../z_assets_engine/skinned_mesh/MC4.2_6.mskin", &handle3);*/

    // mesh_load_gltf(application_core->asset_system, "../z_assets/models/cube_gltf/Cube.gltf");
    // mesh_load_gltf(application_core->asset_system, "../z_assets/models/FlightHelmet_gltf/FlightHelmet.gltf");
    // mesh_load_gltf(application_core->asset_system, "../z_assets/models/CesiumMan/CesiumMan.gltf");
    // TODO: test the mc after cesium man is working k
    // mesh_load_gltf(application_core->asset_system, "../z_assets/models/MC/MC4.2_6.gltf");*/


    Madness_Pulse_Game* madness_pulse_game = madness_pulse_game_init(&application_core->memory_system,
                                                                     application_core->input_system,
                                                                     application_core->asset_system);

    Editor* editor = editor_init(&application_core->memory_system, renderer_plugin->renderer, madness_pulse_game,
                                 application_core->asset_system,
                                 &application_core->clock, global_reflection_registry, madness_txt, shader_graph);


    filewatcher_init(&application_core->memory_system);
    filewatcher_directory_register("../z_assets/");

    //MAIN LOOP

    clock_start(&application_core->clock);

    typedef enum DEBUG_APP_STATE
    {
        DEBUG_APP_STATE_GAME,
        DEBUG_APP_STATE_EDITOR,
        DEBUG_APP_STATE_MAX,
    } DEBUG_APP_STATE;

    DEBUG_APP_STATE debug_game_mode = DEBUG_APP_STATE_EDITOR;


    while (application_core->is_running)
    {
        clock_update_frame_start(&application_core->clock);
        PROFILE_FRAME();


        // clock_print_info(&application_core->clock);

        input_update();
        platform_pump_messages(&application_core->plat_state);

        //vulkan will crash if you minimize the window
        if (application_core->is_suspended)
        {
            continue;
        }
        /*
        sprite_system_begin(application_core->asset_system->sprite_system,
                            renderer_plugin->renderer->context.framebuffer_width_new,
                            renderer_plugin->renderer->context.framebuffer_height_new);
                            */

        // job_system_test();

        sprite_system_begin(application_core->asset_system->sprite_system);

        madness_ui_begin(renderer_plugin->renderer->framebuffer_width_new,
                         renderer_plugin->renderer->framebuffer_height_new);
        insanity_ui_begin(renderer_plugin->renderer->framebuffer_width_new,
                          renderer_plugin->renderer->framebuffer_height_new);
        chaos_ui_begin(renderer_plugin->renderer->framebuffer_width_new,
                       renderer_plugin->renderer->framebuffer_height_new);

        //imgui
        madness_imgui_frame_start();

        //game and editor switch between
        if (input_key_released_unique(KEY_TAB))
        {
            debug_game_mode = (debug_game_mode + 1) % (DEBUG_APP_STATE_MAX);
        }
        switch (debug_game_mode)
        {
        case DEBUG_APP_STATE_GAME:
            //TEMP:
            madness_pulse_game_update(madness_pulse_game, application_core->clock.delta_time);
            scene_set_main_camera(application_core->asset_system->scene, madness_pulse_game->current_camera_view);
            break;
        case DEBUG_APP_STATE_EDITOR:
            //TEMP:
            scene_set_main_camera(application_core->asset_system->scene, editor->editor_camera);

            editor_update(editor);
            filewatcher_update(&application_core->clock);
            break;
        case DEBUG_APP_STATE_MAX:
            FATAL("DEBUG GAME STATE should not be here");
            break;
        }

        debug_simulation_update(application_core->asset_system);


        // animation_update_single_test(application_core->resource_system->mesh_system,
        //                              application_core->clock.delta_time,
        //                              application_core->resource_system->frame_allocator);

        animation_system_update(application_core->asset_system->animation_system,
                                application_core->clock.delta_time);

        particle_system_update(application_core->asset_system->particle_system,
                               application_core->clock.delta_time);

        // sprite_renderer_draw(renderer, sprite_backend, command_buffer);

        transform_system_update(&application_core->asset_system->transform_system);
        scene_update(application_core->asset_system->scene, application_core->clock.delta_time);

        camera_system_update(&application_core->asset_system->camera_system, application_core->clock.delta_time);

        madness_ui_end();


        //render packets
        asset_system_generate_render_packet(application_core->asset_system);

        application_core->asset_system->render_packet->ui_data_packet.insanity_ui_render_packet = insanity_ui_end();
        application_core->asset_system->render_packet->ui_data_packet.madness_ui_render_packet =
            madness_ui_get_ui_render_data();

        application_core->asset_system->render_packet->chaos_ui_render_packet = chaos_ui_end();


        //TODO:
        // application_core->resource_system->render_packet->ui_data_packet.insanity_ui_render_packet =
        // insanity_get_render_data();

        //render
        renderer_update(renderer_plugin->renderer,
                        application_core->clock.delta_time, application_core->asset_system->render_packet);


        clock_update_frame_end(&application_core->clock);
    }


    /***SHUTDOWN***/
    //NOTE: (go in reverse order)

    //look at memory before shutdown


    filewatcher_deinit();

    editor_shutdown(editor);
    madness_pulse_game_shutdown(madness_pulse_game, &application_core->memory_system);


    madness_imgui_shutdown();
    madness_ui_shutdown();

    renderer_shutdown(renderer_plugin->renderer);


    //shutdown subsystems
    audio_system_shutdown();

    asset_system_shutdown(application_core->asset_system, &application_core->memory_system);

    input_shutdown();
    event_shutdown(&application_core->memory_system);


    memory_system_shutdown(&application_core->memory_system);

    return true;
}

bool application_on_event(const Event_Type code, String sender, String listener_inst, const Event_Data context)
{
    switch (code)
    {
    case EVENT_APP_QUIT:
        INFO("EVENT_APP_QUIT: SHUTTING DOWN APP")
        app_internal->application_core.is_running = false;
        return true;
    }
    return false;
}

bool application_on_resized(const Event_Type code, String sender, String listener_inst, const Event_Data context)
{
    if (code == EVENT_APP_RESIZE)
    {
        u16 width = context.data.event_data_window_resize.width;
        u16 height = context.data.event_data_window_resize.height;
        // Check if different. If so, trigger a resize event.


        if (width != app_internal->application_core.width || height != app_internal->application_core.height)
        {
            app_internal->application_core.width = width;
            app_internal->application_core.height = height;

            DEBUG("Window resize: %i, %i", width, height);

            // Handle minimization
            if (width == 0 || height == 0)
            {
                INFO("Window minimized, suspending application.");
                app_internal->application_core.is_suspended = true;
                return true;
            }
            else
            {
                if (app_internal->application_core.is_suspended)
                {
                    INFO("Window restored, resuming application.");
                    app_internal->application_core.is_suspended = false;
                }

                renderer_on_resize(app_internal->renderer_plugin.renderer, width, height);
            }
        }
    }

    // Event purposely not handled to allow other listeners to get this.
    return false;
}

bool resource_convert_event(const Event_Type code, String sender, String listener_inst, Event_Data context)
{
    if (code != EVENT_RESOURCE_CONVERT)
    {
        MASSERT_FALSE();
    }

    INFO("filewatcher asset to convert %s", context.data.event_data_resource_convert.path);
    asset_converter_file_path(app_internal->application_core.asset_system,
                              context.data.event_data_resource_convert.path, NULL);
    return false;
}

bool texture_reload_event(const Event_Type code, String sender, String listener_inst, Event_Data context)
{
    if (code != EVENT_HOT_RELOAD_TEXTURE)
    {
        MASSERT_FALSE();
    }
    INFO("texture to hot reload %s", context.data.event_data_reload_texture.path);
    texture_reload(app_internal->application_core.asset_system,
                   app_internal->application_core.asset_system->texture_system,
                   context.data.event_data_reload_texture.path);

    return false;
}
