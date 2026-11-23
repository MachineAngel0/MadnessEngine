#include "platform.h"

// Windows platform layer.
#if MPLATFORM_WINDOWS

#include "logger.h"


// #define GLFW_EXPOSE_NATIVE_WIN32
// #include <GLFW/glfw3.h>
// #include <GLFW/glfw3native.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>  // param input extraction
#include <timeapi.h>
#include <stdlib.h>
#include <mmsystem.h>
#include <shellapi.h> // for urls
#include <commdlg.h> // file picker
#include <bcrypt.h> // uuids

//renderer
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_win32.h>

#include "profiler.h"
#include "vk_device.h"

//imgui
#include "dcimgui_impl_win32.h"


typedef struct Windows_Internal_State
{
    HINSTANCE h_instance;
    HWND hwnd;


    HWND window_handles[MAX_MADNESS_WINDOW_COUNT];
    bool in_use[MAX_MADNESS_WINDOW_COUNT];
    u8 window_count;


    VkSurfaceKHR surface;
} Windows_Internal_State;

// Clock
static f64 clock_frequency;
static LARGE_INTEGER start_time;

#define MADNESS_WINDOW_CLASS_NAME "madness_window_class"

LRESULT CALLBACK win32_process_message(HWND hwnd, u32 msg, WPARAM w_param, LPARAM l_param);

bool platform_startup(
    Platform_State* plat_state,
    Platform_Window_Config platform_config)
{
    plat_state->internal_state = malloc(sizeof(Windows_Internal_State));
    Windows_Internal_State* state = (Windows_Internal_State*)plat_state->internal_state;

    state->window_count = 0;

    state->h_instance = GetModuleHandleA(0);

    // Setup and register window class.
    HICON icon = LoadIcon(state->h_instance, IDI_APPLICATION);
    WNDCLASSA wc;
    memset(&wc, 0, sizeof(wc));
    wc.style = CS_DBLCLKS; // Get double-clicks
    wc.lpfnWndProc = win32_process_message;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = state->h_instance;
    wc.hIcon = icon;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW); // NULL; // Manage the cursor manually
    wc.hbrBackground = NULL; // Transparent
    wc.lpszClassName = MADNESS_WINDOW_CLASS_NAME;

    if (!RegisterClassA(&wc))
    {
        MessageBoxA(0, "Window registration failed", "Error", MB_ICONEXCLAMATION | MB_OK);
        return false;
    }

    // Create window
    u32 client_x = platform_config.start_pos_x;
    u32 client_y = platform_config.start_pos_y;
    u32 client_width = platform_config.start_width;
    u32 client_height = platform_config.start_height;

    u32 window_x = client_x;
    u32 window_y = client_y;
    u32 window_width = client_width;
    u32 window_height = client_height;

    u32 window_style = WS_OVERLAPPED | WS_SYSMENU | WS_CAPTION;
    u32 window_ex_style = WS_EX_APPWINDOW;

    window_style |= WS_MAXIMIZEBOX;
    window_style |= WS_MINIMIZEBOX;
    window_style |= WS_THICKFRAME;

    // Obtain the size of the border.
    RECT border_rect = {0, 0, 0, 0};
    AdjustWindowRectEx(&border_rect, window_style, 0, window_ex_style);

    // In this case, the border rectangle is negative.
    window_x += border_rect.left;
    window_y += border_rect.top;

    // Grow by the size of the OS border.
    window_width += border_rect.right - border_rect.left;
    window_height += border_rect.bottom - border_rect.top;

    HWND handle = CreateWindowExA(
        window_ex_style, MADNESS_WINDOW_CLASS_NAME, platform_config.name,
        window_style, window_x, window_y, window_width, window_height,
        0, 0, state->h_instance, plat_state);

    if (handle == 0)
    {
        MessageBoxA(NULL, "Window creation failed!", "Error!", MB_ICONEXCLAMATION | MB_OK);

        FATAL("Window creation failed!");
        return false;
    }
    else
    {
        state->hwnd = handle;
    }

    // Show the window
    b32 should_activate = 1; // TODO: if the window should not accept input, this should be false.
    s32 show_window_command_flags = should_activate ? SW_SHOW : SW_SHOWNOACTIVATE;
    // If initially minimized, use SW_MINIMIZE : SW_SHOWMINNOACTIVE;
    // If initially maximized, use SW_SHOWMAXIMIZED : SW_MAXIMIZE
    ShowWindow(state->hwnd, show_window_command_flags);


    //set this so that ms sleep is much more accurate
    timeBeginPeriod(1); // Set system timer resolution to 1 ms

    // Clock setup
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    clock_frequency = 1.0 / (f64)frequency.QuadPart;
    QueryPerformanceCounter(&start_time);

    return true;
}

