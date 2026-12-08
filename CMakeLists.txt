cmake_minimum_required(VERSION 3.22)
project(Subvox VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set -DSUBVOX_JUCE_DIR=/path/to/JUCE to use a local JUCE checkout, otherwise JUCE 8.0.6 is downloaded.
if(SUBVOX_JUCE_DIR)
    add_subdirectory(${SUBVOX_JUCE_DIR} JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.6
        GIT_SHALLOW ON)
    FetchContent_MakeAvailable(JUCE)
endif()

juce_add_plugin(Subvox
    COMPANY_NAME "Subvox"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    PLUGIN_MANUFACTURER_CODE Sbvx
    PLUGIN_CODE Sbv1
    FORMATS VST3 Standalone
    VST3_CATEGORIES Fx
    PRODUCT_NAME "Subvox")

target_sources(Subvox PRIVATE
    Source/Params.h
    Source/Presets.h
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp)

target_compile_definitions(Subvox PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(Subvox
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

# Optional DSP smoke test: cmake --build . --target SubvoxTests
juce_add_console_app(SubvoxTests PRODUCT_NAME "SubvoxTests")
target_sources(SubvoxTests PRIVATE Tests.cpp Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_definitions(SubvoxTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=1)
target_link_libraries(SubvoxTests PRIVATE juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
