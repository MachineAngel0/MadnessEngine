#include "darray.h"

#include <stdio.h>
#include <stdlib.h>
#include "logger.h"
#include "misc_util.h"

#include "unit_test.h"
#include "stack_allocator.h"


void* _darray_create(const u64 capacity, const u64 stride)
{
    const u64 header_size = sizeof(array_header);
    const u64 array_size = capacity * stride;
    void* new_array = malloc(header_size + array_size);
    if (!new_array)
    {
        MASSERT("DARRAY CREATE, MALLOC FAILED");
        return NULL;
    }
    memset(new_array, 0, header_size + array_size);


    array_header* header = new_array;
    header->num_items = 0;
    header->stride = stride;
    header->capacity = capacity;

    //return the array without the header in it, so that we can use it like a normal array
    return (void*)((u8*)new_array + header_size);
}

void* _darray_create_arena(const u64 initial_capacity, const u64 stride, Stack_Allocator* arena)
{
    const u64 header_size = sizeof(array_header);
    const u64 array_size = initial_capacity * stride;
    void* new_array = stack_allocator_alloc(arena, header_size + array_size);;
    memset(new_array, 0, header_size + array_size);


    array_header* header = new_array;
    header->num_items = 0;
    header->stride = stride;
    header->capacity = initial_capacity;

    //return the array without the header in it, so that we can use it like a normal array
    return (void*)((u8*)new_array + header_size);
}


void darray_free(void* array)
{
    if (!array)
    {
        WARN("DARRAY FREE: NULL ARRAY");
        return;
    }
    u64 header_size = sizeof(array_header);


    //get the array header
    array_header* header = (array_header*)((u8*)array - header_size);


    free(header);
    array = NULL;
    header = NULL;
}

u64 darray_get_capacity(void* array)
{
    if (!array)
    {
        WARN("DARRAY EMPTY: Invalid Array");
        return false;
    }
    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    return header->capacity;
}

u64 darray_get_size(void* array)
{
    if (!array)
    {
        WARN("DARRAY EMPTY: Invalid Array");
        return false;
    }
    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    return header->num_items;
}

u64 darray_get_byte_size(void* array)
{
    if (!array)
    {
        WARN("DARRAY EMPTY: Invalid Array");
        return false;
    }
    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    return header->num_items * header->stride;
}


u64 darray_get_num_count(void* array)
{
    return darray_get_size(array);
}


u64 darray_get_stride(void* array)
{
    if (!array)
    {
        WARN("DARRAY EMPTY: Invalid Array");
        return false;
    }
    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    return header->stride;
}

bool darray_is_valid_index(void* array, const u64 index)
{
    if (!array)
    {
        WARN("DARRAY EMPTY: Invalid Array");
        return false;
    }
    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    return header->num_items >= index;
}

bool darray_is_empty(void* array)
{
    if (!array)
    {
        WARN("DARRAY EMPTY: Invalid Array");
        return false;
    }
    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    return header->num_items == 0;
}

void* _darray_resize(void* array)
{
    if (!array)
    {
        M_ERROR("DARRAY FREE: NULL ARRAY");
        return NULL;
    }

    //get the old array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);


    //allocate a new array
    void* new_out_array = _darray_create(header->capacity * DARRAY_RESIZE_VALUE, header->stride);
    array_header* new_header = (array_header*)((u8*)new_out_array - header_size);
    //update the length, since that doens't get set
    new_header->num_items = header->num_items;
    //copy the data, not including the array_header
    memcpy(new_out_array, array, header->num_items * header->stride);

    // destroy the array
    darray_free(array);

    return new_out_array;
}


//NOTE: get and set are not technically needed
// but they provide a nice layer of making sure the index is valid, which is nice debugging
void* darray_get(void* array, const u64 index)
{
    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    //make sure were not accessing invalid memory
    if (index > header->capacity)
    {
        M_ERROR("DARRAY GET: INDEX OUT OF BOUNDS");
        return NULL;
    }

    //return the locations value
    return (void*)((u8)array + (header->stride * index));
}

void darray_set(void* array, void* new_data, const u64 index)
{
    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    //make sure were not accessing invalid memory
    if (index > header->capacity)
    {
        M_ERROR("DARRAY GET:  INDEX OUT OF BOUNDS");
    }

    //return the locations value
    memcpy(((u8*)array + (header->stride * index)), new_data, header->stride);
}

