
cmake_minimum_required(VERSION 3.22)


project(AUDIO_PLUGIN_EXAMPLE VERSION 1.0.0)

set(JUCE_DIR "/home/hrabar/JUCE")

add_subdirectory(${JUCE_DIR} JUCE)


juce_add_plugin(AudioPluginExample
    # VERSION ...                               # Set this if the plugin version is different to the project version
    # ICON_BIG ...                              # ICON_* arguments specify a path to an image file to use as an icon for the Standalone
    # ICON_SMALL ...
    COMPANY_NAME "hrabar"                          # Specify the name of the plugin's author
    IS_SYNTH FALSE                       # Is this a synth or an effect?
    NEEDS_MIDI_INPUT FALSE               # Does the plugin need midi input?
    NEEDS_MIDI_OUTPUT FALSE              # Does the plugin need midi output?
    IS_MIDI_EFFECT FALSE                 # Is this plugin a MIDI effect?
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE    # Does the editor need keyboard focus?
    COPY_PLUGIN_AFTER_BUILD TRUE       # Should the plugin be installed to a default location after building?
    PLUGIN_MANUFACTURER_CODE Juce               # A four-character manufacturer id with at least one upper-case character
    PLUGIN_CODE Dem0                            # A unique four-character plugin id with exactly one upper-case character # GarageBand 10.3 requires the first letter to be upper-case, and the remaining letters to be lower-case
    FORMATS VST3 Standalone                  # The formats to build. Other valid formats are: AAX Unity VST AU AUv3
    PRODUCT_NAME "ButterworthChebyshevFilter")        # The name of the final executable, which can differ from the target name

file(GLOB DSP_SRC
        "${CMAKE_CURRENT_SOURCE_DIR}/DSPFilters/shared/DSPFilters/source/*.cpp"
)

file(GLOB DSP_HEAD
        "${CMAKE_CURRENT_SOURCE_DIR}/DSPFilters/shared/DSPFilters/include/*.h"
)

target_sources(AudioPluginExample
    PRIVATE
        PluginEditor.cpp
        PluginProcessor.cpp
        Biquad.cpp
        Biquad.h
        AnalyzerComponent.cpp
        AnalyzerComponent.h
        ${DSP_SRC}
        ${DSP_HEAD}
)

target_compile_definitions(AudioPluginExample
    PUBLIC
        # JUCE_WEB_BROWSER and JUCE_USE_CURL would be on by default, but you might not need them.
        JUCE_WEB_BROWSER=0  # If you remove this, add `NEEDS_WEB_BROWSER TRUE` to the `juce_add_plugin` call
        JUCE_USE_CURL=0     # If you remove this, add `NEEDS_CURL TRUE` to the `juce_add_plugin` call
        JUCE_VST3_CAN_REPLACE_VST2=0)


target_link_libraries(AudioPluginExample
    PRIVATE
        # AudioPluginData           # If we'd created a binary data target, we'd link to it here
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

target_include_directories(AudioPluginExample
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/DSPFilters/shared/DSPFilters/include"
)