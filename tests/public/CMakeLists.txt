find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )
    FetchContent_MakeAvailable(googletest)
endif()

foreach(_gtarget gtest gtest_main gmock gmock_main)
    if(TARGET ${_gtarget})
        set_target_properties(${_gtarget} PROPERTIES CXX_CLANG_TIDY "")
    endif()
endforeach()

enable_testing()

file(GLOB_RECURSE PART_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_executable(unit_tests ${PART_SOURCES})
target_link_libraries(unit_tests PRIVATE
    terminal_lib
    GTest::gtest
    GTest::gtest_main
)

gtest_discover_tests(unit_tests TEST_PREFIX "unit_tests.")