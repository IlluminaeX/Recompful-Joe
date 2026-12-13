# The wiikit runtime, included by the generated CMakeLists.txt.
#   wiikit_core  guest memory, dispatch, hooks, the address space above 0xC0000000
#   wiikit_stub  no hardware: tests that only call the game's own code
#   wiikit_hw    the Wii replaced: OS threads and interrupts, the hardware
#                registers, IOS, the renderer (SDL3, OpenGL 4.5), the audio
#                mixer and output (SDL3); with
#                wiiboot, the game boots
# A target links wiikit_core, one of stub/hw, then recomp.
set(_rt ${CMAKE_CURRENT_LIST_DIR})
add_library(wiikit_core OBJECT ${_rt}/core.cpp ${_rt}/mem.cpp ${_rt}/rso.cpp)
add_library(wiikit_stub OBJECT ${_rt}/services_stub.cpp)
add_library(wiikit_hw OBJECT ${_rt}/os.cpp ${_rt}/hw.cpp ${_rt}/memcard.cpp ${_rt}/gx.cpp ${_rt}/ios.cpp ${_rt}/sysconf.cpp
            ${_rt}/disc.cpp ${_rt}/boot.cpp ${_rt}/wpad.cpp ${_rt}/ax.cpp ${_rt}/audio.cpp
            ${_rt}/video.cpp ${_rt}/gxshader.cpp ${_rt}/gxtex.cpp ${_rt}/glyphs.cpp ${_rt}/achieve.cpp ${_rt}/overlay_text.cpp)
# RetroAchievements (casual), vendored: wiikit/third_party/rl-achievements (C, so C is enabled here)
enable_language(C)
set(_ra ${_rt}/../third_party/rl-achievements/sdk)
set(_rc ${_ra}/third_party/rcheevos/src)
file(GLOB _rc_src ${_rc}/runtime/*.c ${_rc}/util/*.c ${_rc}/client/*.c ${_rc}/api/*.c)
add_library(rl_achievements STATIC ${_ra}/src/rl_achievements.c ${_ra}/src/rl_ra.c ${_ra}/src/rl_ra_http.c
            ${_ra}/third_party/cjson/cJSON.c ${_rc_src}
            ${_rc}/hash/rc_hash.c ${_rc}/hash/rc_hash_rom.c ${_rc}/hash/rc_hash_disc.c ${_rc}/hash/rc_cdreader.c)
target_include_directories(rl_achievements PUBLIC ${_ra}/include ${_ra}/third_party/rcheevos/include
                           PRIVATE ${_ra}/third_party/rcheevos/src ${_ra}/third_party/cjson)
target_compile_definitions(rl_achievements PRIVATE RC_DISABLE_LUA RL_ACH_WITH_RA RC_CLIENT_SUPPORTS_HASH RC_HASH_NO_ENCRYPTED RC_HASH_NO_ZIP)
target_compile_options(rl_achievements PRIVATE -w)
if(WIN32)
  target_link_libraries(rl_achievements PUBLIC winhttp pthread)
else()
  target_link_libraries(rl_achievements PUBLIC pthread)
endif()
find_package(SDL3 REQUIRED CONFIG)
# overlay text: GDI on Windows (default), SDL3_ttf elsewhere; -DWIIKIT_SDL_TEXT=ON picks SDL3_ttf on Windows too
if(WIN32)
  option(WIIKIT_SDL_TEXT "draw the overlay text with SDL3_ttf instead of GDI" OFF)
else()
  set(WIIKIT_SDL_TEXT ON)
endif()
if(WIIKIT_SDL_TEXT)
  find_package(SDL3_ttf REQUIRED CONFIG)
  target_sources(wiikit_hw PRIVATE ${_rt}/overlay_text_sdl.cpp)
  target_compile_definitions(wiikit_hw PRIVATE WIIKIT_SDL_TEXT)
  target_link_libraries(wiikit_hw PUBLIC SDL3_ttf::SDL3_ttf)
endif()
target_link_libraries(wiikit_hw PUBLIC rl_achievements)
target_link_libraries(wiikit_hw PUBLIC SDL3::SDL3)
foreach(t wiikit_core wiikit_stub wiikit_hw)
  target_include_directories(${t} PUBLIC ${_rt})
endforeach()
add_executable(wiiboot ${_rt}/wiiboot.cpp)
target_link_libraries(wiiboot wiikit_core wiikit_hw recomp)
if(WIN32)
  target_link_libraries(wiiboot winmm gdi32)
endif()
