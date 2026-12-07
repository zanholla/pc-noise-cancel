# Add subdirectories to create libraries first
add_subdirectory(audio)
add_subdirectory(delay)
add_subdirectory(filter)
add_subdirectory(control)

# Main executable
add_executable(anc_processor main.c)
target_include_directories(anc_processor PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(anc_processor PRIVATE
    anc_audio
    anc_delay
    anc_filter
    anc_control
)

install(TARGETS anc_processor RUNTIME DESTINATION bin)
