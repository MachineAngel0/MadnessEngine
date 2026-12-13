//NOTE: the order here literally does not matter, only in the c file

//C- STD library
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


//CORE - Top Level
#include "../core/defines.h"
#include "../core/unit_test.h"
#include "../core/color_asci.h"
#include "../core/logger.h"
#include "../core/asserts.h"
#include "../core/profiler.h"


//CORE - Allocators

#include "../core/allocators/allocator.h"
#include "../core/allocators/stack_allocator.h"
#include "../core/allocators/heap_allocator.h"
#include "../core/allocators/pool_allocator.h"
#include "../core/allocators/allocator_malloc.h"
#include "../core/allocators/allocator_segregated_list.h"
#include "../core/allocators/tagged_frame_allocator.h"
#include "../core/allocators/free_list.h"
#include "../core/allocators/virtual_allocator.h"
//CORE - DSA
#include "../core/dsa/array.h"
#include "../core/dsa/b_tree_red_black.h"
#include "../core/dsa/binary_tree.h"
#include "../core/dsa/darray.h"
#include "../core/dsa/dsa_utility.h"
#include "../core/dsa/hash_map.h"
#include "../core/dsa/hash_set.h"
#include "../core/dsa/hash_table.h"
#include "../core/dsa/heap.h"
#include "../core/dsa/linked_list.h"
#include "../core/dsa/stack.h"
#include "../core/dsa/str.h"
#include "../core/dsa/str_builder.h"
#include "../core/dsa/ring_queue.h"

#include "../core/dsa/unions.h"

//CORE - DSA Threaded
#include "../core/dsa_threaded/work_steal_queue.h"

//MATH
#include "../core/maths/math_types.h"
#include "../core/misc_util.h"
#include "../core/maths/math_lib.h"
#include "../core/maths/transforms.h"
#include "../core/maths/bezier.h"
#include "../core/maths/capsule.h"

#include "../core/c_string.h"

//CORE - MEMORY
#include "../core/memory/memory_system.h"

//CORE - Compiler
#include "../core/compiler/reflection_types.h"
#include "../core/compiler/madness_lexer.h"
#include "../core/compiler/reflection_system.h"


//CORE - SERIALIZATION
#include "../core/serialization/network_serialization.h"
#include "../core/serialization/file_serialization.h"
#include "../core/serialization/madness_txt.h"
#include "../core/serialization/runtime_registry.h"
#include "../core/serialization/UUID.h"
#include "../core/serialization/bit_manipulation.h"



//CORE - SUBSYSTEMS
#include "../core/platform/event.h"
#include "../core/platform/input.h"


//CORE - PLATFORM
#include "../core/platform/audio.h"
#include "../core/platform/clock.h"
#include "../core/platform/gamepad.h"
#include "../core/platform/platform.h"
#include "../core/platform/platform_memory.h"
#include "../core/platform/filesystem.h"
#include "../core/platform/thread_madness.h"
#include "../core/platform/job_system.h"