void platform_shutdown(Platform_State* plat_state)
{
    // Simply cold-cast to the known type.
    Windows_Internal_State* state = (Windows_Internal_State*)plat_state->internal_state;
    timeEndPeriod(1);; // Set system timer resolution to 1 ms

    if (state->hwnd)
    {
        DestroyWindow(state->hwnd);
        state->hwnd = 0;
    }
}

bool platform_pump_messages(Platform_State* plat_state)
{
    PROFILE_ZONE(WIN32_PLATFORM);


    MSG message;
    while (PeekMessageA(&message, NULL, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }

    PROFILE_ZONE_END(WIN32_PLATFORM);

    return true;
}


bool platform_create_window(Platform_State* platform_state, Platform_Window_Config window_config,
                            Madness_Window* out_window_handle)
{
    Windows_Internal_State* state = (Windows_Internal_State*)platform_state->internal_state;

    if (state->window_count >= MAX_MADNESS_WINDOW_COUNT)
    {
        return false;
    }


    // Create window
    u32 client_x = window_config.start_pos_x;
    u32 client_y = window_config.start_pos_y;
    u32 client_width = window_config.start_width;
    u32 client_height = window_config.start_height;

    u32 window_x = client_x;
    u32 window_y = client_y;
    u32 window_width = client_width;
    u32 window_height = client_height;

    u32 window_style = WS_OVERLAPPED | WS_SYSMENU | WS_CAPTION;
    u32 window_ex_style = WS_EX_APPWINDOW;

    window_style |= WS_MAXIMIZEBOX;
    window_style |= WS_MINIMIZEBOX;
    window_style |= WS_THICKFRAME;

    // Obtain the size of the border.
    RECT border_rect = {0, 0, 0, 0};
    AdjustWindowRectEx(&border_rect, window_style, 0, window_ex_style);

    // In this case, the border rectangle is negative.
    window_x += border_rect.left;
    window_y += border_rect.top;

    // Grow by the size of the OS border.
    window_width += border_rect.right - border_rect.left;
    window_height += border_rect.bottom - border_rect.top;

    HWND handle = CreateWindowExA(
        window_ex_style, MADNESS_WINDOW_CLASS_NAME, window_config.name,
        window_style, window_x, window_y, window_width, window_height,
        0, 0, state->h_instance, state);

    if (handle == 0)
    {
        MessageBoxA(NULL, "Window creation failed!", "Error!", MB_ICONEXCLAMATION | MB_OK);

        FATAL("Window creation failed!");
        *out_window_handle = (Madness_Window){0};
        return false;
    }

    //successful creation
    state->window_handles[state->window_count] = handle;
    state->in_use[state->window_count] = true;
    state->hwnd = handle;
    *out_window_handle = (Madness_Window){state->window_count};
    state->window_count++;

    // Show the window
    b32 should_activate = 1; // TODO: if the window should not accept input, this should be false.
    s32 show_window_command_flags = should_activate ? SW_SHOW : SW_SHOWNOACTIVATE;
    // If initially minimized, use SW_MINIMIZE : SW_SHOWMINNOACTIVE;
    // If initially maximized, use SW_SHOWMAXIMIZED : SW_MAXIMIZE
    ShowWindow(state->hwnd, show_window_command_flags);

    return true;
}


//TODO: remove
/*void* platform_reserve_memory(u64 size, bool aligned)
{
    // 1. Declare the SYSTEM_INFO structure
    SYSTEM_INFO si;

    // 2. Call the Win32 API to populate the structure
    GetSystemInfo(&si);

    // 3. Extract and print the page size (typically 4096 bytes)
    printf("The architecture memory page size is: %u bytes\n", si.dwPageSize);

    // Note: dwAllocationGranularity represents the granularity for virtual memory allocations
    printf("The virtual memory allocation granularity is: %u bytes\n", si.dwAllocationGranularity);

    return VirtualAlloc(0, size, MEM_RESERVE, PAGE_READWRITE);
}*/

u64 platform_query_page_size(void)
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwPageSize;
}