void* _darray_push(void* array, const void* new_data)
{
    if (!array)
    {
        WARN("DARRAY PUSH: NULL ARRAY");
        return NULL;
    }

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    //check for size overflow, and resize if needed
    if (header->num_items >= header->capacity)
    {
        // INFO("RESIZING DARRAY")
        array = _darray_resize(array);
        header = (array_header*)((u8*)array - header_size);
    }

    //go to the end of the array
    u64 addr = (u64)array;
    addr += header->num_items * header->stride;
    //copy data onto the end of the array that is not in use
    memcpy((void*)addr, new_data, header->stride);
    header->num_items++;
    return array;
}

//lets us use non stack values
#define darray_push(array, value)                          \
{                                                          \
    __typeof__(value) temp_value = value;         \
    array = _darray_push(array, &temp_value); \
}

void* _darray_push_range(void* array, const void* new_data, u64 new_items_count)
{
    if (!array)
    {
        WARN("DARRAY PUSH: NULL ARRAY");
        return NULL;
    }

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    //check for size overflow, and resize if needed
    if (header->num_items >= header->capacity)
    {
        // INFO("RESIZING DARRAY")
        array = _darray_resize(array);
        header = (array_header*)((u8*)array - header_size);
    }

    //go to the end of the array
    u64 end_addr = (u64)array;
    end_addr += header->num_items * header->stride;
    //copy data onto the end of the array that is not in use
    memcpy((void*)end_addr, new_data, header->stride * new_items_count);
    header->num_items += new_items_count;
    return array;
}

//lets us use non stack values
#define darray_push_range(array, value, new_items_count)   \
{                                                          \
    __typeof__(value) temp_value = value;         \
    array = _darray_push_range(array, &temp_value, new_items_count); \
}

void* _darray_insert_at(void* array, const void* new_data, const u64 index)
{
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    u64 size = header->num_items;
    u64 stride = header->stride;
    if (index >= size)
    {
        M_ERROR("Index outside the bounds of this array! Length: %llu, index: %llu", size, index);
        return array;
    }
    if (size >= header->capacity)
    {
        array = _darray_resize(array);
    }

    u64 addr = (u64)array;

    // Push element(s) from index forward out by one. This should
    // even happen if inserted at the last index.
    memcpy((void*)(addr + ((index + 1) * stride)),
           (void*)(addr + (index * stride)),
           stride * (size - index));

    // Set the value at the index
    memcpy((void*)(addr + (index * stride)), new_data, stride);
    header->num_items++;

    return array;
}

//lets us use non stack values
#define darray_insert_at(array, value, index)                    \
{                                                           \
    __typeof__(value) temp_value = value;                   \
    array = _darray_insert_at(array, &temp_value, index);   \
}

void darray_pop(void* array)
{
    if (!array)
    {
        WARN("DARRAY POP: NULL ARRAY");
        return;
    }

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    if (header->num_items <= 0)
    {
        WARN("DARRAY POP: Nothing to pop");
        return;
    }
    //we just decrement the value and that's it
    header->num_items--;
}

void* darray_pop_return(void* array)
{
    if (!array)
    {
        WARN("DARRAY POP: NULL ARRAY");
        return NULL;
    }

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    if (header->num_items <= 0)
    {
        WARN("DARRAY POP: Nothing to pop");
        return NULL;
    }
    //we just decrement the value and that's it
    u64 back = header->num_items;
    header->num_items--;


    return ((u8*)array + (back * header->stride));
}


void darray_remove_shift(void* arr, const u64 index)
{
    //shift the array left from the index spot of removal
    //maintains order

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)arr - header_size);
    const u64 stride = header->stride;

    memcpy((u8*)arr + (index * stride),
           (u8*)arr + ((index + 1) * stride),
           stride * header->num_items - (index + 1));

    header->num_items--;
}

void darray_remove_swap(void* array, const u64 index)
{
    //replaces the index value with the last item in the array, then decrementing the array num count
    //does not maintain order

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    //copy the last val into the cur index
    memcpy(((u8*)array + (index * header->stride)),
           ((u8*)array + (header->stride * (header->num_items - 1))),
           header->stride
    );

    header->num_items--;
}

bool darray_contains(void* array, void* key, int (*cmp_func)(void*, void*))
{
    if (!array)
    {
        M_ERROR("DARRAY CONTAINS: NULL ARRAY");
        return false;
    }

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    //check if we have the value, otherwise return false
    for (int i = 0; i < header->num_items; i++)
    {
        //0 means they are equal to each other
        if (cmp_func(((u8*)(array) + (i * header->stride)), key) == 0)
        {
            return true;
        }
    }
    return false;
}


