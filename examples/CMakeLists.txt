add_executable(devs_test devs_test.c)
target_include_directories(devs_test PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(devs_test PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(devs_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(wire_test wire_test.c)
target_include_directories(wire_test PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(wire_test PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(wire_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(sine_test sine_test.c)
target_include_directories(sine_test PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(sine_test PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(sine_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(pink_noise_test pink_noise_test.c)
target_include_directories(pink_noise_test PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(pink_noise_test PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(pink_noise_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(loopback_test loopback_test.c)
target_include_directories(loopback_test PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(loopback_test PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(loopback_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(dual_stream_test dual_stream_test.c)
target_include_directories(dual_stream_test PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(dual_stream_test PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(dual_stream_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(console_test console_test.c)
target_include_directories(console_test PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(console_test PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(console_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(filter_delay_test filter_delay_test.c)
target_include_directories(filter_delay_test PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(filter_delay_test PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
target_link_libraries(filter_delay_test PRIVATE ${PORTAUDIO_LIBRARIES} ${CMAKE_BINARY_DIR}/lib/Release/anc_filter.lib)