void* platform_virtual_allocate_reserve(u64 reserve_size)
{
    return VirtualAlloc(NULL, reserve_size, MEM_RESERVE, PAGE_NOACCESS);
}

void* platform_virtual_allocate_commit(void* committed_page_boundary, u64 commit_size)
{
    //it is possible for committed_page_boundary, if it's a first time commit
    return VirtualAlloc(committed_page_boundary, commit_size, MEM_COMMIT, PAGE_READWRITE);
}

void platform_virtual_allocate_release(void* base_memory, u64 reserve_size)
{
    MASSERT(base_memory);
    VirtualFree(base_memory, 0, MEM_RELEASE);
}

void* platform_allocate(u64 size, bool aligned)
{
    return VirtualAlloc(0, size, MEM_COMMIT, PAGE_READWRITE);
    // return malloc(size);
}

void platform_free(void* block)
{
    //spec states size has to be 0 if type is mem_release
    VirtualFree(block, 0, MEM_RELEASE);
}

void* platform_zero_memory(void* block, u64 size)
{
    return memset(block, 0, size);
}

void* platform_copy_memory(void* dest, const void* source, u64 size)
{
    return memcpy(dest, source, size);
}

void* platform_set_memory(void* dest, s32 value, u64 size)
{
    return memset(dest, value, size);
}


f64 platform_get_absolute_time(void)
{
    LARGE_INTEGER now_time;
    QueryPerformanceCounter(&now_time);
    return (f64)now_time.QuadPart * clock_frequency;
}

void platform_sleep(u64 ms)
{
    Sleep(ms);
}


static int imgui_win32_create_vk_surface(
    ImGuiViewport* viewport,
    ImU64 vk_instance,
    const void* vk_allocator,
    ImU64* out_vk_surface)
{
    VkWin32SurfaceCreateInfoKHR create_info = {0};
    create_info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
    create_info.hwnd = (HWND)viewport->PlatformHandleRaw;
    create_info.hinstance = GetModuleHandleW(NULL);

    VkSurfaceKHR surface = VK_NULL_HANDLE;

    VkResult result = vkCreateWin32SurfaceKHR(
        (VkInstance)(uintptr_t)vk_instance,
        &create_info,
        (const VkAllocationCallbacks*)vk_allocator,
        &surface
    );

    *out_vk_surface = (ImU64)(uintptr_t)surface;

    return (int)result;
}

bool platform_init_imgui(Platform_State* plat_state)
{
    //TODO: move to the platform layer
    ImGuiPlatformIO* platform_io = ImGui_GetPlatformIO();
    platform_io->Platform_CreateVkSurface = imgui_win32_create_vk_surface; // this is a function pointer

    Windows_Internal_State* state = (Windows_Internal_State*)plat_state->internal_state;
    if (!cImGui_ImplWin32_Init(state->hwnd))
    {
        MASSERT_FALSE()
        return false;
    }
    return true;
}


