#ifndef VIRTUAL_ALLOCATOR_H
#define VIRTUAL_ALLOCATOR_H

#include "asserts.h"
#include "defines.h"
#include "platform.h"


//TODO: think if you want to allow reallocation of the memory or just hard crash

typedef struct Virtual_Allocator
{
    u8* memory;

    u64 page_size;
    u64 committed_memory;
    u64 reserved_memory;
    u64 current_offset;
} Virtual_Allocator;


// Round size up to a page boundary.
static u64 align_up(u64 value, u64 alignment)
{
    return (value + alignment - 1) & ~(alignment - 1);
}


// Initialize virtual memory.
bool virtual_allocator_init(Virtual_Allocator* va, u64 reserve_size)
{

    va->page_size = platform_query_page_size();


    u64 corrected_reserve_size = align_up(
        reserve_size,
        va->page_size
    );

    va->memory = platform_virtual_allocate_reserve(corrected_reserve_size);

    MASSERT(va->memory);

    va->reserved_memory = corrected_reserve_size;
    va->committed_memory = 0;
    va->current_offset = 0;


    return true;
}

bool virtual_allocator_commit(Virtual_Allocator* va, u64 requested_memory_size)
{
    //find out how much memory we need to commit
    u64 memory_needed = requested_memory_size - va->committed_memory;

    u64 commit_size = align_up(memory_needed, va->page_size);

    //find out how many pages that it we need to commit
    // float pages_needed = (float)memory_needed / (float)page_size;
    // pages_needed = ceilf(pages_needed);
    // u64 commit_size = page_size * pages_needed;

    //check that we are not out of reserved memory
    if (va->committed_memory + commit_size > va->reserved_memory)
    {
        MASSERT_MSG_FALSE("Virtual Allocator out of reserved memory")
    }

    void* result = platform_virtual_allocate_commit(NULL, commit_size);
    // void* result = (u8*)VirtualAlloc(
    //     memory + committed_memory, //find the end of the page we have already committed
    //     commit_size, //
    //     MEM_COMMIT,
    //     PAGE_READWRITE
    // );

    MASSERT(result);


    va->committed_memory += commit_size;

    return true;
}

void* virtual_allocator_alloc(Virtual_Allocator* va, u64 memory_size, u64 alignment)
{
    if (alignment == 0)
    {
        alignment = 1;
    }

    // requires power-of-two alignment.
    if ((alignment & (alignment - 1)) != 0)
    {
        MASSERT(false)
    }

    // get alignment offset
    u64 aligned_offset = align_up(va->current_offset, alignment);

    //check if we are over our reserved memory
    if (aligned_offset > va->reserved_memory || aligned_offset + memory_size > va->reserved_memory)
    {
        MASSERT_MSG_FALSE("Virtual Allocator out of reserved memory")
    }

    //check if we have aligned past our committed memory
    //or if we need more memory to serve the allocation request
    u64 requested_memory_size = aligned_offset + memory_size;
    if (aligned_offset > va->committed_memory || requested_memory_size > va->committed_memory)
    {
        //commit more memory
        //also crash if we go over the limit
        virtual_allocator_commit(va, requested_memory_size);
    }

    void* out_mem = va->memory + aligned_offset;

    va->current_offset = requested_memory_size;


    return out_mem;
}

void virtual_allocator_clear(Virtual_Allocator* va)
{
    va->current_offset = 0;
}

void virtual_allocator_clear_and_zero_memory(Virtual_Allocator* va)
{
    va->current_offset = 0;
    memset(va->memory, 0, va->committed_memory);
}

// Releases the entire virtual address range.
void virtual_allocator_released_memory(Virtual_Allocator* va)
{

    if (va->memory)
    {
        platform_virtual_allocate_release(va->memory);
    }

    va->memory = NULL;
    va->reserved_memory = 0;
    va->committed_memory = 0;
    va->current_offset = 0;
    va->page_size = 0;
}


#endif //VIRTUAL_ALLOCATOR_H
