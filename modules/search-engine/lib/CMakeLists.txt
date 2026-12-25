add_library(search_engine_headers INTERFACE)

target_include_directories(search_engine_headers
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

install(DIRECTORY include/
        DESTINATION include)

install(TARGETS search_engine_headers
        EXPORT search_engineTargets
        INCLUDES DESTINATION include)

install(EXPORT search_engineTargets
        FILE search_engineTargets.cmake
        NAMESPACE SearchEngine::
        DESTINATION lib/cmake/search_engine)
