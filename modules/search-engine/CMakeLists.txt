add_subdirectory(lib)
add_subdirectory(test)


# Your application library
add_library(search_engine_core STATIC
    src/core/Document.cpp
    src/core/DocumentRepository.cpp
)


target_link_libraries(search_engine_core
    PUBLIC
        search_engine_headers
)

add_executable(search_engine 
    src/main.cpp
    src/core/Document.cpp
    src/core/DocumentRepository.cpp
    src/core/Tokenizer.cpp
   )

target_sources(search_engine
  PRIVATE
    src/main.cpp
    src/core/Document.cpp
    src/core/DocumentRepository.cpp
)

set_target_properties(search_engine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

target_link_libraries(search_engine PRIVATE
    search_engine_core
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU"
   OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(search_engine PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    )
endif()

install(TARGETS search_engine_core
        EXPORT search_engineTargets
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin
        INCLUDES DESTINATION include)