LRESULT CALLBACK win32_process_message(HWND hwnd, u32 msg, WPARAM w_param, LPARAM l_param)
{
    //all this code before actually processing the message is to make sure the input system is getting any inputs
    Platform_State* plat_state = 0;
    if (msg == WM_NCCREATE)
    {
        CREATESTRUCTA* create = (CREATESTRUCTA*)l_param;
        plat_state = (Platform_State*)create->lpCreateParams;
        SetWindowLongPtrA(hwnd, GWLP_USERDATA, (LONG_PTR)plat_state);
    }
    else
    {
        plat_state = (Platform_State*)GetWindowLongPtrA(hwnd, GWLP_USERDATA);
    }

    if (!plat_state)
    {
        WARN("win32_process_message: INVALID PLATFORM STATE")
        // return DefWindowProcA(hwnd, msg, w_param, l_param);
    }


    // Forward messages to ImGui even for windows without Platform_State.
    bool imgui_handled = cImGui_ImplWin32_WndProcHandler(
        hwnd, msg, w_param, l_param);

    if (!plat_state)
    {
        if (imgui_handled)
            // return 1;

            return DefWindowProcA(hwnd, msg, w_param, l_param);
    }


    switch (msg)
    {
    case WM_ERASEBKGND:
        // Notify the OS that erasing will be handled by the application to prevent flicker.
        return 1;
    case WM_CLOSE:
        Event_Data data = {};
        event_fire(EVENT_APP_QUIT, STRING("win32 platform"), data);
        return true;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_SIZE:
        {
            RECT r;
            GetClientRect(hwnd, &r);
            u32 width = r.right - r.left;
            u32 height = r.bottom - r.top;
            // Fire the event. The application layer should pick this up, but not handle it
            // as it shouldn't be visible to other parts of the application.
            Event_Data context;
            context.data.event_data_window_resize.width = (u16)width;
            context.data.event_data_window_resize.height = (u16)height;
            event_fire(EVENT_APP_RESIZE, STRING("win32 platform"), context);
        }
        break;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
    case WM_KEYUP:
    case WM_SYSKEYUP:
        {
            // Key pressed/released
            bool pressed = (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN);
            keys key = (u16)w_param;

            // Check for extended scan code.
            bool is_extended = (HIWORD(l_param) & KF_EXTENDED) == KF_EXTENDED;


            //if alt
            if (w_param == VK_MENU)
            {
                //check if left or right alt key
                key = is_extended ? KEY_RALT : KEY_LALT;
            }
            //shift key
            else if (w_param == VK_SHIFT)
            {
                u32 left_shift = MapVirtualKey(VK_LSHIFT, MAPVK_VK_TO_VSC);
                u32 scancode = ((l_param & (0xFF << 16)) >> 16);
                key = scancode == left_shift ? KEY_LSHIFT : KEY_RSHIFT;
            }
            //control key
            else if (w_param == VK_CONTROL)
            {
                key = is_extended ? KEY_RCONTROL : KEY_LCONTROL;
            }

            // HACK: This is gross windows keybind crap.
            // if (key == VK_OEM_1) {
            //     key = KEY_SEMICOLON;
            // }

            input_process_key(key, pressed);
        }
        // Return 0 to prevent default window behaviour for some keypresses, such as alt.
        return 0;
    case WM_MOUSEMOVE:
        {
            // Mouse move
            s32 x_position = GET_X_LPARAM(l_param);
            s32 y_position = GET_Y_LPARAM(l_param);

            input_process_mouse_move(x_position, y_position);
        }
        break;
    case WM_MOUSEWHEEL:
        {
            s32 z_delta = GET_WHEEL_DELTA_WPARAM(w_param);
            if (z_delta != 0)
            {
                // Flatten the input to an OS-independent (-1, 1)
                z_delta = (z_delta < 0) ? -1 : 1;
                input_process_mouse_wheel(z_delta);
            }
        }
        break;
    case WM_LBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_MBUTTONUP:
    case WM_RBUTTONUP:
        {
            bool pressed = msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN || msg == WM_MBUTTONDOWN;
            mouse_buttons mouse_button = MOUSE_BUTTON_MAX_BUTTONS;
            switch (msg)
            {
            case WM_LBUTTONUP:
            case WM_LBUTTONDOWN:
                mouse_button = MOUSE_BUTTON_LEFT;
                break;
            case WM_RBUTTONUP:
            case WM_RBUTTONDOWN:
                mouse_button = MOUSE_BUTTON_RIGHT;
                break;
            case WM_MBUTTONUP:
            case WM_MBUTTONDOWN:
                mouse_button = MOUSE_BUTTON_MIDDLE;
                break;
            default: break;
            }

            if (mouse_button != MOUSE_BUTTON_MAX_BUTTONS)
            {
                input_process_mouse_button(mouse_button, pressed);
            }
            break;
        }


        break;
    }


    return DefWindowProcA(hwnd, msg, w_param, l_param);
}


