#include "platform.h"

// Windows platform layer.
#if MPLATFORM_WINDOWS

#include "logger.h"
#include "asserts.h"


// #define GLFW_EXPOSE_NATIVE_WIN32
// #include <GLFW/glfw3.h>
// #include <GLFW/glfw3native.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>  // param input extraction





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





#endif // MPLATFORM_WINDOWS
