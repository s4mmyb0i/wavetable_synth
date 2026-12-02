include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.4
)
FetchContent_MakeAvailable(Catch2)

add_executable(WavetableTests
    WavetableTests.cpp
    WavetableMipBankTests.cpp
    EnvelopeTests.cpp
    EnvelopeCurveTests.cpp
    FilterTests.cpp
    MultiOscTests.cpp
    WavetableOscTests.cpp
    WarpOscTests.cpp
    WavetableBankTests.cpp
    WarpUtilsTests.cpp
    NoiseGeneratorTests.cpp
    PerSourceEnvelopeTests.cpp
    DualFilterTests.cpp
    ${CMAKE_SOURCE_DIR}/Source/dsp/Wavetable.cpp
    ${CMAKE_SOURCE_DIR}/Source/dsp/WavetableMipBank.cpp
    ${CMAKE_SOURCE_DIR}/Source/dsp/WavetableOsc.cpp
    ${CMAKE_SOURCE_DIR}/Source/dsp/Envelope.cpp
    ${CMAKE_SOURCE_DIR}/Source/dsp/filter/Filter.cpp)

target_include_directories(WavetableTests PRIVATE ${CMAKE_SOURCE_DIR}/Source)

target_link_libraries(WavetableTests PRIVATE Catch2::Catch2WithMain)

# Preset tests need JUCE (APVTS / File / XML); kept separate from DSP-only suite.
add_executable(PresetTests
    PresetTests.cpp
    ${CMAKE_SOURCE_DIR}/Source/preset/PresetSerializer.cpp
    ${CMAKE_SOURCE_DIR}/Source/preset/PresetManager.cpp
    ${CMAKE_SOURCE_DIR}/Source/params/ParameterLayout.cpp)

target_include_directories(PresetTests PRIVATE ${CMAKE_SOURCE_DIR}/Source)

target_compile_definitions(PresetTests
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JucePlugin_Name="Wavetable Synth"
        JucePlugin_Manufacturer="Sam")

target_link_libraries(PresetTests
    PRIVATE
        Catch2::Catch2WithMain
        juce::juce_audio_processors
        juce::juce_recommended_config_flags)

include(CTest)
include(Catch)
catch_discover_tests(WavetableTests)
catch_discover_tests(PresetTests)