bool darray_contains_or_add(void* array, void* key, int (*cmp_func)(const void*, const void*))
{
    //return tells us if we added to the array or not

    // check if the value exists, if it doesn't then add it
    if (!array)
    {
        M_ERROR("DARRAY CONTAINS OR ADD: NULL ARRAY");
        return false;
    }

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    //check if we have the value, otherwise return false
    for (int i = 0; i < header->num_items; i++)
    {
        void* element = (u8*)array + (i * header->stride);
        //0 means they are equal to each other, which means we can exit
        if (cmp_func(element, key) == 0)
        {
            return false;
        }
    }

    //if we reach this point the value is not in the array
    darray_push(array, key);
    return true;
}


bool darray_contains_or_add_other(void* array, void* key)
{
    //return tells us if we added to the array or not

    // check if the value exists, if it doesn't then add it
    if (!array)
    {
        M_ERROR("DARRAY CONTAINS OR ADD: NULL ARRAY");
        return false;
    }

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    //check if we have the value, otherwise return false
    for (u64 i = 0; i < header->num_items; i++)
    {
        void* element = (u8*)array + (i * header->stride);
        //0 means they are equal to each other, which means we can exit
        if (memcmp(element, key, header->stride) == 0)
        {
            return false;
        }
    }

    //if we reach this point the value is not in the array
    darray_push(array, key);
    return true;
}

#define STBDS_ADDRESSOF(typevar, value)     ((__typeof__(typevar)[1]){value}) // literal array decays to pointer to value



#define darray_contains_or_add_test(array, value)    \
{                                                     \
    temp_value = (void*) STBDS_ADDRESSOF((array, (value)) \
    darray_contains_or_add_other(array, temp_value); \
}


void* _darray_duplicate(const void* array)
{
    u64 header_size = sizeof(array_header);
    array_header* source_header = (array_header*)((u8*)array - header_size);

    void* copy = _darray_create(source_header->capacity, source_header->stride);
    array_header* new_header = (array_header*)((u8*)copy - header_size);
    MASSERT_MSG(new_header->capacity == source_header->capacity, "capacity mismatch while duplicating darray.");

    // Copy internal header fields.
    new_header->stride = source_header->stride;
    new_header->num_items = source_header->num_items;

    // Copy internal memory.
    memcpy(copy, array, new_header->capacity * new_header->stride);

    return copy;
}


void darray_clear(void* array)
{
    if (!array)
    {
        WARN("DARRAY POP: NULL ARRAY");
        return;
    }

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    if (header->num_items <= 0)
    {
        WARN("DARRAY POP: Nothing to pop");
        return;
    }
    //just set it to zero and that is it
    header->num_items = 0;
}


void darray_debug_header(void* array)
{
    if (!array)
    {
        WARN("DARRAY DEBUG HEADER: NULL ARRAY");
        return;
    }

    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);
    DEBUG("CAPACITY: %llu, STRIDE: %llu, ITEMS #: %llu", darray_get_capacity(array), darray_get_stride(array),
          darray_get_size(array));
    if (!header)
    {
        WARN("DARRAY DEBUG HEADER: INVALID ARRAY");
    }
}


void darray_debug_print(void* array, void (*print_func)(void*))
{
    if (!array)
    {
        WARN("DARRAY POP: NULL ARRAY");
        return;
    }

    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    for (u64 i = 0; i < header->num_items; i++)
    {
        print_func((u8*)array + (i * header->stride));
    }
    printf("\n");
}

void darray_debug_print_range(void* array, size_t start, size_t end, void (*print_func)(void*))
{
    if (!array)
    {
        WARN("DARRAY POP: NULL ARRAY");
        return;
    }


    //get the array header
    u64 header_size = sizeof(array_header);
    array_header* header = (array_header*)((u8*)array - header_size);

    //technically there should be a check to make sure the values are not zero but seriouly come on
    if (start > end)
    {
        WARN("DARRAY PRINT RANGE: START IS GREATER THAN END");
        return;
    }
    if (start > header->num_items)
    {
        WARN("DARRAY PRINT RANGE: START IS GREATER ARRAY SIZE");
        return;
    }
    if (end > header->num_items)
    {
        WARN("DARRAY PRINT RANGE: END IS GREATER ARRAY SIZE");
        return;
    }


    for (u64 i = start; i < end; i++)
    {
        print_func((u8*)array + (i * header->stride));
    }
    printf("\n");
}

