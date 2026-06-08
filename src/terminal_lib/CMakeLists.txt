file(GLOB_RECURSE HPP_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp"
)

add_library(terminal_lib INTERFACE
    ${HPP_SOURCES}
)

target_include_directories(terminal_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(terminal_lib INTERFACE cxx_std_20)