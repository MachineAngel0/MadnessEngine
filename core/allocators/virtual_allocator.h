#ifndef VIRTUAL_ALLOCATOR_H
#define VIRTUAL_ALLOCATOR_H

#include "asserts.h"
#include "defines.h"
#include "dsa_utility.h"
#include "platform_memory.h"

//TODO: running out of reserved is hard crash
typedef struct Virtual_Allocator
{
    u8* memory;

    u64 page_size;
    u64 committed_memory;
    u64 reserved_memory;
    u64 current_offset;
} Virtual_Allocator;




// Initialize virtual memory.
bool virtual_allocator_init(Virtual_Allocator* va, u64 reserve_size)
{

    va->page_size = platform_query_page_size();


    u64 corrected_reserve_size = align_up_mem(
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

    u64 commit_size = align_up_mem(memory_needed, va->page_size);

    //find out how many pages that it we need to commit
    // float pages_needed = (float)memory_needed / (float)page_size;
    // pages_needed = ceilf(pages_needed);
    // u64 commit_size = page_size * pages_needed;

    //check that we are not out of reserved memory
    if (va->committed_memory + commit_size > va->reserved_memory)
    {
        MASSERT_MSG_FALSE("Virtual Allocator out of reserved memory")
    }

    void* result = platform_virtual_allocate_commit((u8*)va->memory + va->committed_memory, commit_size);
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
    u64 aligned_offset = align_up_mem(va->current_offset, alignment);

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
        platform_virtual_allocate_release(va->memory, va->reserved_memory);
    }

    va->memory = NULL;
    va->reserved_memory = 0;
    va->committed_memory = 0;
    va->current_offset = 0;
    va->page_size = 0;
}



