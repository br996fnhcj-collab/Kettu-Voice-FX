cmake_minimum_required(VERSION 3.16)
project(KettuVoiceFX LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(kettu_voice_fx STATIC
    Sources/VoiceFXDSP.cpp
    Sources/VoiceFXC.cpp
)
target_include_directories(kettu_voice_fx PUBLIC Sources)
target_compile_options(kettu_voice_fx PRIVATE -Wall -Wextra -Werror -pedantic)

add_executable(voice_fx_dsp_tests Tests/VoiceFXDSPTests.cpp)
target_link_libraries(voice_fx_dsp_tests PRIVATE kettu_voice_fx)

add_executable(voice_fx_c_api_tests Tests/VoiceFXCAPITests.cpp)
target_link_libraries(voice_fx_c_api_tests PRIVATE kettu_voice_fx)

enable_testing()
add_test(NAME voice_fx_dsp_tests COMMAND voice_fx_dsp_tests)
add_test(NAME voice_fx_c_api_tests COMMAND voice_fx_c_api_tests)
