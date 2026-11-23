#ifndef TAGGED_ALLOCATOR_H
#define TAGGED_ALLOCATOR_H


typedef enum Tagged_Allocator_Type
{
    Tagged_Allocator_Types_Game,
    Tagged_Allocator_Types_Renderer,
    // ...etc
    Tagged_Allocator_Types_MAX,
}Tagged_Allocator_Type;

typedef struct Tagged_Block
{
    void* memory;
} Tagged_Block;

typedef struct Tagged_Allocator
{
    void* memory;
    u64 chunk_size;

    u8* frame_duration; // we could have 0 mean indefinite frame duraction
    u8* frame_count; //have many frames do we have left until a free, counting down

    // u64 bitlist[32]; // 8 bytes * 8 (bits in a byte) * 32 =  2,048 allocations allowed
    u64* bitlist;

} Tagged_Allocator;

/**
 *
 * @param ta
 * @param chunk_size how large we want our allocations to be
 * @param tag_count how many different tags we wish to support each with their own lifetime
 */
void tagged_allocator_init(Tagged_Allocator* ta, u32 chunk_size, u8 tag_count, u8* frame_duration)
{

}


void tagged_allocator_free(Tagged_Allocator* ta)
{

}


void tagged_allocator_update_frame(Tagged_Allocator* ta)
{

}


void* tagged_allocator_alloc(Tagged_Allocator* ta, u8 tag_type)
{

}



#endif //TAGGED_ALLOCATOR_H