//TODO: one of them whenever I need it
// void darray_counting_sort(void* array);
// void darray_merge_sort(void* array);
// void darray_radix_sort(void* array);


void darray_test(void)
{
    TEST_START(DARRAY);


    darray_type(int*) arr = darray_create(int);
    darray_push(arr, 10);
    darray_push(arr, 15);
    TEST_DEBUG(darray_get_size(arr) == 2);
    TEST_DEBUG(darray_get_capacity(arr) == 2);
    TEST_DEBUG(darray_get_stride(arr) == 4);
    darray_debug_print(arr, print_int);
    TEST_DEBUG(arr[0] == 10);
    TEST_DEBUG(arr[1] == 15);
    TEST_DEBUG(darray_get_size(arr) == 2);

    darray_pop(arr);
    TEST_DEBUG(darray_get_size(arr) == 1);
    TEST_DEBUG(darray_get_capacity(arr) == 2);
    TEST_DEBUG(darray_get_stride(arr) == 4);

    darray_debug_print(arr, print_int);

    int a = 50;
    darray_set(arr, &a, 0);
    arr[0] = 40;
    darray_debug_print(arr, print_int);
    printf("%d\n", arr[0]);

    darray_push(arr, 20);
    darray_push(arr, 30);
    darray_push(arr, 50);
    darray_push(arr, 80);
    darray_debug_print(arr, print_int);
    darray_remove_shift(arr, 2);
    darray_debug_print(arr, print_int);

    darray_push(arr, 100);
    darray_push(arr, 456);
    darray_push(arr, 91);
    darray_debug_print(arr, print_int);
    darray_remove_swap(arr, 2);
    darray_debug_print(arr, print_int);

    int contain_num1 = 456;
    int contain_num2 = 80;
    int contain_num2_invalid = 99;
    TEST_DEBUG(darray_contains(arr, &contain_num1, cmp_int));
    TEST_DEBUG(!darray_contains(arr, &contain_num2_invalid, cmp_int));
    TEST_DEBUG(darray_contains(arr, &contain_num2, cmp_int));


    darray_pop(arr);
    darray_debug_print(arr, print_int);


    darray_free(arr); // i cant check this, it can't be nulled

    /*
    vec2* vec2_arr = darray_create(vec2);
    vec2 tea;
    tea.x = 420.0f;
    tea.y = 69.0f;
    vec2 tea2;
    tea2.x = 128.0f;
    tea2.y = 298.0f;
    darray_push(vec2_arr, tea);
    darray_push(vec2_arr, tea2);
    darray_debug_print(vec2_arr, print_vec2);
*/


    TEST_REPORT(DARRAY);
}


//DYNAMIC ARRAY STARTS

Dynamic_Array* _dynamic_array_create_heap(u32 data_stride, u64 capacity, Heap_Allocator* allocator)
{
    Dynamic_Array* array = allocator_heap_alloc(allocator, sizeof(Dynamic_Array));

    array->data = allocator_heap_alloc(allocator, data_stride * capacity);
    array->heap_allocator = allocator;
    array->allocator = NULL;
    array->capacity = capacity;
    array->stride = data_stride;
    array->num_items = 0;

    return array;
}

Dynamic_Array* _dynamic_array_create_allocator(u32 data_stride, u64 capacity, Allocator* allocator)
{
    Dynamic_Array* array = allocator_alloc(allocator, sizeof(Dynamic_Array));

    array->allocator_before_offset = allocator->current_offset;
    array->data = allocator_alloc(allocator, data_stride * capacity);
    array->allocator_after_offset = allocator->current_offset;

    array->heap_allocator = NULL;
    array->capacity = capacity;
    array->stride = data_stride;
    array->num_items = 0;
    array->allocator = allocator;

    return array;
}

void _dynamic_array_create_vallocator(Dynamic_Array* array, const u32 data_stride, const u64 initial_capacity, const u64 max_capacity)
{
    //TODO: free using platform function
    array->v_allocator = platform_allocate(sizeof(Virtual_Allocator), true);
    virtual_allocator_init(array->v_allocator, data_stride * max_capacity);
    virtual_allocator_commit(array->v_allocator, initial_capacity);

    array->data = virtual_allocator_alloc(array->v_allocator, data_stride * initial_capacity, DEFAULT_ALIGNMENT);

    array->heap_allocator = NULL;
    array->allocator = NULL;
    array->allocator_before_offset = 0;
    array->allocator_after_offset = 0;


    array->stride = data_stride;
    array->capacity = initial_capacity;
    array->num_items = 0;
}


