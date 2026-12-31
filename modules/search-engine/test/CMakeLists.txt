# Unit testing
include(CTest)
include(GoogleTest)

 add_executable(DocumentRepositoryTests
        DocumentTests.cpp
        DocumentRepositoryTests.cpp
    )


    target_link_libraries(DocumentRepositoryTests
        PRIVATE
            GTest::gtest_main
            search_engine_core
    )

gtest_discover_tests(DocumentRepositoryTests)

if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    )

    FetchContent_MakeAvailable(googletest)



    add_test(NAME search_engine_tests COMMAND search_engine_tests)
endif()