cmake_minimum_required(VERSION 3.31)
project(MadnessEngine C CXX) #cxx so that tracy works

set(CMAKE_C_STANDARD 11) #i like alignas() so its staying as 11, 99 if I really want the portability
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# only here for imgui
set(CMAKE_CXX_STANDARD 17)

#generate a compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_UNITY_BUILD ON) # UNITY BUILD
set(UNITY_BUILD_BATCH_SIZE 8)

# TODO: detects the compiler, google clanker generated this
#[[macro(detect_compilers)
    # Initialize all flags to FALSE
    set(COMPILER_IS_MSVC FALSE)
    set(COMPILER_IS_CLANG_CL FALSE)
    set(COMPILER_IS_CLANG FALSE)
    set(COMPILER_IS_APPLE_CLANG FALSE)
    set(COMPILER_IS_GCC FALSE)
    set(COMPILER_IS_INTEL FALSE)

    if(MSVC)
        # MSVC is true for both cl.exe and clang-cl.exe
        if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
            set(COMPILER_IS_CLANG_CL TRUE)
        else()
            set(COMPILER_IS_MSVC TRUE)
        endif()
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
        set(COMPILER_IS_APPLE_CLANG TRUE)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        set(COMPILER_IS_CLANG TRUE)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        set(COMPILER_IS_GCC TRUE)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Intel|IntelLLVM")
        set(COMPILER_IS_INTEL TRUE)
    endif()

    # Optional: Convenience flag for any GCC-like CLI (GCC, Clang, AppleClang)
    if(COMPILER_IS_GCC OR COMPILER_IS_CLANG OR COMPILER_IS_APPLE_CLANG)
        set(COMPILER_IS_GNU_LIKE TRUE)
    else()
        set(COMPILER_IS_GNU_LIKE FALSE)
    endif()
endmacro()]]

if (WIN32)
    set(PKG_CONFIG_EXECUTABLE "C:\\msys64\\mingw64\\bin\\pkg-config.exe")
endif ()


set(MADNESS_BUILD_TARGETS
        CORE_UNIT_TEST
        Madness_Reflection

        MadnessEngine_renderer
        MADNESSRENDERER

        MadnessPulse
        MADNESSPULSE

        Tetris


)

option(BUILD_TESTS "Build unit tests" OFF)
option(BUILD_RUN_EDITOR "Run Editor" OFF)


# COMPILER FLAGS #
#Windows
if (MSVC)
    #    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} /W4 /Wall /permissive- /Zi /fsanitize=address ")
    set(CMAKE_LINKER_FLAGS "${CMAKE_LINKER_FLAGS} /fsanitize=address ")
    add_compile_options(/wd4255) # disables function prototype warnings
    add_compile_options(/wd4464) # path contains '..'
    #    add_compile_options(/w14062) # warns about missing cases in switch statements
endif ()

#GCC/MINGW OR CLANG
if (CMAKE_C_COMPILER_ID STREQUAL "GNU" OR CMAKE_C_COMPILER_ID STREQUAL "Clang")

    #    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpeadantic -Wvla -Wfloat-equal -Werror=vla -Wswitch")
    #set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Waggregate-return -Wconversion") # additional compiler flags

    #LINUX
    #if(UNIX AND NOT CMAKE_C_COMPILER_ID STREQUAL "GNU") # for some reason gnu not working
    if (UNIX) # for some reason gnu not working
        #        https://www.jetbrains.com/help/clion/google-sanitizers.html#CompilerFlags
        #        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address")
        #        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=leak")
        #        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=thread")
        #        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=undefined")
        #        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=memory")
        #        set(CMAKE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")
        find_package(X11 REQUIRED)

    endif ()
    find_package(X11 REQUIRED)

endif ()

add_definitions(-DIMNODES_NAMESPACE=imnodes)


find_package(Vulkan REQUIRED)
find_package(OpenGL REQUIRED)
find_package(PkgConfig REQUIRED)

include_directories(${Vulkan_INCLUDE_DIRS})

include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR})
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/core/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/core/allocators/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/core/compiler/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/core/dsa/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/core/dsa_threaded/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/core/maths/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/core/memory/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/core/platform/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/core/serialization/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/editor/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/renderer/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/renderer/shaders)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/resource)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/resource/generated)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/Tetris)

