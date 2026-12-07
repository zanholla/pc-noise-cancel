# LMS filter library
add_library(anc_filter STATIC lms_filter.c filter_controller.c lms_filter_internal.c)
target_include_directories(anc_filter PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_include_directories(anc_filter PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(anc_filter PUBLIC anc_audio anc_delay)

install(TARGETS anc_filter ARCHIVE DESTINATION lib LIBRARY DESTINATION lib)
