cmake_minimum_required(VERSION 3.22)

project(CultSpringReverb VERSION 1.0.0 LANGUAGES C CXX)

# Configure JUCE build options
set(JUCE_BUILD_EXAMPLES OFF CACHE INTERNAL "")
set(JUCE_BUILD_EXTRAS OFF CACHE INTERNAL "")
set(JUCE_COPY_PLUGIN_AFTER_BUILD OFF CACHE INTERNAL "")

# Fetch JUCE from GitHub
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.13
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

# Embed the IR WAV files and UI image assets as binary data
juce_add_binary_data(CultSpringIRs
    SOURCES
        Assets/IRs/BX-20.wav
        "Assets/IRs/FISHER SPACE EXPANDER.wav"
        "Assets/IRs/Grampian 636 Spring.wav"
        "Assets/IRs/ORBAN 106C NO EQ.wav"
        "Assets/IRs/ROLAND RE-201 SPRING.wav"
        Assets/background.png
        Assets/knob.png
        Assets/B-on.png
        Assets/B-off.png
        Assets/F-on.png
        Assets/F-off.png
        Assets/G-on.png
        Assets/G-off.png
        Assets/O-on.png
        Assets/O-off.png
        Assets/R-on.png
        Assets/R-off.png
        Assets/Load-off.png
        Assets/Load-on.png
        Assets/DIN-Regular.ttf
        Assets/DIN-Bold.ttf
)

# Add our plugin target
juce_add_plugin(CultSpringReverb
    COMPANY_NAME          "BeatCultIndustries"
    COMPANY_WEBSITE       "https://beatcultindustries.com"
    BUNDLE_ID             "com.beatcultindustries.cultspring"
    IS_SYNTH              FALSE
    NEEDS_MIDI_INPUT      FALSE
    NEEDS_MIDI_OUTPUT     FALSE
    IS_MIDI_EFFECT        FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD OFF
    PLUGIN_NAME           "CultSpring"
    PRODUCT_NAME          "CultSpringReverb"
    FORMATS               VST3 Standalone
)

# Set compile features
target_compile_features(CultSpringReverb PRIVATE cxx_std_17)

target_compile_definitions(CultSpringReverb PRIVATE
    JUCE_IGNORE_VST3_MISMATCHED_PARAMETER_ID_WARNING=1
)

# Release-build optimisation flags (cross-platform)
# NOTE: -O3 is applied at target level (covers our code AND JUCE modules).
# -ffast-math is intentionally scoped to OUR source files only via
# set_source_files_properties below — JUCE's FFT convolution relies on
# IEEE-compliant infinity behaviour and is broken by -ffast-math.
target_compile_options(CultSpringReverb PRIVATE
    # clang / GCC (macOS, Linux)
    $<$<AND:$<CONFIG:Release>,$<NOT:$<CXX_COMPILER_ID:MSVC>>>:-O3>
    # MSVC (Windows)
    $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:MSVC>>:/O2>
)

# Source files
target_sources(CultSpringReverb PRIVATE
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp
)

# Apply -ffast-math ONLY to our source files (NOT JUCE's FFT/convolution modules)
# This gives us vectorised inner loops without breaking JUCE's IEEE FP assumptions.
set_source_files_properties(
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    PROPERTIES COMPILE_OPTIONS
        "$<$<AND:$<CONFIG:Release>,$<NOT:$<CXX_COMPILER_ID:MSVC>>>:-ffast-math>$<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:MSVC>>:/fp:fast>"
)

# Link JUCE modules (including juce_dsp for convolution/filter)
# Also link the embedded IR binary data library
target_link_libraries(CultSpringReverb PRIVATE
    CultSpringIRs
    juce::juce_audio_processors
    juce::juce_audio_utils
    juce::juce_gui_extra
    juce::juce_gui_basics
    juce::juce_graphics
    juce::juce_data_structures
    juce::juce_events
    juce::juce_dsp
    juce::juce_core
)
