#include "platform.h"
#include "defines.h"


#if MPLATFORM_LINUX


void* platform_allocate(u64 size, bool aligned)
{
    //mmap(); //TODO:
    void* mem_block = malloc(size);
    MASSERT(mem_block);
    return mem_block;


    /*void* ptr = mmap(
        NULL,
        size,
        PROT_READ | PROT_WRITE, // Committed immediately for access
        MAP_ANONYMOUS | MAP_PRIVATE,
        -1,
        0
    );*/
}
void platform_free(void* block)
{
    free(block);
}



u64 platform_query_page_size(void)
{
    long page_size = sysconf(_SC_PAGESIZE);

    if (page_size <= 0)
        return 0;

    return (u64)page_size;
}

void* platform_virtual_allocate_reserve(u64 reserve_size)
{
    void* memory = mmap(
        nullptr,
        (size_t)reserve_size,
        // linux automatically creates the page when you access it, using PROT_NONE means you need to use
        // mprotect(address, size, PROT_READ | PROT_WRITE); to commit it for usage
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );

    if (memory == MAP_FAILED)
    {
        return NULL;
    }

    return memory;
}
void* platform_virtual_allocate_commit(void* committed_page_boundary, u64 commit_size)
{
    //no need to do anything with how linux works
    return committed_page_boundary;
}
void platform_virtual_allocate_release(void* base_memory, u64 reserve_size)
{
    munmap(base_memory, (size_t)reserve_size);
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

#endif
