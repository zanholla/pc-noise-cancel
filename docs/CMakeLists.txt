# Documentation build (optional)
find_package(Doxygen QUIET)

if(DOXYGEN_FOUND)
    configure_file(${CMAKE_SOURCE_DIR}/docs/Doxyfile.in ${CMAKE_BINARY_DIR}/Doxyfile @ONLY)
    add_custom_target(doc
        COMMAND ${DOXYGEN} ${CMAKE_BINARY_DIR}/Doxyfile
        COMMENT "Generating API documentation..."
    )
endif()
