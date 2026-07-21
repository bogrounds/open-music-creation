cmake_minimum_required(VERSION 3.22)

project(OpenMusicCreation VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

add_subdirectory(Plugins/GainPlugin)
add_subdirectory(Plugins/SimpleGain)
add_subdirectory(Plugins/SimpleGit)
add_subdirectory(Plugins/SimpleCompressor)
