cmake_minimum_required(VERSION 3.16)

set(CL_TARGET "vita" CACHE STRING "Build target: vita | win32_hook | host_test")
option(CL_REFERENCE_TRACE_ONLY "Build original-game trace proxy without translated game code" OFF)
option(CL_PTR32_CONSISTENCY "Assert pointer token roundtrip/bounds on 64-bit host" OFF)
option(CL_VITA3K_SOAK_TEST "Build automated Vita3K all-stages soak test" OFF)

if(CL_TARGET STREQUAL "vita")
  if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    if(DEFINED ENV{VITASDK})
      set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "VitaSDK toolchain")
    else()
      message(FATAL_ERROR "VITASDK environment variable is not set")
    endif()
  endif()
endif()

project(chaos_legion_decomp C CXX)

if(CL_TARGET STREQUAL "vita")
  include("${VITASDK}/share/vita.cmake" REQUIRED)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CL_DECOMP_CORE_SOURCES
  src/framework/cl_trace.cpp
  src/framework/cl_resolve_miss.cpp
  src/cl_globals.cpp
  src/file_vfs/cl_file_io.cpp
  src/file_vfs/cl_file_obj.cpp
  src/file_vfs/cl_vfs_arena.cpp
  src/d3d8_render/cl_render_state.cpp
  src/d3d8_render/cl_tex_mgr.cpp
  src/d3d8_render/cl_d3d_mesh.cpp
  src/d3d8_render/cl_d3d_shaders.cpp
  src/d3d8_render/cl_d3d_scene.cpp
  src/d3d8_render/cl_high_w1.cpp
  src/d3d8_render/cl_high_w3.cpp
  src/framework/cl_d3d_util.cpp
  src/framework/cl_d3d_app.cpp
  src/framework/cl_game_loop.cpp
  src/framework/cl_stage_flow.cpp
  src/framework/cl_winmain.cpp
  src/config_save/cl_save_config.cpp
  src/config_save/cl_save_m6.cpp
  src/gameplay/cl_gameplay_m6c.cpp
  src/gameplay/cl_gameplay_w2.cpp
  src/gameplay/cl_gameplay_w3.cpp
  src/input/cl_input_mgr.cpp
  src/task/cl_task_sys.cpp
  src/hud_ui/cl_2d_sprite.cpp
  src/hud_ui/cl_hud.cpp
  src/hud_ui/cl_stage_ui.cpp
  src/title/cl_title_task.cpp
  src/cpc_anim/cl_cpc_loader.cpp
  src/cpc_anim/cl_cpc_anim.cpp
  src/stage/cl_stage_loader.cpp
  src/stage/cl_stage_collision.cpp
  src/stage/cl_camera_follow.cpp
  src/stage/cl_gcs_script.cpp
  src/player/cl_player_cloth.cpp
  src/player/cl_player_state.cpp
  src/enemy/cl_enemy_ai.cpp
  src/enemy/cl_enemy_sp_extra.cpp
  src/enemy/cl_boss_handlers_a.cpp
  src/enemy/cl_boss_handlers_b.cpp
  src/enemy/cl_boss_handlers_c.cpp
  src/legion/cl_legion.cpp
  src/legion/cl_legion_species.cpp
  src/fx/cl_fx_mgr.cpp
  src/sound/cl_sound.cpp
  src/movie/cl_movie.cpp
  thirdparty/stb_vorbis.c
)
set_source_files_properties(thirdparty/stb_vorbis.c PROPERTIES COMPILE_FLAGS "-w")

