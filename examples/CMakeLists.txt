add_executable(devs_test devs_test.c)
target_link_libraries(devs_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(wire_test wire_test.c)
target_link_libraries(wire_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(sine_test sine_test.c)
target_link_libraries(sine_test PRIVATE ${PORTAUDIO_LIBRARIES})

add_executable(pink_noise_test pink_noise_test.c)
target_link_libraries(pink_noise_test PRIVATE ${PORTAUDIO_LIBRARIES})
