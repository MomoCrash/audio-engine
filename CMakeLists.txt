cmake_minimum_required(VERSION 3.11.0)

project(AudioEngine VERSION 0.0.1)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


set(SRC_MIT
        src/main.cpp
        src/Audio/AudioChain/SubmixChannel.cpp
        src/Audio/AudioChain/AudioEngine.cpp
        src/Audio/AudioChain/AudioMixer.cpp
        src/Audio/AudioChain/MasteringChannel.cpp
        src/Audio/Sound.cpp
        src/Audio/AudioChain/AudioChannel.cpp
        src/Audio/Effects/VolumeMeter.cpp
        src/Audio/AudioChain/EffectChain.cpp
        src/Audio/Effects/MiniEQ.cpp
)
set(SRC_ETH
        src/Window.cpp
        src/UI/GUI.cpp
        src/UI/PlaylistUI.cpp
        src/UI/MixerUI.cpp
        src/UI/SampleUI.cpp
        src/UI/EffectUI.cpp
        src/UI/Visualizer.cpp
)
set(SRC_NOA
        include/Audio/SoundStream.h
        src/Audio/SoundStream.cpp
        src/Audio/SoundEffect.cpp
        src/Audio/Effects/Panomatic.cpp
        src/Audio/Effects/Spatializer.cpp
        src/Audio/Effects/MiniEQ.cpp
        src/Audio/Effects/Delay.cpp
        src/Audio/Effects/Tremolo.cpp
        src/Utils/Tweens.cpp
)

message(STATUS "APPLICATION SOURCES: ${SRC_MIT} ${SRC_ETH} ${SRC_NOA}")

add_subdirectory(external)

include_directories(include)

add_executable(AudioEngine ${SRC_MIT} ${SRC_ETH} ${SRC_NOA})
target_precompile_headers(AudioEngine PUBLIC include/pch.h)

target_link_libraries(AudioEngine PUBLIC External)

add_custom_command(
        TARGET AudioEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/Resources"
        "${CMAKE_BINARY_DIR}/bin/Resources"
)