juce_add_plugin(SimpleCompressor
    COMPANY_NAME "OpenMusicCreation"
    PLUGIN_MANUFACTURER_CODE Omcr
    PLUGIN_CODE SCom
    FORMATS VST3 AU Standalone
    PRODUCT_NAME "Simple Compressor"
)

target_sources(SimpleCompressor
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_compile_definitions(SimpleCompressor
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(SimpleCompressor
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
