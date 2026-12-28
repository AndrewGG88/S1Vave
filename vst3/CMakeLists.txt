cmake_minimum_required(VERSION 3.22)

if(APPLE)
    if(NOT CMAKE_OSX_ARCHITECTURES)
        set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Build universal macOS binaries" FORCE)
    endif()
    if(NOT CMAKE_OSX_DEPLOYMENT_TARGET)
        set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS deployment target" FORCE)
    endif()
endif()

project(S1VaveVST3 VERSION 3.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    add_subdirectory(JUCE)
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../s2vave-vst3/JUCE/CMakeLists.txt")
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../s2vave-vst3/JUCE" "${CMAKE_CURRENT_BINARY_DIR}/JUCE")
else()
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        8.0.18-security
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

add_library(s2vave_dsp STATIC
    src/s2_engine.c
    src/slots/s2_slot_meta.c
    src/slots/s2_slot_0.c
    src/slots/s2_slot_1.c
    src/slots/s2_slot_2.c
    src/slots/s2_slot_3.c
    src/slots/s2_slot_4.c
    src/slots/s2_slot_5.c
    src/slots/s2_slot_6.c
    src/slots/s2_slot_7.c
    src/slots/s2_slot_8.c
    src/slots/s2_slot_9.c
    src/slots/s2_slot_10.c
    src/slots/s2_slot_11.c
    src/slots/s2_slot_12.c
    src/slots/s2_slot_13.c
    src/slots/s2_slot_14.c
    src/slots/s2_slot_15.c
    src/slots/s2_slot_16.c
    src/slots/s2_slot_17.c
    src/slots/s2_slot_18.c
    src/slots/s2_slot_19.c
    src/slots/s2_slot_20.c
    src/slots/s2_slot_21.c
    src/slots/s2_slot_22.c
    src/slots/s2_slot_23.c
    src/slots/s2_slot_24.c
    src/slots/s2_slot_25.c
    src/slots/s2_slot_26.c
    src/slots/s2_slot_27.c
    src/slots/s2_slot_28.c
    src/slots/s2_slot_29.c
    src/slots/s2_slot_30.c
    src/slots/s2_slot_31.c
)
target_include_directories(s2vave_dsp
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src/dsp_override"
        "${CMAKE_CURRENT_SOURCE_DIR}/../firmware/src"
)
set_target_properties(s2vave_dsp PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    POSITION_INDEPENDENT_CODE ON
)
if(MSVC)
    target_compile_options(s2vave_dsp PRIVATE /O2 /W2 /wd4244 /wd4267 /wd4305 /wd4018 /wd4146)
else()
    target_compile_options(s2vave_dsp PRIVATE -O2 -Wall -Wno-unused-function -Wno-unused-variable -Wno-unused-but-set-variable)
endif()

if(APPLE)
    set(S1VAVE_FORMATS VST3 AU Standalone)
else()
    set(S1VAVE_FORMATS VST3 Standalone)
endif()

juce_add_plugin(S1Vave
    COMPANY_NAME "Andrew GG"
    BUNDLE_ID "com.andrewgg.s1vave"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE S1Vv
    PLUGIN_CODE S1v3
    FORMATS ${S1VAVE_FORMATS}
    VST3_CATEGORIES "Instrument" "Synth"
    PRODUCT_NAME "S1Vave"
)

target_sources(S1Vave PRIVATE
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
    src/Fm1SysEx.cpp
    src/S2LookAndFeel.cpp
    src/CurveDisplays.cpp
    src/SequencerPanel.cpp
    src/KeyboardBar.cpp
)

target_include_directories(S1Vave PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_compile_definitions(S1Vave PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_compile_features(S1Vave PRIVATE cxx_std_17)

target_link_libraries(S1Vave
    PRIVATE
        s2vave_dsp
        juce::juce_audio_utils
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)
