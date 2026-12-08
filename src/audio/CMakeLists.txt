# Audio library
add_library(anc_audio STATIC audio_common.c audio_linux.c audio_devices_platform.c)
target_include_directories(anc_audio PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_include_directories(anc_audio PUBLIC ${CMAKE_SOURCE_DIR})
target_include_directories(anc_audio PUBLIC ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(anc_audio PUBLIC ${PORTAUDIO_LIBRARIES})

install(TARGETS anc_audio ARCHIVE DESTINATION lib LIBRARY DESTINATION lib)
