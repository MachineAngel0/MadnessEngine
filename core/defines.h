#ifndef DEFINES_H
#define DEFINES_H


#include <stdint.h>
#include <stdbool.h>

// Unsigned int types.
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

// Signed int types.
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;
// Floating point types
typedef float f32;
typedef double f64;

// Boolean types
typedef uint32_t b32;


// Properly define static assertions.
#if defined(__clang__) || defined(__gcc__) || defined(__GNUC__)
#define STATIC_ASSERT _Static_assert // would use this if not using c11, c99 this needs to be used
#else
#define STATIC_ASSERT static_assert
#endif

// Ensure all types are of the correct size.
STATIC_ASSERT(sizeof(u8) == 1, "Expected u8 to be 1 byte.");
STATIC_ASSERT(sizeof(u8) == 1, "Expected u8 to be 1 byte.");
STATIC_ASSERT(sizeof(u16) == 2, "Expected u16 to be 2 bytes.");
STATIC_ASSERT(sizeof(u32) == 4, "Expected u32 to be 4 bytes.");
STATIC_ASSERT(sizeof(u64) == 8, "Expected u64 to be 8 bytes.");

STATIC_ASSERT(sizeof(s8) == 1, "Expected s8 to be 1 byte.");
STATIC_ASSERT(sizeof(s16) == 2, "Expected s16 to be 2 bytes.");
STATIC_ASSERT(sizeof(s32) == 4, "Expected s32 to be 4 bytes.");
STATIC_ASSERT(sizeof(s64) == 8, "Expected s64 to be 8 bytes.");

STATIC_ASSERT(sizeof(f32) == 4, "Expected f32 to be 4 bytes.");
STATIC_ASSERT(sizeof(f64) == 8, "Expected f64 to be 8 bytes.");

#define MADNESS_DEFAULT_STRUCT {0}
#define BITFLAG(x) (1 << (x))

#define PACKED_STRUCT __attribute__((packed))


//easy lookups
#define KB_SIZE 1024ULL
#define MB_SIZE 1024ULL * 1024ULL
#define GB_SIZE 1024ULL * 1024ULL * 1024ULL
#define TB_SIZE 1024ULL * 1024ULL * 1024ULL * 1024ULL

#define BYTES_M(x) (x) // bytes
#define KB(x) (1024ULL * x) // kilobytes
#define MB(x) (1024ULL * KB(x)) // megabytes
#define GB(x) (1024ULL * MB(x)) //gigabytes
#define TB(x) (1024ULL * GB(x)) // terabyte, should never need this

#define MADNESS_MAX_PATH 255


// build type queries
bool app_is_debug_build()
{
#ifdef DEBUG_BUILD
    return true;
#endif
    return false;
}

bool app_is_release_build()
{
#ifdef RELEASE_BUILD
    return true;
#endif
    return false;
}


// Platform detection
#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#define MPLATFORM_WINDOWS 1
#ifndef _WIN64
#error "64-bit is required on Windows!"
#endif
#elif defined(__linux__) || defined(__gnu_linux__)
// Linux OS
#define MPLATFORM_LINUX 1
#if defined(__ANDROID__)
#define MPLATFORM_ANDROID 1
#endif
#elif defined(__unix__)
// Catch anything not caught by the above.
#define MPLATFORM_UNIX 1
#elif defined(_POSIX_VERSION)
// Posix
#define MPLATFORM_POSIX 1
#elif __APPLE__
// Apple platforms
#define MPLATFORM_APPLE 1
#include <TargetConditionals.h>
#if TARGET_IPHONE_SIMULATOR
// iOS Simulator
#define MPLATFORM_IOS 1
#define MPLATFORM_IOS_SIMULATOR 1
#elif TARGET_OS_IPHONE
#define MPLATFORM_IOS 1
// iOS device
#elif TARGET_OS_MAC
// Other kinds of Mac OS
#else
#error "Unknown Apple platform"
#endif
#else
#error "Unknown platform!"
#endif


// Toolchain detection
#if defined(_MSC_VER) // MSVC
#define MTOOLCHAIN_MSVC 1
#elif defined(__clang__) // Clang
#define MTOOLCHAIN_CLANG 1
#elif defined(__GNUC__) // GCC
#define MTOOLCHAIN_GCC 1
#else
#error "Unsupported compiler"
#endif

static inline void print_toolchain()
{
    printf("COMPILER TYPE: ");
#if MTOOLCHAIN_MSVC
    printf("MTOOLCHAIN_MSVC\n");
#endif
#if MTOOLCHAIN_CLANG
    printf("MTOOLCHAIN_CLANG\n");
#endif
#if MTOOLCHAIN_GCC
    printf("MTOOLCHAIN_GCC\n");
#endif

}



#define MEXPORT //defining this by default
#ifdef MEXPORT
// Exports
#    ifdef _MSC_VER
#        define MAPI __declspec(dllexport)
#    else
#        define MAPI __attribute__((visibility("default")))
#    endif
#else
// Imports
#    ifdef _MSC_VER
/** @brief Import/export qualifier */
#        define MAPI __declspec(dllimport)
#    else
/** @brief Import/export qualifier */
#        define MAPI
#    endif
#endif

//forcing inline
#if defined(__clang__) || defined(__gcc__)
#define MINLINE __attribute__((always_inline)) inline
#define MNOINLINE __attribute__((noinline))
#elif defined(_MSC_VER)
#define MINLINE __forceinline
#define MNOINLINE __declspec(noinline)
#else
#define MINLINE static inline
#define MNOINLINE
#endif

// #ifdef _MSC_VER
// #define MINLINE __forceinline
// #define MNOINLINE __declspec(noinline)
// #else
// #define MINLINE static inline
// #define MNOINLINE
// #endif

#if MPLATFORM_WINDOWS
#elif MPLATFORM_LINUX
#endif



#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L //c23
#define NODISCARD [[nodiscard]]
#elif MTOOLCHAIN_GCC ||MTOOLCHAIN_CLANG
#define NODISCARD __attribute__((warn_unused_result))
#elif MTOOLCHAIN_MSVC
#include <sal.h>
#define NODISCARD _Check_return_
#else
#define NODISCARD
#endif


//TODO: the defer macro

#define macro_var(name) concat(name, __LINE__)
#define defer(start, end) for ( \
    int macro_var(_i_) = (start, 0); \
    !macro_var(_i_); \
    (macro_var(_i_) += 1), end)

// defer example
// #define gui(gui_begin, gui_end())
// gui{...}

// file = file_open()
// scope(file_close()) {...}


#endif //DEFINES_H