void dynamic_array_free(Dynamic_Array* array)
{
    if (array->v_allocator)
    {
        virtual_allocator_released_memory(array->v_allocator);
        platform_free(array->v_allocator);
    }

    if (array->heap_allocator)
    {
        allocator_heap_free(array->heap_allocator, array->data);
        allocator_heap_free(array->heap_allocator, array);
    }
    array = NULL;
}

void dynamic_array_resize(Dynamic_Array* array, u64 new_capacity)
{
    //TODO: hookup virtual allocator
    MASSERT(array)
    if (new_capacity <= array->capacity)
    {
        WARN("DYNAMIC ARRAY RESIZE: INVALID RESIZE")
        return;
    }

    if (array->heap_allocator)
    {
        DEBUG("DYNAMIC ARRAY: resize with heap")
        void* new_data = allocator_heap_alloc(array->heap_allocator, new_capacity * array->stride);

        memcpy(new_data, array->data, array->capacity * array->stride);
        allocator_heap_free(array->heap_allocator, array->data);
        array->data = new_data;
        array->capacity = new_capacity;
    }

    if (array->allocator)
    {
        DEBUG("DYNAMIC ARRAY: resize with allocator")

        if (array->allocator_after_offset == array->allocator->current_offset)
        {
            //we can just expand the array without doing much
            //we do have to make sure the the allocator has space for it
            if (array->allocator->capacity > array->allocator_before_offset + new_capacity)
            {
                array->capacity = new_capacity;
            }
            else
            {
                MASSERT_FALSE();
                WARN("DYNAMIC ARRAY: cant resize with allocator, no space left")
            }
        }
        else
        {
            MASSERT_FALSE();
            WARN("DYNAMIC ARRAY: cant resize with allocator, allocator used elsewhere")
        }
    }
}

void dynamic_array_push(Dynamic_Array* array, void* data)
{
    while (array->num_items >= array->capacity)
    {
        dynamic_array_resize(array, array->capacity * 2);
    }

    memcpy((u8*)array->data + (array->stride * array->num_items), data, array->stride);
    array->num_items++;
}

void dynamic_array_push_multi(Dynamic_Array* array, void* data, u32 count)
{
    //TODO:
    while (array->num_items + count >= array->capacity)
    {
        dynamic_array_resize(array, array->capacity * 2);
    }

    memcpy((u8*)array->data + (array->stride * array->num_items), data, array->stride * count);
    array->num_items += count;
}

void dynamic_array_pop(Dynamic_Array* array)
{
    if (array->num_items <= 0) return;
    array->num_items--;
}


void dynamic_array_remove_swap(Dynamic_Array* array, u32 index)
{
    MASSERT(array)
    MASSERT(index < array->num_items);
    if (dynamic_array_is_empty(array))
    {
        WARN("ARRAY REMOVE SWAP: ARRAY IS EMPTY, NOTHING TO REMOVE");
        return;
    }
    if (!dynamic_array_valid_index(array, index))
    {
        WARN("ARRAY REMOVE SWAP FAILED, INVALID INDEX");
        return;
    };
    //memcpy the last item into the removal spot
    void* removal_spot = (u8*)array->data + (array->stride * index);
    void* last_spot = (u8*)array->data + (array->stride * (array->num_items - 1));
    memcpy(removal_spot,
           last_spot,
           array->stride);
    //minus one cause num_items always points to a free spot/ or nothing if full
    array->num_items--;
}

void dynamic_array_remove_shift_left(Dynamic_Array* array, u32 index)
{
    MASSERT(array)
    MASSERT(index < array->num_items);
    if (array->num_items <= 0) return;

    if (index == array->num_items)
    {
        dynamic_array_pop(array);
        return;
    }


    //take every value from the index to the last value
    u32 copy_length = array->num_items - index;


    //memcpy the last item into the removal spot
    memcpy((u8*)array->data + (array->stride * index),
           (u8*)array->data + ((array->stride * index) + 1), copy_length * array->stride);


    //minus one cause num_items always points to a free spot/ or nothing if full
    array->num_items--;
}

