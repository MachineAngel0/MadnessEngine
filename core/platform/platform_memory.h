#ifndef PLATFORM_MEMORY_H
#define PLATFORM_MEMORY_H


#include "defines.h"


void* platform_allocate(u64 size, bool aligned);
void platform_free(void* block);


//NOTE: the user has to manage where the page boundaries are and how large the commit size if according to the page size
u64 platform_query_page_size(void);
void* platform_virtual_allocate_reserve(u64 reserve_size);
void* platform_virtual_allocate_commit(void* committed_page_boundary, u64 commit_size);
void platform_virtual_allocate_release(void* base_memory, u64 reserve_size);


void* platform_zero_memory(void* block, u64 size);
void* platform_copy_memory(void* dest, const void* source, u64 size);
void* platform_set_memory(void* dest, s32 value, u64 size);



#endif //PLATFORM_MEMORY_H