void virtual_allocator_test()
{


    // =============================================
    // 1. INITIALIZATION
    // =============================================

    TEST_START("Virtual Allocator - Initialization");

    Virtual_Allocator allocator = {0};
    TEST_DEBUG(virtual_allocator_init(&allocator, MB(64)));

    TEST_DEBUG(allocator.memory != NULL);
    TEST_DEBUG(allocator.reserved_memory == MB(64));
    TEST_DEBUG(allocator.committed_memory == 0);
    TEST_DEBUG(allocator.current_offset == 0);
    TEST_DEBUG(allocator.page_size > 0);

    TEST_DEBUG(allocator.reserved_memory % allocator.page_size == 0);

TEST_END();


    // =============================================
    // 2. BASIC ALLOCATION
    // =============================================

    TEST_START("Virtual Allocator - Basic Allocation");

    char* a = virtual_allocator_alloc(&allocator, 54, DEFAULT_ALIGNMENT);

    TEST_DEBUG(a != NULL);

    if (a)
    {
        a[0] = 'h';
        a[43] = 'a';
        a[53] = '\0';

        TEST_DEBUG(a[0] == 'h');
        TEST_DEBUG(a[43] == 'a');
        TEST_DEBUG(a[53] == '\0');
    }

    TEST_DEBUG(allocator.current_offset >= 54);
    TEST_DEBUG(allocator.committed_memory >= 54);

TEST_END();


    // =============================================
    // 3. ALIGNMENT
    // =============================================

    TEST_START("Virtual Allocator - Alignment");

    void* align_8 = virtual_allocator_alloc(&allocator, 32, 8);
    void* align_16 = virtual_allocator_alloc(&allocator,32, 16);
    void* align_32 = virtual_allocator_alloc(&allocator,32, 32);
    void* align_64 = virtual_allocator_alloc(&allocator,32, 64);
    void* align_256 = virtual_allocator_alloc(&allocator,32, 256);

    TEST_DEBUG(align_8 != NULL);
    TEST_DEBUG(align_16 != NULL);
    TEST_DEBUG(align_32 != NULL);
    TEST_DEBUG(align_64 != NULL);
    TEST_DEBUG(align_256 != NULL);

    if (align_8)
        TEST_DEBUG((uintptr_t)align_8 % 8 == 0);

    if (align_16)
        TEST_DEBUG((uintptr_t)align_16 % 16 == 0);

    if (align_32)
        TEST_DEBUG((uintptr_t)align_32 % 32 == 0);

    if (align_64)
        TEST_DEBUG((uintptr_t)align_64 % 64 == 0);

    if (align_256)
        TEST_DEBUG((uintptr_t)align_256 % 256 == 0);

TEST_END();


    // =============================================
    // 4. ALLOCATION OVERLAP
    // =============================================

    TEST_START("Virtual Allocator - Allocation Overlap");

    u8* block_a = virtual_allocator_alloc(&allocator,56, 16);
    u8* block_b = virtual_allocator_alloc(&allocator,512, 16);
    u8* block_c = virtual_allocator_alloc(&allocator,1024, 16);

    TEST_DEBUG(block_a != NULL);
    TEST_DEBUG(block_b != NULL);
    TEST_DEBUG(block_c != NULL);

    if (block_a && block_b && block_c)
    {
        TEST_DEBUG(block_a + 256 <= block_b);
        TEST_DEBUG(block_b + 512 <= block_c);

        memset(block_a, 0xAA, 256);
        memset(block_b, 0xBB, 512);
        memset(block_c, 0xCC, 1024);

        TEST_DEBUG(block_a[0] == 0xAA);
        TEST_DEBUG(block_a[255] == 0xAA);

        TEST_DEBUG(block_b[0] == 0xBB);
        TEST_DEBUG(block_b[511] == 0xBB);

        TEST_DEBUG(block_c[0] == 0xCC);
        TEST_DEBUG(block_c[1023] == 0xCC);
    }

TEST_END();


    // =============================================
    // 5. COMMITMENT GROWTH
    // =============================================

    TEST_START("Virtual Allocator - Commitment Growth");

    u64 previous_commit = allocator.committed_memory;

    u8* large_block = (u8*)virtual_allocator_alloc(&allocator, MB(2), 16);

    TEST_DEBUG(large_block != NULL);

    TEST_DEBUG(allocator.committed_memory > previous_commit);

    TEST_DEBUG(allocator.committed_memory % allocator.page_size == 0);

    TEST_DEBUG(allocator.committed_memory <= allocator.reserved_memory);

    if (large_block)
    {
        memset(large_block, 0xEF, MB(2));

        TEST_DEBUG(large_block[0] == 0xEF);
        TEST_DEBUG(large_block[MB(2) - 1] == 0xEF);
    }

TEST_END();


    // =============================================
    // 6. DATA PRESERVATION
    // =============================================

    TEST_START("Virtual Allocator - Data Preservation");

    // Earlier allocations must survive commitment growth.

    TEST_DEBUG(a != NULL);

    if (a)
    {
        TEST_DEBUG(a[0] == 'h');
        TEST_DEBUG(a[43] == 'a');
        TEST_DEBUG(a[53] == '\0');
    }

    if (block_a)
    {
        TEST_DEBUG(block_a[0] == 0xAA);
        TEST_DEBUG(block_a[255] == 0xAA);
    }

    if (block_b)
    {
        TEST_DEBUG(block_b[0] == 0xBB);
        TEST_DEBUG(block_b[511] == 0xBB);
    }

    if (block_c)
    {
        TEST_DEBUG(block_c[0] == 0xCC);
        TEST_DEBUG(block_c[1023] == 0xCC);
    }

TEST_END();


    // =============================================
    // 7. MANY SMALL ALLOCATIONS
    // =============================================

    TEST_START("Virtual Allocator - Small Allocations");

    bool allocations_valid = true;

    for (u64 i = 0; i < 1000; i++)
    {
        u64* value = (u64*)virtual_allocator_alloc(&allocator,sizeof(u64), 8);

        if (!value)
        {
            allocations_valid = false;
            break;
        }

        *value = i;

        if (*value != i)
        {
            allocations_valid = false;
            break;
        }
    }

    TEST_DEBUG(allocations_valid);

TEST_END();


    // =============================================
    // 8. CLEAR
    // =============================================

    TEST_START("Virtual Allocator - Clear");

    u64 previous_committed = allocator.committed_memory;

    virtual_allocator_clear(&allocator);

    TEST_DEBUG(allocator.current_offset == 0);
    TEST_DEBUG(allocator.committed_memory == previous_committed);
    TEST_DEBUG(allocator.reserved_memory == MB(64));

    char* reused = virtual_allocator_alloc(&allocator, 128, 16);

    TEST_DEBUG(reused != NULL);

    if (reused)
    {
        strcpy(reused, "Reused memory");

        TEST_DEBUG(strcmp(reused, "Reused memory") == 0);
    }

TEST_END();


    // =============================================
    // 9. CLEAR AND ZERO
    // =============================================

    TEST_START("Virtual Allocator - Clear And Zero");

    if (reused)
       { memset(reused, 0xFF, 128);}

    virtual_allocator_clear_and_zero_memory(&allocator);

    TEST_DEBUG(allocator.current_offset == 0);

    bool memory_is_zero = true;

    for (u64 i = 0; i < allocator.committed_memory; i++)
    {
        if (*((u8*)allocator.memory + i) != 0)
        {
            memory_is_zero = false;
            break;
        }
    }

    TEST_DEBUG(memory_is_zero);

TEST_END();


    // =============================================
    // 10. REUSE ZEROED MEMORY
    // =============================================

    TEST_START("Virtual Allocator - Zeroed Memory Reuse");

    u8* zeroed = (u8*)virtual_allocator_alloc(&allocator, 128, 16);

    TEST_DEBUG(zeroed != NULL);

    if (zeroed)
    {
        bool all_zero = true;

        for (u64 i = 0; i < 128; i++)
        {
            if (zeroed[i] != 0)
            {
                all_zero = false;
                break;
            }
        }

        TEST_DEBUG(all_zero);
    }

TEST_END();


    // =============================================
    // 11. RELEASE
    // =============================================

    TEST_START("Virtual Allocator - Release");

    virtual_allocator_released_memory(&allocator);

    TEST_DEBUG(allocator.memory == NULL);
    TEST_DEBUG(allocator.reserved_memory == 0);
    TEST_DEBUG(allocator.committed_memory == 0);
    TEST_DEBUG(allocator.current_offset == 0);

    TEST_END();
}



#endif //VIRTUAL_ALLOCATOR_H
