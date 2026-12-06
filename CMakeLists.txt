cmake_minimum_required(VERSION 3.16)

set(CL_TARGET "vita" CACHE STRING "Build target: vita | win32_hook | host_test")

if(CL_TARGET STREQUAL "vita")
  if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    if(DEFINED ENV{VITASDK})
      set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "VitaSDK toolchain")
    else()
      message(FATAL_ERROR "VITASDK environment variable is not set")
    endif()
  endif()
endif()

project(chaos_legion_vita C CXX)

if(CL_TARGET STREQUAL "host_test")
  enable_testing()
endif()

add_subdirectory(decomp)
