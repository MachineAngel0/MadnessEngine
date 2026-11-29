
//CORE - Allocators
#include "../core/allocators/allocator.c"
#include "../core/allocators/stack_allocator.c"
#include "../core/allocators/heap_allocator.c"
#include "../core/allocators/pool_allocator.c"
#include "../core/allocators/tagged_frame_allocator.c"
#include "../core/allocators/free_list.c"
//CORE - DSA
#include "../core/dsa/array.c"
#include "../core/dsa/b_tree_red_black.c"
#include "../core/dsa/binary_tree.c"
#include "../core/dsa/darray.c"
#include "../core/dsa/hash_map.c"
#include "../core/dsa/hash_set.c"
#include "../core/dsa/hash_table.c"
#include "../core/dsa/heap.c"
#include "../core/dsa/linked_list.c"
#include "../core/dsa/stack.c"
#include "../core/dsa/str.c"
#include "../core/dsa/str_builder.c"
#include "../core/dsa/ring_queue.c"


//MATHS
#include "../core/maths/transforms.c"
#include "../core/c_string.c"



//CORE - MEMORY
#include "../core/memory/memory_system.c"


//CORE - SUBSYSTEMS
#include "../core/platform/event.c"
#include "../core/platform/input.c"

//CORE - PLATFORM

#include "../core/color_asci.c"
#include "../core/logger.c"
#include "../core/platform/audio.c"
#include "../core/platform/clock.c"
#include "../core/platform/filesystem.c"
#if MPLATFORM_WINDOWS
#include "../core/platform/platform_win32.c"
#include "../core/platform/platform_memory_win32.c"
#include "../core/platform/filesystem_win32.c"
#include "../core/platform/gamepad_win32_xinput.c"
#include "../core/platform/thread_win32.c"
#elif MPLATFORM_LINUX
#include "../core/platform/platform_linux.c"
#include "../core/platform/platform_memory_linux.c"
#include "../core/platform/filesystem_linux.c"
// #include "../core/platform/platform_linux_wayland.c"
#include "../core/platform/platform_linux_x11.c"
#include "../core/platform/gamepad_linux.c"
#include "../core/platform/thread_linux.c"

#endif
#include "../core/platform/job_system.c"



//CORE - SERIALIZATION
#include "../core/serialization/network_serialization.c"
#include "../core/serialization/file_serialization.c"
#include "../core/serialization/madness_txt.c"
#include "../core/serialization/UUID.c"

//CORE - Compiler
#include "../core/compiler/madness_lexer.c"
#include "../core/compiler/reflection_system.c"


#include "unit_test.c"
