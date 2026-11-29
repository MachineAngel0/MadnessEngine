#ifndef ALLOCATOR_MALLOC_H
#define ALLOCATOR_MALLOC_H

#include <stddef.h>

#include "darray.h"


//This isn't meant to be fast,

typedef enum Malloc_Cxt
{
    Malloc_Cxt_Invalid,
    Malloc_Cxt_Free,
    Malloc_Cxt_Default,
    Malloc_Cxt_Max,
} Malloc_Cxt;

const char* Malloc_Cxt_String[Malloc_Cxt_Max] =
{
    [Malloc_Cxt_Invalid] = "Malloc_Cxt_Invalid",
    [Malloc_Cxt_Free] = "Malloc_Cxt_FREE",
    [Malloc_Cxt_Default] = "Malloc_Cxt_Default",
};


typedef struct Malloc_Block
{
    Malloc_Cxt context;
    size_t alloc_size;
    void* data;
} Malloc_Block;

typedef struct Malloc_Block_Query
{
    Malloc_Cxt context;
    size_t alloc_size;
} Malloc_Block_Query;

typedef struct Allocator_Malloc
{
    Malloc_Block* blocks;
    u64 block_count;
    u64 max_block_count;

    u64 used;
    Malloc_Cxt current_cxt;
} Allocator_Malloc;


void allocator_malloc_create(Allocator_Malloc* allocator_malloc)
{
    allocator_malloc = malloc(sizeof(Allocator_Malloc));
    allocator_malloc->max_block_count = 100;
    allocator_malloc->blocks = calloc(allocator_malloc->max_block_count, sizeof(Malloc_Block));

    allocator_malloc->block_count = 0;
    allocator_malloc->used = 0;
    allocator_malloc->current_cxt = Malloc_Cxt_Default;
}



void* allocator_malloc(Allocator_Malloc* allocator_malloc,const size_t size)
{
    MASSERT(allocator_malloc)


    if (allocator_malloc->block_count == allocator_malloc->max_block_count)
    {
        allocator_malloc->max_block_count *= 2;
        allocator_malloc->blocks = realloc(allocator_malloc->blocks,
                                            sizeof(Malloc_Block) * allocator_malloc->max_block_count);
    }


    Malloc_Block* block = &allocator_malloc->blocks[allocator_malloc->block_count++];
    block->context = allocator_malloc->current_cxt;
    block->alloc_size = size;
    block->data = malloc(size);

    return block->data;
}


void allocator_malloc_free(Allocator_Malloc* allocator_malloc,void* ptr)
{
    MASSERT(allocator_malloc)
    for (u64 i = 0; i < allocator_malloc->block_count; i++)
    {
        if (allocator_malloc->blocks[i].data == ptr)
        {
            free(ptr);

            allocator_malloc->blocks[i].alloc_size = 0;
            allocator_malloc->blocks[i].context = Malloc_Cxt_Free;
            allocator_malloc->blocks[i].data = NULL;
            //swap the back with the current
            allocator_malloc->blocks[i] = allocator_malloc->blocks[allocator_malloc->block_count - 1];
            allocator_malloc->block_count--;

            return;
        }
    }
}

void allocator_malloc_free_all(Allocator_Malloc* allocator_malloc)
{
    MASSERT(allocator_malloc)
    for (u64 i = 0; i < allocator_malloc->block_count; i++)
    {
        Malloc_Block* block = &allocator_malloc->blocks[i];
        free(block->data);
        block->context = Malloc_Cxt_Free;
    }
    allocator_malloc->block_count = 0;
}


Malloc_Block_Query allocator_malloc_query_info(Allocator_Malloc* allocator_malloc,void* ptr)
{
    MASSERT(allocator_malloc)
    for (u64 i = 0; i < allocator_malloc->block_count; i++)
    {
        Malloc_Block* block = &allocator_malloc->blocks[i];
        if (block->data == ptr)
        {
            return ( Malloc_Block_Query){.context = block->context, .alloc_size = block->alloc_size};
        }
    }

    return ( Malloc_Block_Query){.context = Malloc_Cxt_Invalid, .alloc_size = 0};
}

void allocator_malloc_debug_print(Allocator_Malloc* allocator_malloc)
{
    MASSERT(allocator_malloc)


    for (u64 i = 0; i < allocator_malloc->block_count; i++)
    {
        Malloc_Block* block = &allocator_malloc->blocks[i];

        INFO("block[%llu], %s, %llu", i, Malloc_Cxt_String[block->context], block->alloc_size);
    }
}


void allocator_malloc_test()
{
    TEST_START("ALLOCATOR MALLOC");
    Allocator_Malloc allocator = {0};
    allocator_malloc_create(&allocator);

    s32* hi = allocator_malloc(&allocator, sizeof(s32));
    f64* byte = allocator_malloc(&allocator, sizeof(f64));

    allocator_malloc_debug_print(&allocator);

    allocator_malloc_free(&allocator, hi);
    allocator_malloc_debug_print(&allocator);
    allocator_malloc_free(&allocator, byte);

    allocator_malloc_debug_print(&allocator);
    allocator_malloc_free_all(&allocator);
    allocator_malloc_debug_print(&allocator);

    TEST_END("ALLOCATOR MALLOC");
}


#endif //ALLOCATOR_MALLOC_H
