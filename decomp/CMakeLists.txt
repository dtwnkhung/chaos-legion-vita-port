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

project(chaos_legion_decomp C CXX)

if(CL_TARGET STREQUAL "vita")
  include("${VITASDK}/share/vita.cmake" REQUIRED)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CL_DECOMP_CORE_SOURCES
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
  src/legion/cl_legion.cpp
  src/fx/cl_fx_mgr.cpp
  src/sound/cl_sound.cpp
  src/movie/cl_movie.cpp
  thirdparty/stb_vorbis.c
)
set_source_files_properties(thirdparty/stb_vorbis.c PROPERTIES COMPILE_FLAGS "-w")

if(CL_TARGET STREQUAL "win32_hook")
  add_library(dinput8 SHARED
    ${CL_DECOMP_CORE_SOURCES}
    platform/win32_hook/dllmain.cpp
    platform/win32_hook/hook_engine.cpp
    platform/win32_hook/win32_platform.cpp
    platform/win32_hook/dinput8.def
  )
  set_target_properties(dinput8 PROPERTIES PREFIX "" OUTPUT_NAME "dinput8" SUFFIX ".dll")
  target_compile_definitions(dinput8 PRIVATE CL_WIN32_HOOK WIN32_LEAN_AND_MEAN)
  target_compile_options(dinput8 PRIVATE -O2 -Wall -Wextra -fno-exceptions -fno-rtti)
  target_include_directories(dinput8 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
    ${CMAKE_CURRENT_SOURCE_DIR}/platform/win32_hook
  )
  target_link_options(dinput8 PRIVATE -static-libgcc -static-libstdc++ -Wl,--enable-stdcall-fixup)
  target_link_libraries(dinput8 PRIVATE kernel32 user32 ole32)

elseif(CL_TARGET STREQUAL "vita")
  add_compile_options(
    -O3 -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard
    -ftree-vectorize -fno-math-errno -DNDEBUG
    -ffunction-sections -fdata-sections
    -Wall -Wextra -fno-exceptions -fno-rtti
  )
  add_executable(${PROJECT_NAME}
    ${CL_DECOMP_CORE_SOURCES}
    platform/vita/main_vita.cpp
    platform/vita/vita_platform_shim.cpp
    platform/vita/d3d8_shim.cpp
    platform/vita/cl_trainer_ui.cpp
    ../src/renderer/d3d8_vita.cpp
    ../src/audio/dsound_vita.cpp
  )
  target_compile_definitions(${PROJECT_NAME} PRIVATE CL_VITA)
  target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
    ${CMAKE_CURRENT_SOURCE_DIR}/platform/vita
    ${CMAKE_CURRENT_SOURCE_DIR}/../src
  )
  target_link_libraries(${PROJECT_NAME}
    vitaGL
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
    -Wl,--gc-sections
    -Wl,--wrap=memcpy,--wrap=memmove,--wrap=memset
  )
  vita_create_self(${PROJECT_NAME}.self ${PROJECT_NAME} UNSAFE)
  vita_create_vpk(${PROJECT_NAME}.vpk "CHLG00002" ${PROJECT_NAME}.self
    VERSION "00.01"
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
  target_compile_definitions(test_decomp PRIVATE CL_HOST_TEST)
  target_compile_options(test_decomp PRIVATE -O2 -Wall -Wextra -Werror)
  target_include_directories(test_decomp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
  )

  add_library(cl_decomp_host SHARED
    ${CL_DECOMP_CORE_SOURCES}
    unit_tests/emu_host_bridge.cpp
  )
  target_compile_definitions(cl_decomp_host PRIVATE CL_HOST_TEST)
  target_compile_options(cl_decomp_host PRIVATE -O2 -Wall -Wextra -Werror)
  target_include_directories(cl_decomp_host PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
  )
endif()
