add_library(search_engine_headers INTERFACE)

target_sources(search_engine_headers
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            include/search/Metadata.h
            include/search/core/Document.h
            include/search/core/DocumentRepository.h
            include/search/core/Tokenizer.h

)

target_include_directories(search_engine_headers
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)


install(DIRECTORY include/
        DESTINATION include)

install(TARGETS search_engine_headers
        EXPORT search_engineTargets
        FILE_SET HEADERS
        DESTINATION include
        INCLUDES DESTINATION include)

install(EXPORT search_engineTargets
        FILE search_engineTargets.cmake
        NAMESPACE SearchEngine::
        DESTINATION lib/cmake/search_engine)