#libs
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/cgltf-master)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/ufbx)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/freetype)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/imgui_lib)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/imgui_lib/dear_bindings-main)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/imgui_lib/dear_bindings-main/generated)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/imgui_lib/dear_bindings-main/generated/backends)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/imgui_lib/imgui)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/imgui_lib/imgui/backends)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/imgui_lib/imnodes)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/imgui_lib/imnodes/imnodes)


include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/MadnessPulse)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/MadnessPulse/ability)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/MadnessPulse/ability_components)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/MadnessPulse/AI)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/MadnessPulse/command)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/MadnessPulse/game_mode)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/MadnessPulse/unit_component)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/MadnessPulse/game_serialization)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/z_assets/)


include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/MadnessPulse/)
include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/Tetris/)

include_directories(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/lib/tracy_lib/tracy-0.14.1)


add_executable(Madness_Reflection
        core/build_core.h
        core/build_core.c
        lib/build_lib.c
        core/compiler/reflection_main.c
)


### GAME ###
add_executable(MadnessPulse
        unity_build_madness_pulse.c
        lib/build_lib.c
)
add_library(MADNESSPULSE SHARED
        unity_build_madness_pulse.c
        lib/build_lib.c
)

#Tetris
add_executable(Tetris
        unity_build_tetris.c
        lib/build_lib.c
)


### RENDERER ###

add_executable(MadnessEngine_renderer
        unity_build_renderer.c
        lib/build_lib.c
)
add_library(MADNESSRENDERER SHARED
        unity_build_renderer.c
        lib/build_lib.c
)


### CORE ###
add_executable(CORE_UNIT_TEST
        core/build_core.h
        core/build_core.c
        core/core_main.c
        lib/build_lib.c
)


if (WIN32)
    add_library(cimgui STATIC
            # Dear ImGui core
            lib/imgui_lib/imgui/imgui.cpp
            lib/imgui_lib/imgui/imgui_draw.cpp
            lib/imgui_lib/imgui/imgui_tables.cpp
            lib/imgui_lib/imgui/imgui_widgets.cpp
            lib/imgui_lib/imgui/imgui_demo.cpp

            # Original platform and renderer backends
            lib/imgui_lib/imgui/backends/imgui_impl_glfw.cpp
            lib/imgui_lib/imgui/backends/imgui_impl_win32.cpp
            lib/imgui_lib/imgui/backends/imgui_impl_vulkan.cpp

            # Generated C bindings
            lib/imgui_lib/dear_bindings-main/generated/dcimgui.cpp
            lib/imgui_lib/dear_bindings-main/generated/backends/dcimgui_impl_glfw.cpp
            lib/imgui_lib/dear_bindings-main/generated/backends/dcimgui_impl_win32.cpp
            lib/imgui_lib/dear_bindings-main/generated/backends/dcimgui_impl_vulkan.cpp


    )


endif ()
if (UNIX)
    add_library(cimgui STATIC
            # Dear ImGui core
            lib/imgui_lib/imgui/imgui.cpp
            lib/imgui_lib/imgui/imgui_draw.cpp
            lib/imgui_lib/imgui/imgui_tables.cpp
            lib/imgui_lib/imgui/imgui_widgets.cpp
            lib/imgui_lib/imgui/imgui_demo.cpp

            # Original platform and renderer backends
            lib/imgui_lib/imgui/backends/imgui_impl_glfw.cpp
            lib/imgui_lib/imgui/backends/imgui_impl_vulkan.cpp

            # Generated C bindings
            lib/imgui_lib/dear_bindings-main/generated/dcimgui.cpp
            lib/imgui_lib/dear_bindings-main/generated/backends/dcimgui_impl_glfw.cpp
            lib/imgui_lib/dear_bindings-main/generated/backends/dcimgui_impl_vulkan.cpp


    )


endif ()


set_target_properties(cimgui PROPERTIES
        UNITY_BUILD OFF
)
target_link_libraries(cimgui PUBLIC Vulkan::Vulkan glfw)


### CIMNODES ###
add_library(cimnodes STATIC
        lib/imgui_lib/cimnodes/cimnodes.cpp
        lib/imgui_lib/cimnodes/imnodes/imnodes.cpp
)
set_target_properties(cimnodes PROPERTIES UNITY_BUILD OFF)

