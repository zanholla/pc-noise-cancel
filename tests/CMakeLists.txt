# Test suite
add_executable(test_delay test_delay.c)
target_include_directories(test_delay PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_delay PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(test_delay PRIVATE anc_delay)

add_executable(test_filter test_filter.c)
target_include_directories(test_filter PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_filter PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(test_filter PRIVATE anc_filter)

add_test(NAME delay COMMAND test_delay)
add_test(NAME filter COMMAND test_filter)

set_tests_properties(delay PROPERTIES TIMEOUT 60)
set_tests_properties(filter PROPERTIES TIMEOUT 60)
