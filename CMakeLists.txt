cmake_minimum_required(VERSION 3.22)
project(FBTECHMusic VERSION 0.6.0)
set(FBTECH_BUILD_SOUND_PLUGINS_DEFAULT OFF)
if(UNIX AND NOT APPLE)
    set(FBTECH_BUILD_SOUND_PLUGINS_DEFAULT ON)
endif()
option(FBTECH_BUILD_SOUND_PLUGINS "Build FBTECH Linux VST3 instruments and effects" ${FBTECH_BUILD_SOUND_PLUGINS_DEFAULT})

if(NOT DEFINED JUCE_DIR)
    set(JUCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/JUCE)
endif()
add_subdirectory(${JUCE_DIR} JUCE_build)

# Ricrea l'icona dai byte base64 (funziona anche con il vecchio build.yml)
if(WIN32 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/logo.b64" AND NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/logo.ico")
    execute_process(COMMAND powershell -NoProfile -Command "$b64 = Get-Content -Raw '${CMAKE_CURRENT_SOURCE_DIR}/Resources/logo.b64'; [IO.File]::WriteAllBytes('${CMAKE_CURRENT_SOURCE_DIR}/Resources/logo.ico', [Convert]::FromBase64String($b64))")
endif()

juce_add_gui_app(FBTECHMusic
    PRODUCT_NAME "FBTECH Music"
    COMPANY_NAME "FBTech"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Resources/logo.ico"
)
if(UNIX AND NOT APPLE)
    set_target_properties(FBTECHMusic PROPERTIES OUTPUT_NAME fbtech-music)
endif()

target_sources(FBTECHMusic PRIVATE
    Source/Main.cpp
    Source/Engine.cpp
    Source/MainComponent.cpp
)

target_compile_definitions(FBTECHMusic PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_PLUGINHOST_VST3=1
    JUCE_PLUGINHOST_VST=0
    JUCE_PLUGINHOST_AU=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_STRICT_REFCOUNTEDPOINTER=1
)

target_link_libraries(FBTECHMusic PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_dsp
    juce::juce_gui_extra
)
install(TARGETS FBTECHMusic RUNTIME DESTINATION bin)

if(FBTECH_BUILD_SOUND_PLUGINS)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(FLUIDSYNTH REQUIRED IMPORTED_TARGET fluidsynth)
    juce_add_plugin(FBTECHOrchestra
        COMPANY_NAME "FBTECH" PLUGIN_MANUFACTURER_CODE FbTc PLUGIN_CODE FbOr
        FORMATS VST3 PRODUCT_NAME "FBTECH Orchestra"
        IS_SYNTH TRUE NEEDS_MIDI_INPUT TRUE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE
        EDITOR_WANTS_KEYBOARD_FOCUS TRUE COPY_PLUGIN_AFTER_BUILD FALSE)
    target_sources(FBTECHOrchestra PRIVATE Source/Orchestra/OrchestraProcessor.cpp Source/Orchestra/OrchestraEditor.cpp)
    target_compile_definitions(FBTECHOrchestra PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
    target_link_libraries(FBTECHOrchestra PRIVATE juce::juce_audio_utils juce::juce_audio_processors juce::juce_dsp PkgConfig::FLUIDSYNTH)
    install(DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/FBTECHOrchestra_artefacts/$<CONFIG>/VST3/FBTECH Orchestra.vst3"
            DESTINATION lib/vst3 OPTIONAL)

    juce_add_plugin(FBTECHVocalFX
        COMPANY_NAME "FBTECH" PLUGIN_MANUFACTURER_CODE FbTc PLUGIN_CODE FbVx
        FORMATS VST3 PRODUCT_NAME "FBTECH Vocal FX"
        IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE
        COPY_PLUGIN_AFTER_BUILD FALSE)
    target_sources(FBTECHVocalFX PRIVATE Source/VocalFX/VocalFXProcessor.cpp Source/VocalFX/VocalFXEditor.cpp)
    target_compile_definitions(FBTECHVocalFX PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
    target_link_libraries(FBTECHVocalFX PRIVATE juce::juce_audio_utils juce::juce_audio_processors juce::juce_dsp)
    install(DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/FBTECHVocalFX_artefacts/$<CONFIG>/VST3/FBTECH Vocal FX.vst3"
            DESTINATION lib/vst3 OPTIONAL)
endif()