# imnodes.cpp needs imgui.h / imgui_internal.h
target_include_directories(cimnodes PUBLIC
        ${CMAKE_SOURCE_DIR}/lib/imgui_lib/imnodes
        ${CMAKE_SOURCE_DIR}/lib/imgui_lib/imnodes/imnodes
        ${CMAKE_SOURCE_DIR}/lib/imgui_lib/imgui
        ${CMAKE_SOURCE_DIR}/lib/imgui_lib/dear_bindings-main/generated
)
target_compile_definitions(cimnodes PUBLIC IMNODES_NAMESPACE=imnodes)
target_compile_definitions(cimnodes PRIVATE CIMNODES_CPP_IMPL)
target_link_libraries(cimnodes PUBLIC cimgui)
### CIMNODES END###


# set options before add_subdirectory
# available options : TRACY_ENABLE , TRACY_LTO , TRACY_ON_DEMAND , TRACY_NO_BROADCAST , TRACY_NO_CODE_TRANSFER , ...
#NOTE: these are set within clions toolchain gui
#option ( TRACY_ENABLE " " ON )
#option ( TRACY_ON_DEMAND " " ON)
add_subdirectory(${CMAKE_SOURCE_DIR}/lib/tracy_lib/tracy-0.14.1)

add_subdirectory(${CMAKE_SOURCE_DIR}/lib/glfw-3.5.1)
set_target_properties(glfw PROPERTIES UNITY_BUILD OFF)
if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_definitions(glfw PRIVATE _GNU_SOURCE)
endif ()


if (WIN32)
    SET(MADNESS_WIN_LIBS
            Vulkan::Vulkan
            Tracy::TracyClient
            glfw
            OpenGL::GL
            cimgui
            cimnodes
            Xinput
            winmm
            ole32
            bcrypt
            dwmapi # wierd thing imgui needs
    )
    foreach (tgt IN LISTS MADNESS_BUILD_TARGETS)
        target_link_libraries(${tgt} PRIVATE ${MADNESS_WIN_LIBS})

        if (MSVC)
        target_compile_options(${tgt} PRIVATE /experimental:c11atomics)
        endif ()

    endforeach ()
endif ()
if (UNIX)
    SET(MADNESS_UNIX_LIBS
            Vulkan::Vulkan
            Tracy::TracyClient
            glfw
            OpenGL::GL
            cimgui
            cimnodes
            X11
            X11-xcb
            xcb
            m #linux math library
            pthread # required for tracy
            dl # required for tracy
    )
    foreach (tgt IN LISTS MADNESS_BUILD_TARGETS)
        target_link_libraries(${tgt} PRIVATE ${MADNESS_UNIX_LIBS})
    endforeach ()
endif ()


#target_link_libraries(MadnessEngine glfw ${GLFW_LIBRARIES} VULKAN::VULKAN)


#target_compile_definitions(MadnessEngine PRIVATE
#        $<$<CONFIG:Debug>:DEBUG_BUILD>
#        $<$<CONFIG:Release>:RELEASE_BUILD>
#)


#equivalent of above

foreach (tgt IN LISTS MADNESS_BUILD_TARGETS)
    target_compile_definitions(${tgt} PRIVATE
            $<$<CONFIG:Debug>:DEBUG_BUILD>
            $<$<CONFIG:Release>:RELEASE_BUILD>
    )
endforeach ()

set(CMAKE_CXX_FLAGS_PROFILING "${CMAKE_CXX_FLAGS_RELEASE} -PROFILE" CACHE STRING "")
set(CMAKE_C_FLAGS_PROFILING "${CMAKE_C_FLAGS_RELEASE} -PROFILE" CACHE STRING "")

# pretty sure the above does not work, if you want to check if we are in debug, refer to the examples below
#ifndef NDEBUG
#FATAL("WE DEBUGGING");
#else
#FATAL("WE RELEASING");
#endif


#Here because ill get .dll missing errors
# Force static linking approach for MinGW and only MinGW
if (MINGW)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++ -static")
endif ()


#i have this tied to left-ctrl+1, which runs the reflection build
#[[
add_custom_target(generate_reflection
        COMMAND $<TARGET_FILE:Madness_Reflection>
        DEPENDS Madness_Reflection
)

add_dependencies(MadnessPulse generate_reflection)]]

