cmake_minimum_required(VERSION 3.8)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

project(dnqol)
# cmake_policy(SET CMP0069 NEW)
# set(CMAKE_POLICY_DEFAULT_CMP0069 NEW)
# set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)

# Checks what generator being used
set(USED_CMAKE_GENERATOR "${CMAKE_GENERATOR}" CACHE STRING "Expose CMAKE_GENERATOR" FORCE)

# Create export compile commands
if(USED_CMAKE_GENERATOR MATCHES "Ninja" OR USED_CMAKE_GENERATOR MATCHES "MinGW Makefiles")
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()
# https://cmake.org/cmake/help/latest/variable/CMAKE_LANG_COMPILER_ID.html
# Do not use cmake or compiler flto if doing a objdump else empty

# Disable other architectures
set(ASMJIT_NO_FOREIGN TRUE)
set(ASMJIT_NO_AARCH64 TRUE)

# -Wl,-s causes Wacatac, need to manual llvm-strip -s .dll
set(COMMON_FLAGS "-O3 -flto=full -fPIE -pie -ffp-model=strict -march=x86-64-v2 -fuse-ld=lld -DNDEBUG -static -fno-delete-null-pointer-checks -fomit-frame-pointer -fdata-sections -ffunction-sections")

set(CMAKE_C_FLAGS "${COMMON_FLAGS} -fno-exceptions -fno-asynchronous-unwind-tables -fno-unwind-tables")
set(CMAKE_CXX_FLAGS "${COMMON_FLAGS} -fvisibility=hidden -fvisibility-inlines-hidden -fno-rtti")

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU")
  set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -falign-functions=16 -falign-labels=16 -falign-loops=16 -falign-jumps=16")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -falign-functions=16 -falign-labels=16 -falign-loops=16 -falign-jumps=16")
endif()
if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -femulated-tls -pthread -falign-functions=16 -falign-loops=16")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -femulated-tls -pthread -falign-functions=16 -falign-loops=16")
endif()

# set(CMAKE_C_FLAGS "-Og -msse4.2 -mlzcnt -mbmi -static")
# set(CMAKE_CXX_FLAGS "-Og -msse4.2 -mlzcnt -mbmi -static")
# if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
#     set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -femulated-tls -pthread")
#     set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -femulated-tls -pthread")
# endif()
# https://stackoverflow.com/questions/67999371/how-to-use-clang-tidy-in-cmake
# if(clang) add -femulated-tls for std::call_once and -pthread for pthread



add_library(dnqol SHARED
            src/main.cpp
            src/main.hpp
            src/dllmain.cpp
            src/thread.cpp
            src/thread.hpp
            src/autologin.cpp
            src/autologin.hpp
            src/fpslimit.cpp
            src/fpslimit.hpp
            src/wrap.cpp
            src/proxy.cpp
            src/proxy.def
            src/config/config.cpp
            src/misc/autoclick.cpp
            src/camera/freecam.cpp
            src/camera/freecam.hpp
            src/camera/fov.cpp
            src/camera/fov.hpp
            src/camera/cameraaccel.cpp
            src/camera/cameraaccel.hpp)

set(imgui "${CMAKE_CURRENT_SOURCE_DIR}/lib/imgui")
set(kiero "${CMAKE_CURRENT_SOURCE_DIR}/lib/kiero")
set(minhook "${CMAKE_CURRENT_SOURCE_DIR}/lib/minhook")
set(pattern "${CMAKE_CURRENT_SOURCE_DIR}/lib/pattern16")
set(ini "${CMAKE_CURRENT_SOURCE_DIR}/lib/ini")
set(detours "${CMAKE_CURRENT_SOURCE_DIR}/lib/detours")
set(polyhook "${CMAKE_CURRENT_SOURCE_DIR}/lib/polyhook")

add_subdirectory(${imgui})
add_subdirectory(${kiero})
add_subdirectory(${minhook})
add_subdirectory(${detours})
add_subdirectory(${polyhook})
add_subdirectory(${ini})


target_compile_options(dnqol PRIVATE -Wall -Wextra -Wshadow -Wnon-virtual-dtor -Wpedantic -Wold-style-cast -Wcast-align -Wunused -Woverloaded-virtual -Wpedantic -Wconversion -Wsign-conversion -Wmisleading-indentation -Wduplicated-cond -Wduplicated-branches -Wlogical-op -Wnull-dereference -Wuseless-cast -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough -Weffc++)
# Remove warnings for third party libraries
target_compile_options(PolyHook_2 PRIVATE -w)
target_compile_options(asmjit PRIVATE -w)
target_compile_options(asmtk PRIVATE -w)
target_compile_options(Zycore PRIVATE -w)
target_compile_options(Zydis PRIVATE -w)
target_compile_options(detours PRIVATE -w)
target_compile_options(kiero PRIVATE -w)


target_include_directories(dnqol SYSTEM PRIVATE ${kiero})
target_include_directories(dnqol SYSTEM PRIVATE ${imgui})
target_include_directories(dnqol SYSTEM PRIVATE ${minhook})
target_include_directories(dnqol SYSTEM PRIVATE ${pattern})
target_include_directories(dnqol INTERFACE ${ini})
target_include_directories(dnqol SYSTEM PRIVATE ${detours})
target_include_directories(dnqol SYSTEM PRIVATE ${polyhook})

# TIL, names here needs to be same on project name on the cmake
# ex. libPolyHook_2.a should be
# target_link_libraries(dnqol PRIVATE PolyHook_2)
#
target_link_libraries(dnqol PRIVATE kiero)
target_link_libraries(dnqol PRIVATE imgui)
target_link_libraries(dnqol PRIVATE minhook)
target_link_libraries(dnqol PRIVATE detours)
target_link_libraries(dnqol PRIVATE PolyHook_2)
target_link_libraries(dnqol PRIVATE dwmapi)
target_link_libraries(dnqol PRIVATE d3dcompiler)
target_link_libraries(dnqol PRIVATE winmm)
target_link_libraries(dnqol PRIVATE wintrust)
target_link_libraries(dnqol PRIVATE mINI)

target_link_libraries(dnqol PRIVATE "-Wl,--wrap=strlen")
target_link_libraries(dnqol PRIVATE "-Wl,--wrap=strcmp")
target_link_libraries(dnqol PRIVATE "-Wl,--wrap=strstr")
target_link_libraries(dnqol PRIVATE "-Wl,--wrap=memcmp")
target_link_libraries(dnqol PRIVATE "-Wl,--wrap=Sleep")
target_link_options(dnqol PRIVATE -Wl,--gc-sections)

set_target_properties(dnqol PROPERTIES PREFIX "")
set_target_properties(dnqol PROPERTIES OUTPUT_NAME "ddraw")

set(dll_path "${CMAKE_CURRENT_BINARY_DIR}/ddraw.dll")
set(zip_path "${CMAKE_CURRENT_BINARY_DIR}/dnqol.zip")

add_custom_command(TARGET dnqol POST_BUILD COMMAND llvm-strip -s ${dll_path})
add_custom_command(TARGET dnqol POST_BUILD COMMAND tar -a -c -f ${zip_path} ${dll_path})