typedef struct windows_file_handle
{
    HMODULE dll_handle;
} windows_file_handle;

static windows_file_handle file_handles[100];
static u32 file_handle_count = 1;

char* platform_get_dynamic_library_extension(void)
{
    return ".dll";
}

char* platform_get_static_library_extension(void)
{
    return ".lib";
}


DLL_HANDLE platform_load_dynamic_library(const char* file_name)
{
    //its assumed the file does not have an extension name

    DLL_HANDLE out_handle = {file_handle_count, file_name};

    //probably gonna have to have some sort of internal index for this
    windows_file_handle* file_info = &file_handles[file_handle_count];
    file_handle_count++;
    if (file_info->dll_handle)
    {
        if (FreeLibrary(file_info->dll_handle) == 0)
        {
            WARN("FAILED TO UNLOAD DLL\n")
            WARN("%d", GetLastError());
        }
    }


    const char* dll_extension_name = platform_get_dynamic_library_extension();

    const char* intermediate_temp_name = c_string_concat(file_name, "_TEMP", NULL);

    const char* final_file_name = c_string_concat(file_name, dll_extension_name, NULL);
    const char* temp_dll_name = c_string_concat(intermediate_temp_name, dll_extension_name, NULL);


    if (!CopyFileA(final_file_name, temp_dll_name, 0))
    {
        DWORD code = GetLastError();
        WARN("FAILED TO COPY DLL from %s to %s. Error: %d", final_file_name, temp_dll_name, GetLastError());
        if (code == 32)
        {
            platform_sleep(100);
            platform_load_dynamic_library(file_name);
        }
    }

    file_info->dll_handle = LoadLibraryA(temp_dll_name);
    if (!file_info->dll_handle)
    {
        FATAL("FAILED TO LOAD DLL: %s. Error: %d", temp_dll_name, GetLastError());
        out_handle.handle = 0;
    }
    return out_handle;
}

bool platform_unload_dynamic_library(DLL_HANDLE handle)
{
    windows_file_handle* file = &file_handles[handle.handle];
    if (file->dll_handle)
    {
        if (FreeLibrary(file->dll_handle) == 0)
        {
            WARN("FAILED TO UNLOAD DLL\n")
            WARN("%d", GetLastError());
            platform_unload_dynamic_library(handle);
            return false;
        }
    }
    return true;
}

bool platform_load_dynamic_library_from_handle(DLL_HANDLE handle, const char* file_name)
{
    //its assumed the file does not have an extension name


    //probably gonna have to have some sort of internal index for this
    windows_file_handle* file_info = &file_handles[handle.handle];
    if (file_info->dll_handle)
    {
        if (FreeLibrary(file_info->dll_handle) == 0)
        {
            WARN("FAILED TO UNLOAD DLL\n")
            WARN("%d", GetLastError());
        }
    }


    const char* dll_extension_name = platform_get_dynamic_library_extension();

    const char* intermediate_temp_name = c_string_concat(file_name, "_TEMP", NULL);

    const char* final_file_name = c_string_concat(file_name, dll_extension_name, NULL);
    const char* temp_dll_name = c_string_concat(intermediate_temp_name, dll_extension_name, NULL);


    if (!CopyFile(final_file_name, temp_dll_name, 0))
    {
        DWORD code = GetLastError();
        WARN("FAILED TO COPY DLL from %s to %s. Error: %d", final_file_name, temp_dll_name, GetLastError());

        if (code == 32)
        {
            platform_sleep(100);
            platform_load_dynamic_library_from_handle(handle, file_name);
        }
    }

    file_info->dll_handle = LoadLibraryA(temp_dll_name);
    if (!file_info->dll_handle)
    {
        FATAL("FAILED TO LOAD DLL: %s. Error: %d", temp_dll_name, GetLastError());
        return false;
    }
    return true;
}

