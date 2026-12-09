# Add subdirectories to create libraries first
add_subdirectory(audio)
add_subdirectory(delay)
add_subdirectory(filter)
add_subdirectory(control)

# Add dual-stream audio module
set(DUAL_STREAM_SOURCES dual_stream_audio.c)
set(CONSOLE_SOURCES console.c)

# Main executable
add_executable(anc_processor main.c ${DUAL_STREAM_SOURCES} ${CONSOLE_SOURCES})
target_include_directories(anc_processor PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(anc_processor PRIVATE
    anc_audio
    anc_delay
    anc_filter
    anc_control
)

install(TARGETS anc_processor RUNTIME DESTINATION bin)