if(CL_TARGET STREQUAL "win32_hook")
  if(CL_REFERENCE_TRACE_ONLY)
    set(CL_HOOK_SOURCES src/framework/cl_trace.cpp)
  else()
    set(CL_HOOK_SOURCES ${CL_DECOMP_CORE_SOURCES} platform/win32_hook/win32_platform.cpp)
  endif()
  add_library(dinput8 SHARED
    ${CL_HOOK_SOURCES}
    platform/win32_hook/dllmain.cpp
    platform/win32_hook/hook_engine.cpp
    platform/win32_hook/dinput8.def
  )
  if(CL_REFERENCE_TRACE_ONLY)
    target_compile_definitions(dinput8 PRIVATE CL_REFERENCE_TRACE_ONLY)
  endif()
  set_target_properties(dinput8 PROPERTIES PREFIX "" OUTPUT_NAME "dinput8" SUFFIX ".dll")
  target_compile_definitions(dinput8 PRIVATE CL_WIN32_HOOK WIN32_LEAN_AND_MEAN)
  target_compile_options(dinput8 PRIVATE -O2 -Wall -Wextra -fno-exceptions -fno-rtti)
  target_include_directories(dinput8 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
    ${CMAKE_CURRENT_SOURCE_DIR}/platform/win32_hook
  )
  target_link_options(dinput8 PRIVATE -static -static-libgcc -static-libstdc++ -Wl,--enable-stdcall-fixup)
  target_link_libraries(dinput8 PRIVATE kernel32 user32 ole32)

