cmake_minimum_required(VERSION 4.0)
project(Snake VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SOURCES src/main.cc src/snake.cc)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS "-Wall -Wextra -pedantic")
set(CMAKE_CXX_FLAGS_DEBUG "-g")
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)

add_executable(snake ${SOURCES})

target_include_directories(snake PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(TARGET SDL3::SDL3)
	target_link_libraries(snake PRIVATE SDL3::SDL3)
else()
    target_link_libraries(snake PRIVATE ${SDL3_LIBRARIES})
    target_include_directories(snake PRIVATE ${SDL3_INCLUDE_DIRS})
    target_compile_options(snake PRIVATE ${SDL3_CFLAGS_OTHER})
endif()

if(APPLE)
    target_compile_options(snake PRIVATE -Wall -Wextra -pedantic)
endif()

set_target_properties(snake PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(EXISTS ${CMAKE_SOURCE_DIR}/resources)
    file(COPY ${CMAKE_SOURCE_DIR}/resources DESTINATION ${CMAKE_BINARY_DIR}/bin)
endif()

install(TARGETS snake RUNTIME DESTINATION bin)

if(EXISTS ${CMAKE_SOURCE_DIR}/resources)
    install(DIRECTORY ${CMAKE_SOURCE_DIR}/resources DESTINATION bin)
endif()

message(STATUS "Snake Game Build Configuration:")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "  Platform: ${CMAKE_SYSTEM_NAME}")

add_custom_target(run
    COMMAND snake
    DEPENDS snake
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    COMMENT "Running Snake Game"
)

add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/bin
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/CMakeFiles
    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_BINARY_DIR}/CmakeCache.txt
    COMMENT "Cleaning all build files"
)
