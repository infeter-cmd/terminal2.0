add_library(terminal STATIC
    src/main.cpp
)
target_include_directories(terminal PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_include_directories(terminal PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(terminal PUBLIC cxx_std_20)