elseif(CL_TARGET STREQUAL "vita")
  add_compile_options(
    -O3 -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard
    -ftree-vectorize -fno-math-errno -DNDEBUG
    -ffunction-sections -fdata-sections -fsigned-char -fno-strict-aliasing
    -Wall -Wextra -fno-exceptions -fno-rtti
  )
  add_executable(${PROJECT_NAME}
    ${CL_DECOMP_CORE_SOURCES}
    platform/vita/main_vita.cpp
    platform/vita/vita_platform_shim.cpp
    platform/vita/vita_cpu_placement.cpp
    platform/vita/d3d8_shim.cpp
    platform/vita/cl_trainer_ui.cpp
    ../src/renderer/d3d8_vita.cpp
    ../src/audio/dsound_vita.cpp
  )
  target_compile_definitions(${PROJECT_NAME} PRIVATE CL_VITA)
  if(CL_VITA3K_SOAK_TEST)
    target_compile_definitions(${PROJECT_NAME} PRIVATE CL_VITA3K_SOAK_TEST CL_STRICT_VA_MISS)
  endif()
  set(CL_VITAGL_OPT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../build_vitagl_opt" CACHE PATH
      "Optional project-private optimized vitaGL directory (built by tools/build_vitagl_opt.sh)")
  if(EXISTS "${CL_VITAGL_OPT_DIR}/libvitaGL.a")
    set(CL_VITAGL_TARGET "${CL_VITAGL_OPT_DIR}/libvitaGL.a")
    message(STATUS "Using project-private optimized vitaGL: ${CL_VITAGL_TARGET}")
    if(EXISTS "${CL_VITAGL_OPT_DIR}/include/vitaGL.h")
      target_include_directories(${PROJECT_NAME} BEFORE PRIVATE "${CL_VITAGL_OPT_DIR}/include")
    endif()
  else()
    set(CL_VITAGL_TARGET vitaGL)
    message(STATUS "Using system VitaSDK vitaGL (run tools/build_vitagl_opt.sh for NO_DEBUG+SINGLE_THREADED_GC+SHADER_CACHE)")
  endif()
  target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
    ${CMAKE_CURRENT_SOURCE_DIR}/platform/vita
    ${CMAKE_CURRENT_SOURCE_DIR}/../src
  )
  target_link_libraries(${PROJECT_NAME}
    ${CL_VITAGL_TARGET}
    vitashark
    SceShaccCgExt
    mathneon
    z
    SceDisplay_stub
    SceCtrl_stub
    SceAudio_stub
    SceGxm_stub
    SceSysmodule_stub
    SceKernelDmacMgr_stub
    SceTouch_stub
    SceAppMgr_stub
    SceAppUtil_stub
    SceAvPlayer_stub
    SceCommonDialog_stub
    ScePower_stub
    SceShaccCg_stub_weak
    taihen_stub
    m
    pthread
  )
  set(LIVEAREA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/platform/vita/sce_sys")
  if(NOT EXISTS "${LIVEAREA_DIR}/icon0.png"
     OR NOT EXISTS "${LIVEAREA_DIR}/pic0.png"
     OR NOT EXISTS "${LIVEAREA_DIR}/livearea/contents/bg.png"
     OR NOT EXISTS "${LIVEAREA_DIR}/livearea/contents/startup.png"
     OR NOT EXISTS "${LIVEAREA_DIR}/livearea/contents/template.xml")
    execute_process(
      COMMAND python3 "${CMAKE_CURRENT_SOURCE_DIR}/../tools/make_livearea.py"
              --out-dir "${LIVEAREA_DIR}"
      RESULT_VARIABLE LIVEAREA_RC
    )
    if(NOT LIVEAREA_RC EQUAL 0)
      message(FATAL_ERROR "tools/make_livearea.py failed with exit code ${LIVEAREA_RC}")
    endif()
  endif()
  execute_process(
    COMMAND python3 "${CMAKE_CURRENT_SOURCE_DIR}/../tools/make_livearea.py"
            --verify-only
            --out-dir "${LIVEAREA_DIR}"
    RESULT_VARIABLE LIVEAREA_VERIFY_RC
  )
  if(NOT LIVEAREA_VERIFY_RC EQUAL 0)
    message(FATAL_ERROR "tools/make_livearea.py --verify-only failed with exit code ${LIVEAREA_VERIFY_RC} (all sce_sys PNGs must be 8-bit indexed colormap)")
  endif()

  target_link_options(${PROJECT_NAME} PRIVATE
    -Wl,--defsym=__sce_headroom=0x10000
    -Wl,-u,sceUserMainThreadStackSize
    -Wl,-u,_newlib_heap_size_user
    -Wl,-u,sceLibcHeapSize
    -Wl,--gc-sections
    -Wl,--wrap=memcpy,--wrap=memmove,--wrap=memset
  )
  set(VITA_MKSFOEX_FLAGS "${VITA_MKSFOEX_FLAGS} -d ATTRIBUTE2=12")
  vita_create_self(${PROJECT_NAME}.self ${PROJECT_NAME} UNSAFE STRIPPED)
  vita_create_vpk(${PROJECT_NAME}.vpk "CHLG00002" ${PROJECT_NAME}.self
    VERSION "01.20"
    NAME "Chaos Legion Vita"
    FILE "${LIVEAREA_DIR}/icon0.png" sce_sys/icon0.png
    FILE "${LIVEAREA_DIR}/pic0.png" sce_sys/pic0.png
    FILE "${LIVEAREA_DIR}/livearea/contents/bg.png" sce_sys/livearea/contents/bg.png
    FILE "${LIVEAREA_DIR}/livearea/contents/startup.png" sce_sys/livearea/contents/startup.png
    FILE "${LIVEAREA_DIR}/livearea/contents/template.xml" sce_sys/livearea/contents/template.xml
  )

elseif(CL_TARGET STREQUAL "host_test")
  add_executable(test_decomp
    ${CL_DECOMP_CORE_SOURCES}
    unit_tests/test_decomp.cpp
  )
  target_compile_definitions(test_decomp PRIVATE CL_HOST_TEST CL_STRICT_VA_MISS CL_STRICT_HITBOX_GUARD)
  target_compile_options(test_decomp PRIVATE -O2 -Wall -Wextra -Werror -fsigned-char)
  target_include_directories(test_decomp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
  )

  add_executable(test_all_stages
    ${CL_DECOMP_CORE_SOURCES}
    unit_tests/test_all_stages.cpp
  )
  target_compile_definitions(test_all_stages PRIVATE CL_HOST_TEST CL_STRICT_VA_MISS CL_STRICT_HITBOX_GUARD)
  target_compile_options(test_all_stages PRIVATE -O2 -Wall -Wextra -Werror -fsigned-char)
  target_include_directories(test_all_stages PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
  )

  add_library(cl_decomp_host SHARED
    ${CL_DECOMP_CORE_SOURCES}
    unit_tests/emu_host_bridge.cpp
  )
  target_compile_definitions(cl_decomp_host PRIVATE CL_HOST_TEST CL_STRICT_VA_MISS)
  target_compile_options(cl_decomp_host PRIVATE -O2 -Wall -Wextra -Werror -fsigned-char)
  target_include_directories(cl_decomp_host PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
  )
endif()

if(CL_TARGET STREQUAL "host_test")
  add_executable(test_audit_infra unit_tests/test_audit_infra.cpp src/framework/cl_resolve_miss.cpp)
  target_include_directories(test_audit_infra PRIVATE include)
  target_compile_definitions(test_audit_infra PRIVATE CL_HOST_TEST CL_STRICT_VA_MISS)
  target_compile_options(test_audit_infra PRIVATE -Wall -Wextra -Werror)
endif()

if(CL_TARGET STREQUAL "host_test")
  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  enable_testing()
  add_test(NAME audit_infra COMMAND test_audit_infra)
  add_test(NAME determinism
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/check_determinism.py
      $<TARGET_FILE:test_decomp> --output ${CMAKE_CURRENT_BINARY_DIR}/determinism --runs 20)
  set_tests_properties(determinism PROPERTIES TIMEOUT 300 RUN_SERIAL TRUE)
  add_test(NAME unaligned_puns COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/check_unaligned_puns.py)
  add_test(NAME unaligned_puns_lint_tests COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/test_unaligned_puns.py)
  add_test(NAME trace_diff_format COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/test_trace_diff.py)
  add_test(NAME data_tables
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/check_data_tables.py --check)
  add_test(NAME data_tables_scanner_tests
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/test_data_tables.py)
  set_tests_properties(data_tables PROPERTIES TIMEOUT 120)
  add_test(NAME va_table_coverage
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/scan_va_tables.py --check)
  add_test(NAME global_overlaps
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/check_global_overlaps.py)
  add_test(NAME dropped_calls
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/check_dropped_calls.py)
  set_tests_properties(dropped_calls PROPERTIES TIMEOUT 120)
  add_custom_target(check_va_tables
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/scan_va_tables.py --check
    VERBATIM)
endif()

if(CL_TARGET STREQUAL "host_test" AND CL_PTR32_CONSISTENCY)
  foreach(t test_decomp test_all_stages cl_decomp_host)
    target_compile_definitions(${t} PRIVATE CL_PTR32_CONSISTENCY)
  endforeach()
endif()

if(CL_TARGET STREQUAL "host_test")
  add_executable(cl_trace_host EXCLUDE_FROM_ALL ${CL_DECOMP_CORE_SOURCES} unit_tests/test_all_stages.cpp)
  target_compile_definitions(cl_trace_host PRIVATE CL_HOST_TEST CL_STRICT_VA_MISS CL_TRACE_RUNNER)
  target_compile_options(cl_trace_host PRIVATE -O2 -Wall -Wextra -Werror -fsigned-char)
  target_include_directories(cl_trace_host PRIVATE include thirdparty)
endif()

if(CL_TARGET STREQUAL "host_test")
  add_executable(test_st03_render EXCLUDE_FROM_ALL ${CL_DECOMP_CORE_SOURCES} unit_tests/test_st03_render.cpp)
  target_compile_definitions(test_st03_render PRIVATE CL_HOST_TEST CL_STRICT_VA_MISS)
  target_compile_options(test_st03_render PRIVATE -O2 -Wall -Wextra -Werror -fsigned-char)
  target_include_directories(test_st03_render PRIVATE include thirdparty)
endif()

if(CL_TARGET STREQUAL "host_test")
  foreach(t test_decomp test_all_stages cl_decomp_host cl_trace_host test_st03_render)
    target_link_libraries(${t} PRIVATE ${CMAKE_DL_LIBS})
  endforeach()
endif()
