cmake_minimum_required(VERSION 3.21)
project(scripta VERSION 0.2.0 LANGUAGES CXX)

include(CTest)
enable_testing()

add_library(scripta src/scripta.cpp src/lexer.cpp src/parser.cpp)
target_compile_features(scripta PUBLIC cxx_std_17)
target_include_directories(scripta PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
if(NOT TARGET json)
    add_subdirectory(extern/json)
endif()
add_dependencies(scripta json)
target_link_libraries(scripta PUBLIC json)
setup_sanitizers(scripta)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

set(CPACK_PROJECT_NAME scripta)
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
