cmake_minimum_required(VERSION 3.16)
project(realistic_humanoid_robots LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

function(enable_project_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_library(esc_protocol code/esc_protocol.cpp)
target_include_directories(esc_protocol PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/code)
target_compile_features(esc_protocol PUBLIC cxx_std_11)
enable_project_warnings(esc_protocol)

add_library(esc_simulator code/esc_simulator.cpp)
target_link_libraries(esc_simulator PUBLIC esc_protocol)
target_compile_features(esc_simulator PUBLIC cxx_std_11)
enable_project_warnings(esc_simulator)

add_executable(esc-simulator code/esc_main.cpp)
target_link_libraries(esc-simulator PRIVATE esc_simulator)
target_compile_features(esc-simulator PRIVATE cxx_std_11)
enable_project_warnings(esc-simulator)

add_library(firmware_flasher
    code/firmware_flasher.cpp
    code/serial_port.cpp
)
target_include_directories(firmware_flasher PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/code)
target_compile_features(firmware_flasher PUBLIC cxx_std_11)
enable_project_warnings(firmware_flasher)

find_package(Threads REQUIRED)
target_link_libraries(firmware_flasher PUBLIC Threads::Threads)

add_executable(esc-flasher code/flasher_main.cpp)
target_link_libraries(esc-flasher PRIVATE firmware_flasher)
target_compile_features(esc-flasher PRIVATE cxx_std_11)
enable_project_warnings(esc-flasher)

if(BUILD_TESTING)
    add_executable(test-esc-protocol tests/test_esc_protocol.cpp)
    target_link_libraries(test-esc-protocol PRIVATE esc_protocol)
    target_include_directories(test-esc-protocol PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
    target_compile_features(test-esc-protocol PRIVATE cxx_std_11)
    enable_project_warnings(test-esc-protocol)
    add_test(NAME esc-protocol COMMAND test-esc-protocol)

    add_executable(test-esc-simulator tests/test_esc_simulator.cpp)
    target_link_libraries(test-esc-simulator PRIVATE esc_simulator)
    target_include_directories(test-esc-simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
    target_compile_features(test-esc-simulator PRIVATE cxx_std_11)
    enable_project_warnings(test-esc-simulator)
    add_test(NAME esc-simulator COMMAND test-esc-simulator)

    add_executable(test-firmware-flasher tests/test_firmware_flasher.cpp)
    target_link_libraries(test-firmware-flasher PRIVATE firmware_flasher)
    target_include_directories(test-firmware-flasher PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
    target_compile_features(test-firmware-flasher PRIVATE cxx_std_11)
    enable_project_warnings(test-firmware-flasher)
    add_test(NAME firmware-flasher COMMAND test-firmware-flasher)
endif()
