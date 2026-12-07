# Controls and configuration library
add_library(anc_control STATIC controls.c config.c controls_internal.c)
target_include_directories(anc_control PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_include_directories(anc_control PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(anc_control PUBLIC anc_audio anc_delay anc_filter)

install(TARGETS anc_control ARCHIVE DESTINATION lib LIBRARY DESTINATION lib)