bool platform_reload_dynamic_library(DLL_HANDLE handle)
{
    platform_unload_dynamic_library(handle);
    // platform_load_dynamic_library(handle.file_name);
    platform_load_dynamic_library_from_handle(handle, handle.file_name);
    return true;
}


void* platform_get_function_address(DLL_HANDLE handle, const char* function_name)
{
    //get whatever
    windows_file_handle file_handle = file_handles[handle.handle];
    return GetProcAddress(file_handle.dll_handle, function_name);
}


bool platform_open_file_dialogue(char* out_path, char* start_file_absolute_path)
{
    c_string_convert_forward_to_back_slash(start_file_absolute_path);


    OPENFILENAMEA ofn = {0};
    out_path[0] = '\0'; // clear so a cancel doesn't leave stale data

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL; // can be NULL if you have no window handle, from my usage, it stop games window
    // ofn.lpstrFilter = L"Mesh Files\0*.fbx;*.gltf;*.obj\*.mmesh\0All Files\0*.*\0"; //TODO: this is fucked looking
    ofn.lpstrFile = out_path;
    if (start_file_absolute_path)
    {
        ofn.lpstrInitialDir = start_file_absolute_path;
    }
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrTitle = L"Select an asset";

    return GetOpenFileNameA(&ofn); // returns true if user picked a file
}


bool platform_file_copy(const char* destination_file, char* source_file)
{
    if (!CopyFileA(source_file, destination_file, 0))
    {
        M_ERROR("platform_file_copy WIN32: copy failed reason code: %d", GetLastError());
        return false;
    }

    return true;
}

void platform_get_vulkan_extension_names(const char*** extension_name_array)
{
    darray_push(*extension_name_array, &"VK_KHR_win32_surface");
}

bool platform_create_vulkan_surface(Platform_State* plat_state, Renderer* renderer)
{
    DEBUG("Creating Vulkan WINDOWS PLATFORM surface...");

    // Simply cold-cast to the known type.
    Windows_Internal_State* state = (Windows_Internal_State*)plat_state->internal_state;

    VkWin32SurfaceCreateInfoKHR create_info = {};
    create_info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
    create_info.hinstance = state->h_instance;
    create_info.hwnd = state->hwnd;

    VkResult result = vkCreateWin32SurfaceKHR(renderer->instance, &create_info,
                                              renderer->vk_allocator_callback, &state->surface);
    if (result != VK_SUCCESS)
    {
        FATAL("Vulkan surface creation failed.");
        return false;
    }


    renderer->surface = state->surface;
    if (renderer->surface == VK_NULL_HANDLE)
    {
        FATAL("Vulkan surface handle is null!");
        return false;
    }

    INFO("Vulkan surface handle has been aqcuired from the platform layer!");

    return true;
}


void platform_get_window_pos(Platform_State* platform_state, s32* x, s32* y)
{
    Windows_Internal_State* state = (Windows_Internal_State*)platform_state->internal_state;
    POINT client_origin = {0, 0};
    ClientToScreen(state->hwnd, &client_origin); // client_origin.x/y is now the screen position

    //the area which you render into, not including the title bar or any borders
    RECT window_render_rect;
    GetClientRect(state->hwnd, &window_render_rect);
    *x = window_render_rect.right;
    *y = window_render_rect.bottom;

    //NOTE: the windows message callbacks give you client area

    //NOTE: if needed this includes the title bar and borders of the window
    // RECT rect;
    // GetWindowRect(hwnd, &rect);
    // int x = rect.left;
    // int y = rect.top;
    // int width = rect.right - rect.left;
    // int height = rect.bottom - rect.top;
}

