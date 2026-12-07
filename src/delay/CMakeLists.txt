# Delay estimation library
add_library(anc_delay STATIC cross_correlate.c delay_estimator.c delay_estimator_internal.c)
target_include_directories(anc_delay PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_include_directories(anc_delay PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(anc_delay PUBLIC anc_audio)

if(UNIX AND NOT APPLE)
    target_link_libraries(anc_delay PRIVATE m)
endif()

install(TARGETS anc_delay ARCHIVE DESTINATION lib LIBRARY DESTINATION lib)