void* _dynamic_array_get(Dynamic_Array* array, u32 index)
{
    MASSERT(index < array->num_items)

    return ((u8*)array->data + (index * array->stride));
}

void dynamic_array_set(Dynamic_Array* array, void* data, u32 index)
{
    MASSERT(array)
    MASSERT(data)
    MASSERT(index < array->num_items)

    memcpy((u8*)array->data + (array->stride * index), data, array->stride);
}

void dynamic_array_clear(Dynamic_Array* array)
{
    array->num_items = 0;
}

void dynamic_array_zero(Dynamic_Array* array)
{
    memset(array->data, 0, array->num_items * array->stride);
}

u64 dynamic_array_get_byte_size(Dynamic_Array* array)
{
    return array->num_items * array->stride;
}

bool dynamic_array_is_empty(Dynamic_Array* array)
{
    return array->num_items == 0;
}

bool dynamic_array_valid_index(const Dynamic_Array* array, const u64 index)
{
    //return true if the index is in a valid range, of already set items
    return index < array->num_items;
}

Dynamic_Array* dynamic_array_copy(Dynamic_Array* array_to_copy)
{
    Dynamic_Array* out_array = _dynamic_array_create_heap(array_to_copy->stride, array_to_copy->capacity,
                                                          array_to_copy->heap_allocator);
    memcpy(out_array->data, array_to_copy->data, array_to_copy->num_items * array_to_copy->stride);
    out_array->num_items = array_to_copy->num_items;

#ifndef NDEBUG
    out_array->type_name = array_to_copy->type_name;
#endif

    return out_array;
}

Array* dynamic_array_copy_fixed_size(Dynamic_Array* array_to_copy, Allocator* allocator)
{
    Array* out_array = _array_create(array_to_copy->stride, array_to_copy->num_items, allocator);
    memcpy(out_array->data, array_to_copy->data, array_to_copy->num_items * array_to_copy->stride);
    out_array->num_items = array_to_copy->num_items;
#ifndef NDEBUG
    out_array->type_name = array_to_copy->type_name;
#endif
    return out_array;
}

void _dynamic_array_push_c_array(Dynamic_Array* dynamic_array, void* c_array, const u32 c_array_count)
{
    for (u32 i = 0; i < c_array_count; i++)
    {
        void* push_data = ((u8*)c_array + (dynamic_array->stride * i));
        dynamic_array_push(dynamic_array, push_data);
    }
}

bool dynamic_array_serialize(Dynamic_Array* array, FILE* fptr)
{
    MASSERT(array);
    MASSERT(fptr);

    fwrite(&array->stride, sizeof(array->stride), 1, fptr);
    fwrite(&array->num_items, sizeof(array->num_items), 1, fptr);
    fwrite(&array->capacity, sizeof(array->capacity), 1, fptr);
    fwrite(array->data, array->num_items * array->stride, 1, fptr);

    return true;
}


bool dynamic_array_deserialize(Dynamic_Array* array, FILE* fptr)
{
    MASSERT(array);
    MASSERT(array);
    MASSERT(fptr);

    fread(&array->stride, sizeof(array->stride), 1, fptr);
    fread(&array->num_items, sizeof(array->num_items), 1, fptr);
    fread(&array->capacity, sizeof(array->capacity), 1, fptr);
    fread(array->data, array->num_items * array->stride, 1, fptr);

    return true;
}

Dynamic_Array* _dynamic_array_create_heap_debug(u64 data_stride, u64 capacity, Heap_Allocator* heap_allocator,
                                                const char* type_name)
{
    Dynamic_Array* out_array = _dynamic_array_create_heap(data_stride, capacity, heap_allocator);
#ifndef NDEBUG
    out_array->type_name = type_name;
#endif
    return out_array;
}


Dynamic_Array* _dynamic_array_create_allocator_debug(u64 data_stride, u64 capacity, Allocator* allocator,
                                                     const char* type_name)
{
    Dynamic_Array* out_array = _dynamic_array_create_allocator(data_stride, capacity, allocator);
#ifndef NDEBUG
    out_array->type_name = type_name;
#endif
    return out_array;
}


void* _dynamic_array_get_debug(Dynamic_Array* array, u64 index, const char* type_name)
{
#ifndef NDEBUG
    if (strcmp(array->type_name, type_name) != 0)
    {
        MASSERT_MSG(false, "DYNAMIC ARRAY GET: WRONG TYPE");
    }
#endif
    return _dynamic_array_get(array, index);
}
