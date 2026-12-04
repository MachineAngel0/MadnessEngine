#ifndef STACK_H
#define STACK_H



typedef struct stack
{
    void* data; //pointer to where the data starts
    u64 num_items; // current/top index in our array
    u64 stride; // size/stride of each  data
    u64 capacity; // size of the array
} stack;

#define STACK_TYPE(type) stack


//Arena can be NULL
stack* stack_create(u64 stride, u64 capacity, Allocator* allocator);

/*
#define stack_create(type, capacity, allocator)\
        _stack_create(sizeof(type), capacity, allocator);

 */


//not worth it
// #define STACK_CREATE (arena, type, capacity) stack_create_arena(arena, sizeof(type), capacity)

void stack_free(stack* s, Allocator* allocator);

void stack_clear(stack* s);

void stack_copy(stack* dest, const stack* src);

bool stack_is_empty(const stack* s);

bool stack_is_full(const stack* s);

void stack_push(stack* s, const void* data);

void* stack_pop_(stack* s);

//doesn't return the top element when popping
void stack_pop_discard(stack* s);

// Peek element
void* stack_top_(stack* s);


#define stack_top(s, type)\
    (*(type*)stack_top_((s)))

#define stack_pop(s, type) \
    (*(type*)stack_pop_((s)))

//dont use this unless you have to
void* stack_get(stack* s, u32 index);


u64 stack_size(const stack* s);

//clears the stack, just sets the num_items = 0
void stack_empty(stack* s);


void stack_print(const stack* s, void (*print_func)(void*));

void stack_test(void);

#endif //STACK_H
