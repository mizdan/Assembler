cmake_minimum_required(VERSION 3.22)
project(Assembler VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)
# Static MSVC runtime: the Windows plugin needs no Visual C++ redistributable.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
option(ASM_COPY_PLUGIN "Copy the VST3 into the system plugin folder after building" ON)

# Use a local JUCE checkout if given (-DJUCE_DIR=...), otherwise fetch JUCE from GitHub.
set(JUCE_DIR "" CACHE PATH "Path to a local JUCE checkout (fetched from GitHub if empty)")
if (JUCE_DIR AND EXISTS "${JUCE_DIR}/CMakeLists.txt")
  add_subdirectory(${JUCE_DIR} JUCE)
else()
  include(FetchContent)
  FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.12
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
endif()

juce_add_plugin(Assembler
  COMPANY_NAME "Assembler"
  PLUGIN_MANUFACTURER_CODE Asmb
  PLUGIN_CODE Asm2
  FORMATS VST3 Standalone
  PRODUCT_NAME "ASM-2 Assembler"
  IS_SYNTH TRUE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS FALSE
  COPY_PLUGIN_AFTER_BUILD ${ASM_COPY_PLUGIN})

target_sources(Assembler PRIVATE
  Source/PluginProcessor.cpp
  Source/PluginEditor.cpp)

target_compile_definitions(Assembler PUBLIC
  JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(Assembler
  PRIVATE juce::juce_audio_utils
  PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags)
