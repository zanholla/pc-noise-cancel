cmake_minimum_required(VERSION 3.16)
project(ANCProcessor
    VERSION 0.1.0
    DESCRIPTION "Active Noise Cancellation Processor"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

enable_testing()
include(CTest)

find_package(PkgConfig QUIET)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(PORTAUDIO QUIET portaudio-2.0)
endif()

if(NOT PORTAUDIO_FOUND)
    find_path(PORTAUDIO_INCLUDE_DIR NAMES portaudio.h)
    find_library(PORTAUDIO_LIBRARY NAMES portaudio portaudio-2.0)
    
    if(PORTAUDIO_INCLUDE_DIR AND PORTAUDIO_LIBRARY)
        set(PORTAUDIO_FOUND TRUE)
        set(PORTAUDIO_INCLUDE_DIRS ${PORTAUDIO_INCLUDE_DIR})
        set(PORTAUDIO_LIBRARIES ${PORTAUDIO_LIBRARY})
    endif()
endif()

if(NOT PORTAUDIO_FOUND)
    message(FATAL_ERROR "PortAudio not found")
endif()

if(WIN32)
    add_compile_definitions(_WIN32_WINNT=0x0601)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
elseif(UNIX)
    find_package(Threads REQUIRED)
endif()

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Include both src/ (for internal headers) and include/ (for public headers)
include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_SOURCE_DIR}/include)

# Add PortAudio include directory
include_directories(${PORTAUDIO_INCLUDE_DIRS})

# Add subdirectories first (creates targets)
add_subdirectory(src)
add_subdirectory(tests)
add_subdirectory(examples)

# Install after targets are created
install(TARGETS anc_processor
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

message(STATUS "")
message(STATUS "=== Configuration ===")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "PortAudio: ${PORTAUDIO_LIBRARIES}")
message(STATUS "Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "")
