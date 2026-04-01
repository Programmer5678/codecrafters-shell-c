cmake_minimum_required(VERSION 3.26)

project(codecrafters-git)

list( APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake" )
#message(STATUS "CMAKE_MODULE_PATH = ${CMAKE_MODULE_PATH}")
file(GLOB_RECURSE SOURCE_FILES src/*.c src/*.h)

set(CMAKE_C_STANDARD 23) # Enable the C23 standard
set(CMAKE_BUILD_TYPE Debug) # Debug symbols

find_package(OpenSSL REQUIRED)
find_package(ZLIB REQUIRED)
find_package(Criterion REQUIRED)

#target_include_directories(git PRIVATE ${CRITERION_INCLUDE_DIRS} )

add_executable(git ${SOURCE_FILES})

target_compile_options(git PRIVATE -Wall
        -Wextra -Wpedantic
)

target_link_libraries(git PRIVATE OpenSSL::Crypto)
target_link_libraries(git PRIVATE ZLIB::ZLIB)
target_link_libraries(git PRIVATE Criterion::Criterion)
