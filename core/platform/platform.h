#ifndef PLATFORM_H
#define PLATFORM_H


#include "vk_device.h"

typedef struct Platform_Config
{
    // Window starting position x axis, if applicable.
    s16 start_pos_x;

    // Window starting position y axis, if applicable.
    s16 start_pos_y;

    // Window starting width, if applicable.
    s16 start_width;

    // Window starting height, if applicable.
    s16 start_height;

    // The application name used in windowing, if applicable.
    char* name;
} Platform_Window_Config;

void platform_config_use_defaults(Platform_Window_Config* config)
{
    config->start_pos_x = 100;
    config->start_pos_y = 100;
    // config->start_width = 1280;
    // config->start_height = 720;

    config->start_width = 1920;
    config->start_height = 1080;

    config->name = "Madness Engine";
}


typedef struct Platform_State
{
    void* internal_state;
    // Input_System* input_system; //ref
    // Event_System* event_system; //ref
} Platform_State;

#define MAX_MADNESS_WINDOW_COUNT 4

typedef struct Madness_Window
{
    u32 handle;
} Madness_Window;


bool platform_startup(
    Platform_State* plat_state,
    Platform_Window_Config platform_config);



void platform_shutdown(Platform_State* plat_state);


bool platform_pump_messages(Platform_State* plat_state);

//imgui
bool platform_init_imgui(Platform_State* plat_state);


//windowing
bool platform_create_window(Platform_State* platform_state, Platform_Window_Config window_config,
                            Madness_Window* out_window_handle);

void platform_get_window_size(Platform_State* platform_state, s32* width, s32* height);
void platform_get_window_pos(Platform_State* platform_state, s32* x, s32* y);

void platform_set_window_pos(Platform_State* platform_state, s32 x, s32 y);
void platform_set_windows_size(Platform_State* platform_state, int width, int height);
//TODO: fullscreen support

void platform_set_cursor_pos(Platform_State* platform_state, int x, int y);
void platform_get_absolute_cursor_pos(Platform_State* platform_state, int* out_x, int* out_y);
void platform_get_window_cursor_pos(Platform_State* platform_state, int* out_x, int* out_y);


//AUDIO
bool platform_audio_init(Platform_State* plat_state, int32_t buffer_size, int32_t samples_per_second);

bool platform_audio_shutdown(Platform_State* plat_state);

//MEMORY


//NOTE: the user has to manage where the page boundaries are and how large the commit size if according to the page size
u64 platform_query_page_size(void);
void* platform_virtual_allocate_reserve(u64 reserve_size);
void* platform_virtual_allocate_commit(void* committed_page_boundary, u64 commit_size);
void platform_virtual_allocate_release(void* base_memory, u64 reserve_size);


void* platform_allocate(u64 size, bool aligned);

void platform_free(void* block);

void* platform_zero_memory(void* block, u64 size);

void* platform_copy_memory(void* dest, const void* source, u64 size);

void* platform_set_memory(void* dest, s32 value, u64 size);

//TIME
f64 platform_get_absolute_time(void);

// Sleep on the thread for the provided ms. This blocks the main thread.
// Should only be used for giving time back to the OS for unused update power.
// Therefore it is not exported.
void platform_sleep(u64 ms);

typedef struct DLL_HANDLE
{
    uint64_t handle;
    const char* file_name;
} DLL_HANDLE;


//DLL
char* platform_get_dynamic_library_extension(void);
char* platform_get_static_library_extension(void);

DLL_HANDLE platform_load_dynamic_library(const char* file_name);
bool platform_unload_dynamic_library(DLL_HANDLE handle);
bool platform_load_dynamic_library_from_handle(DLL_HANDLE handle, const char* file_name);
bool platform_reload_dynamic_library(DLL_HANDLE handle);

//has to get cast into the function pointer
void* platform_get_function_address(DLL_HANDLE handle, const char* function_name);

//FILE SYSTEM
File_Watch_Handle platform_register_file_watch(const char* file_name); // registers a file to be watched
// bool platform_unregister_file_watch(File_Handle file_handle); // remove from the list

bool platform_has_filed_changed(File_Watch_Handle file_watch_handle); // checks if that file has been changed

File_Watch_Handle platform_register_directory_watch(const char* directory_name);
bool platform_has_directory_changed(File_Watch_Handle directory_watch_handle);


bool platform_open_file_dialogue(char* out_path, char* start_file_absolute_path);


bool platform_is_directory_empty(const char* directory_path);
bool platform_get_assets_from_directory(const char* directory_path, Asset_List_Scan* asset_list_scan);

//FILE WATCHER 2

bool platform_register_directory2(Madness_File_Watcher* madness_file_watcher, Madness_Registered_Directory* registered_directory);
void platform_file_watcher_poll_events(Madness_File_Watcher* madness_fw, Clock* clock);


//FILE SYSTEM
bool platform_file_open(Madness_File_Platform* file, const char* path, File_Modes file_modes, Allocator* allocator);
bool platform_file_close(Madness_File_Platform* file);
bool platform_file_read(Madness_File_Platform* file);
bool platform_file_write(Madness_File_Platform* file);
//FILE SYSTEM - ASYNC
// bool platform_file_read_async();
// bool platform_file_write_async();

bool platform_file_copy(const char* source_file, char* destination_file);

bool platform_create_file(const char* file_path);
bool platform_create_directory(const char* directory_path);
bool platform_does_file_exist(const char* file_path);
bool platform_does_directory_exist(const char* path);


// RENDERER
void platform_get_vulkan_extension_names(const char*** extension_name_array);

bool platform_create_vulkan_surface(Platform_State* plat_state, Renderer* renderer);


typedef enum Platform_Cursor_Type
{
    Platform_Cursor_Type_Default,
    Platform_Cursor_Type_Resize,
    Platform_Cursor_Type_Move,
} Platform_Cursor_Type;

void platform_set_cursor_type(Platform_Cursor_Type cursor_type);


void platform_copy_to_clipboard(const char* c_string);


// UUID
void platform_generate_uuid(u64* high, u64* low);


//URL
bool platform_open_url(const char* url);
//platform_open_url("www.google.com"); // just for testing


void platform_error_message(const char* error_message);


#endif //PLATFORM_H