void platform_get_window_size(Platform_State* platform_state, s32* width, s32* height)
{
    Windows_Internal_State* state = (Windows_Internal_State*)platform_state->internal_state;

    //the area which you render into, not including the title bar or any borders
    RECT rect;
    GetClientRect(state->hwnd, &rect);
    *width = rect.right - rect.left; // left/top are always 0, so rect.right works too
    *height = rect.bottom - rect.top;

    //NOTE: the windows message callbacks give you client area

    //NOTE: if needed this includes the title bar and borders of the window
    // RECT rect;
    // GetWindowRect(hwnd, &rect);
    // int outer_width = rect.right - rect.left;
    // int outer_height = rect.bottom - rect.top;
}

void platform_set_cursor_pos(Platform_State* platform_state, int x, int y)
{
    SetCursorPos(x, y);
}

void platform_get_absolute_cursor_pos(Platform_State* platform_state, int* out_x, int* out_y)
{
    struct tagPOINT lpPoint; // this is a pointer
    GetCursorPos(&lpPoint);
    *out_x = lpPoint.x;
    *out_y = lpPoint.y;
}

void platform_get_window_cursor_pos(Platform_State* platform_state, int* out_x, int* out_y)
{
    Windows_Internal_State* state = platform_state->internal_state;

    struct tagPOINT lpPoint; // this is a pointer
    GetCursorPos(&lpPoint);
    ScreenToClient(state->hwnd, &lpPoint); // transform the point into the windows coordinates
    *out_x = lpPoint.x;
    *out_y = lpPoint.y;
}

void platform_set_cursor_type(Platform_Cursor_Type cursor_type)
{
    switch (cursor_type)
    {
    case Platform_Cursor_Type_Default:
        SetCursor(LoadCursor(NULL, IDC_ARROW));
        break;
    case Platform_Cursor_Type_Resize:
        SetCursor(LoadCursor(NULL, IDC_SIZENWSE));
        break;
    case Platform_Cursor_Type_Move:
        SetCursor(LoadCursor(NULL, IDC_SIZEALL));
        break;
    }
}

void platform_set_window_pos(Platform_State* platform_state, s32 x, s32 y)
{
    Windows_Internal_State* state = platform_state->internal_state;

    //change the size but does not move due to no move flag
    SetWindowPos(state->hwnd, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}

void platform_set_windows_size(Platform_State* platform_state, int width, int height)
{
    Windows_Internal_State* state = platform_state->internal_state;

    //change the size but does not move due to no move flag
    SetWindowPos(state->hwnd, NULL, 0, 0, width, height, SWP_NOMOVE | SWP_NOZORDER);
}


void platform_copy_to_clipboard(const char* c_string)
{
    const size_t lens = strlen(c_string) + 1;
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, lens);
    memcpy(GlobalLock(hMem), c_string, lens);
    GlobalUnlock(hMem);
    OpenClipboard(0);
    EmptyClipboard();
    SetClipboardData(CF_TEXT, hMem);
    CloseClipboard();
}

void platform_generate_uuid(u64* high, u64* low)
{
    u8 bytes[16]; //16 bytes, 128 bits

    NTSTATUS result = BCryptGenRandom(
        NULL,
        bytes,
        sizeof(bytes),
        BCRYPT_USE_SYSTEM_PREFERRED_RNG
    );

    if (result != 0)
    {
        // handle error
        *high = 0;
        *low = 0;
        return;
    }


    memcpy(high, bytes, 8);
    memcpy(low, bytes + 8, 8);
}


void platform_error_message(const char* error_message)
{
    DEBUG("platform WIN32: %s, error code: %llu", error_message, GetLastError());
}


bool platform_open_url(const char* url)
{
    /* DOCS:
     * If the function succeeds, it returns a value greater than 32.
     * If the function fails, it returns an error value that indicates the cause of the failure.
     * The return value is cast as an HINSTANCE for backward compatibility with 16-bit Windows applications.
     * It is not a true HINSTANCE, however.
     * It can be cast only to an INT_PTR and compared to either 32 or the following error codes below.
     */

    HINSTANCE result = ShellExecuteA(0, "open", url, 0, 0, SW_SHOW);
    if ((INT_PTR)result > 32)
    {
        return true;
    }

    platform_error_message("open url failed");
    return false;
}


#endif // MPLATFORM_WINDOWS
