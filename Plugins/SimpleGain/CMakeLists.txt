juce_add_plugin(SimpleGain
    COMPANY_NAME "OpenMusicCreation"
    PLUGIN_MANUFACTURER_CODE Omcr
    PLUGIN_CODE Simp
    FORMATS VST3 AU Standalone
    PRODUCT_NAME "Simple Gain"
)

target_sources(SimpleGain
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_compile_definitions(SimpleGain
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(SimpleGain
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
